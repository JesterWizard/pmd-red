#!/usr/bin/env python3
"""Play the same scene in Explorers of Sky (melonDS) and the GBA port (mGBA),
stop at each still moment, and write what both showed as text plus a few
contact sheets: a cheap way to see what a port is missing.

    scripts/cloud/compare/side_by_side.py [options] -o build/compare/NAME

Each side runs on its own, headless, from boot or a savestate:

  1. pre-roll (optional): load --eos-state / --gba-state, then mash the
     advance key until EoS's ground script is --eos-goto (e.g. M04A0101) and
     the GBA's map is --gba-goto (e.g. SKY_GUILD_B2F); --save-states DIR
     keeps both points for the next run (much faster than mashing again);
  2. capture: step a few frames at a time; a *keyframe* is a moment the game
     waits on: the GBA's dialogue box waiting for a key (from its own state,
     with the ELF), or the picture not changing for --window frames (EoS, and
     the GBA between dialogue). Each keyframe that differs from the last one
     is saved, then the advance key is pressed. Stops after --keyframes, or
     --max-frames per side.

Keyframes are paired by index (--eos-skip / --gba-skip shift a side when one
has an extra page). Outputs in -o DIR:

  report.txt      one line per pair: EoS frame, ground script, scenario |
                  GBA frame, map, music, speaker and dialogue text. Plus each
                  side's script / map / music changes with their frames. Read
                  this first: it is text, and usually says enough.
  sheet_NN.png    --rows pairs per image: EoS's busier screen, its other
                  screen (half size), GBA. Look at a sheet only for the rows the
                  report flags.
  kf/             every keyframe at full size (eos_NNN.png, gba_NNN.png).
  report.json     everything above as data.

Needs build/tools/melonds_rpc (scripts/cloud/build_emulators.sh) and
build/tools/mgba_rpc (make -C scripts/cloud). The EoS ROM is yours
(default baserom.nds, gitignored); --only gba / --only eos runs one side.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
import time
from collections import deque
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
from rpc import ROOT, EosSide, GbaSide  # noqa: E402


def changed(a, b, tol=24):
    """Fraction of pixels whose colour changed by more than tol in any channel."""
    if a is None or b is None or a.shape != b.shape:
        return 1.0
    d = np.abs(a.astype(np.int16) - b.astype(np.int16)).max(axis=2)
    return float((d > tol).mean())


def luma(img):
    return float((img[..., 0] * 0.299 + img[..., 1] * 0.587 + img[..., 2] * 0.114).mean())


class Capture:
    def __init__(self, side, args, log):
        self.side, self.a, self.log = side, args, log
        self.keyframes = []
        self.changes = []  # (frame, what, value)
        self._last = {}

    def track(self):
        """Note script / map / music / scenario changes (cheap reads only)."""
        s = self.side
        if isinstance(s, EosSide):
            vals = {"scene": s.scene()}
            if self.a.track_vars:
                sc = s.var("SCENARIO_MAIN")
                if sc is not None:
                    vals["scenario"] = ",".join(map(str, sc[:2])) if isinstance(sc, list) else str(sc)
        else:
            if not s.game:
                return
            f = s._frame()
            vals = {"map": s.game.map_name(f) if s.game.map_id(f) is not None else None}
            try:
                sd = s.game.songs_desc(f)
                vals["music"] = next((p.strip() for p in sd.split(",") if p.strip().startswith("bgm=")), "no bgm")
            except Exception:
                pass
        for k, v in vals.items():
            if self._last.get(k, object()) != v:
                self.changes.append((s.frame, k, v))
                self._last[k] = v

    def goto(self, cond, limit, what):
        """Mash the advance key until cond(); returns True if reached."""
        s, start = self.side, self.side.frame
        tap = getattr(self.a, "eos_tap", None) if isinstance(s, EosSide) else None
        n = 0
        while s.frame - start < limit:
            if cond():
                self.log(f"{s.name}: at {what} (frame {s.frame})")
                return True
            n += 1
            if tap and n % 4 == 0:
                s.tap(tap[0], tap[1], tap[2] if len(tap) > 2 else 420)  # the quiz's bow: held through the aura reading
            else:
                s.run(4, self.a.key)
                for _ in range(4):   # stop as soon as it is there, not a press later
                    s.run(2)
                    if cond():
                        break
            self.track()
        self.log(f"{s.name}: {what} not reached in {limit} frames (frame {s.frame})")
        return False

    def run(self, n, max_frames, skip):
        s, a = self.side, self.a
        start = s.frame
        hist = deque(maxlen=max(2, a.window // a.step + 1))
        last_kf_img = None
        since = s.frame  # last press
        taken = 0
        while len(self.keyframes) < n and s.frame - start < max_frames:
            s.run(a.step)
            img = s.fb()
            hist.append(img)
            self.track()
            waiting = s.waiting()
            full = len(hist) == hist.maxlen
            still = full and changed(hist[0], img) < a.thresh
            if waiting:  # the game says so: text fully printed, waiting for a key
                still = len(hist) >= 2 and changed(hist[-2], img) < a.thresh
            if still and changed(last_kf_img, img) >= a.new_thresh:
                taken += 1
                if taken > skip:
                    kf = {"i": len(self.keyframes), "frame": s.frame, "luma": round(luma(img), 1),
                          "by": "dialogue" if waiting else "still", "img": img}
                    kf.update(s.info())
                    self.keyframes.append(kf)
                last_kf_img = img
                s.press(a.key, 4, a.step)
                hist.clear()
                since = s.frame
            elif still or s.frame - since > a.max_wait:
                # same picture as the last keyframe (or nothing settles): advance
                s.press(a.key, 4, a.step)
                hist.clear()
                since = s.frame
        return self.keyframes


def clean_text(t):
    """The GBA's formatted dialogue as plain text: #-codes dropped, ~XX and
    {XX} escapes decoded, page breaks as ' / '."""
    t = re.sub(r"~([0-9a-fA-F]{2})", lambda m: chr(int(m.group(1), 16)), t)
    t = re.sub(r"\{([0-9A-F]{2})\}", lambda m: bytes([int(m.group(1), 16)]).decode("latin-1"), t)
    t = re.sub(r"#C.|#[^\s]", "", t)  # #C + a colour letter, #R, #+, #W...
    return re.sub(r"\s*\n\s*", " / ", t).strip()


def fmt_kf(kf, side):
    if kf is None:
        return "-"
    if side == "eos":
        parts = [f"f={kf['frame']:6}", kf.get("scene", "?")]
        if kf.get("scenario"):
            parts.append(f"sc={kf['scenario']}")
        parts += [f"{k}={v}" for k, v in kf.items() if k.startswith("w:")]
        return " ".join(parts)
    parts = [f"f={kf['frame']:6}"]
    if kf.get("map"):
        parts.append(kf["map"].replace("MAP_", ""))
    if kf.get("scenario"):
        parts.append(f"sc={kf['scenario']}")
    text = clean_text(kf.get("text") or "")
    if text:
        spk = kf.get("speaker") or ""
        spk = clean_text(spk)
        if spk and text.startswith(spk + ":"):
            text = text[len(spk) + 1:].strip()  # the box repeats the speaker
        parts.append((f"{spk}: " if spk else "") + json.dumps(text[:160], ensure_ascii=False))
    return " ".join(parts)


def flags(e, g):
    out = []
    if e is None or g is None:
        out.append("UNPAIRED")
    else:
        le, lg = e["luma"], g["luma"]
        if (le < 12) != (lg < 12):
            out.append("FADE?")  # one side black, the other not
        elif abs(le - lg) > 60:
            out.append("BRIGHTNESS?")
    return out


def sheet(pairs, path, scale, eos_screens):
    from PIL import Image, ImageDraw
    lab = 14
    ew = 256
    bw = 128 if eos_screens == "both" else 0
    gw = 240
    gap = 4
    w = ew + (gap + bw if bw else 0) + gap + gw
    rh = lab + 192
    im = Image.new("RGB", (w, rh * len(pairs)), (40, 40, 40))
    d = ImageDraw.Draw(im)
    for r, (i, e, g) in enumerate(pairs):
        y = r * rh
        d.text((2, y + 1), f"#{i:03}  EoS {e['frame'] if e else '-'}  |  GBA {g['frame'] if g else '-'}",
               fill=(255, 255, 0))
        y += lab
        if e is not None:
            a, b = e["img"][:192], e["img"][192:]
            # the screen with the picture goes big (EoS puts ground scenes on either screen)
            if eos_screens == "both" and float(b.std()) > float(a.std()) + 1:
                a, b = b, a
            im.paste(Image.fromarray(np.ascontiguousarray(a)), (0, y))
            if bw:
                im.paste(Image.fromarray(np.ascontiguousarray(b)).resize((128, 96), Image.BILINEAR), (ew + gap, y))
        if g is not None:
            im.paste(Image.fromarray(np.ascontiguousarray(g["img"])), (w - gw, y + 16))
    if scale != 1:
        im = im.resize((max(1, int(im.width * scale)), max(1, int(im.height * scale))), Image.BILINEAR)
    im.save(path, optimize=True)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("-o", "--out", type=Path, required=True)
    ap.add_argument("--eos-rom", type=Path, default=ROOT / "baserom.nds")
    ap.add_argument("--eos-sav", type=Path, help="EoS save file to boot with (never written)")
    ap.add_argument("--gba-rom", type=Path, default=ROOT / "pmd_red.gba")
    ap.add_argument("--gba-elf", type=Path, help="default: the ROM's .elf")
    ap.add_argument("--only", choices=("eos", "gba"))
    ap.add_argument("--eos-jit", action="store_true", help="run EoS through melonDS's JIT (faster pre-rolls)")
    ap.add_argument("--eos-state", type=Path)
    ap.add_argument("--gba-state", type=Path)
    ap.add_argument("--eos-goto", metavar="SCRIPT", help="mash until EoS runs this ground script (e.g. M04A0101)")
    ap.add_argument("--gba-goto", metavar="MAP", help="mash until the GBA is on this map (e.g. SKY_GUILD_B2F)")
    ap.add_argument("--eos-tap", metavar="X,Y[,HOLD]", type=lambda v: tuple(int(t) for t in v.split(",")),
                    help="during the EoS pre-roll, also touch the touch screen here every 4th press, held "
                         "HOLD frames (default 420): 128,80 passes the personality quiz's bow, which wants the "
                         "stylus held through the aura reading. Use the interpreter (no --eos-jit): touch "
                         "does not register under the JIT")
    ap.add_argument("--goto-limit", type=int, default=60000, help="frames (default 60000)")
    ap.add_argument("--eos-wait", type=int, default=0, help="frames to run before capturing (after the pre-roll)")
    ap.add_argument("--gba-wait", type=int, default=0)
    ap.add_argument("--input", type=lambda v: [x for x in v.split(",") if x], default=[],
                    metavar="KEYS:FRAMES,...", help="keys both sides hold after the pre-roll, in order "
                    "('-' for none), e.g. A:4,-:120,LEFT:90 (walk out of a room)")
    ap.add_argument("--save-states", type=Path, metavar="DIR", help="save eos.state / gba.state after the pre-roll")
    ap.add_argument("--keyframes", type=int, default=24)
    ap.add_argument("--max-frames", type=int, default=20000, help="per side, for the capture")
    ap.add_argument("--eos-skip", type=int, default=0, help="drop this side's first N keyframes")
    ap.add_argument("--gba-skip", type=int, default=0)
    ap.add_argument("--key", default="A", help="the advance key (default A)")
    ap.add_argument("--step", type=int, default=2, help="frames between samples (default 2)")
    ap.add_argument("--window", type=int, default=30, help="frames the picture must hold still (default 30)")
    ap.add_argument("--thresh", type=float, default=0.01, help="'still': under this fraction of pixels changed")
    ap.add_argument("--new-thresh", type=float, default=0.02, help="a keyframe must differ this much from the last")
    ap.add_argument("--max-wait", type=int, default=600, help="press the key after this many frames with no keyframe")
    ap.add_argument("--rows", type=int, default=6, help="pairs per contact sheet")
    ap.add_argument("--sheet-scale", type=float, default=1.0)
    ap.add_argument("--eos-screens", choices=("top", "both"), default="both")
    ap.add_argument("--eos-watch", action="append", default=[], metavar="LABEL:ADDR:LEN",
                    help="also record these EoS bytes at each keyframe")
    ap.add_argument("--no-vars", dest="track_vars", action="store_false",
                    help="don't read EoS script variables (pmdsky-debug's SCRIPT_VARS)")
    ap.add_argument("-q", "--quiet", action="store_true")
    a = ap.parse_args(argv)

    log = (lambda *x: None) if a.quiet else (lambda *x: print(*x, file=sys.stderr))
    a.out.mkdir(parents=True, exist_ok=True)
    (a.out / "kf").mkdir(exist_ok=True)
    watch = []
    for w in a.eos_watch:
        label, addr, n = w.split(":")
        watch.append(("w:" + label, int(addr, 0), int(n, 0)))

    sides = {}
    t0 = time.time()
    if a.only != "gba":
        if not a.eos_rom.exists():
            raise SystemExit(f"{a.eos_rom}: no EoS ROM (put your US dump there, or pass --eos-rom; --only gba skips EoS)")
        sides["eos"] = EosSide(a.eos_rom, a.eos_sav, watch=watch, jit=a.eos_jit)
    if a.only != "eos":
        elf = a.gba_elf or a.gba_rom.with_suffix(".elf")
        sides["gba"] = GbaSide(a.gba_rom, elf if elf.exists() else None)
        if not elf.exists():
            log(f"gba: no {elf}: no dialogue text, keyframes by pixels only")

    caps = {}
    try:
        for name, s in sides.items():
            c = caps[name] = Capture(s, a, log)
            state = a.eos_state if name == "eos" else a.gba_state
            if state:
                s.load_state(state)
                log(f"{name}: loaded {state}")
            if name == "eos" and a.eos_goto:
                want = a.eos_goto.upper()
                c.goto(lambda: s.scene().upper().startswith(want), a.goto_limit, want)
            if name == "gba" and a.gba_goto:
                want = a.gba_goto.upper()
                if not s.game:
                    raise SystemExit("--gba-goto needs the ROM's ELF")
                c.goto(lambda: want in (s.info().get("map") or ""), a.goto_limit, want)
            s.run(a.eos_wait if name == "eos" else a.gba_wait)
            for step in a.input:
                k, n = step.split(":") if ":" in step else (step, "4")
                s.run(int(n), None if k in ("-", "") else k)
                c.track()
            if a.save_states:
                a.save_states.mkdir(parents=True, exist_ok=True)
                p = a.save_states / f"{name}.state"
                s.save_state(p.resolve())
                log(f"{name}: saved {p}")
            c.run(a.keyframes, a.max_frames, a.eos_skip if name == "eos" else a.gba_skip)
            log(f"{name}: {len(c.keyframes)} keyframes, frames {c.keyframes[0]['frame'] if c.keyframes else '-'}"
                f"..{s.frame}")
    finally:
        for s in sides.values():
            s.close()

    from PIL import Image
    E = caps["eos"].keyframes if "eos" in caps else []
    G = caps["gba"].keyframes if "gba" in caps else []
    for name, kfs in (("eos", E), ("gba", G)):
        for kf in kfs:
            Image.fromarray(np.ascontiguousarray(kf["img"])).save(a.out / "kf" / f"{name}_{kf['i']:03}.png")

    n = max(len(E), len(G))
    pairs = [(i, E[i] if i < len(E) else None, G[i] if i < len(G) else None) for i in range(n)]
    lines = [f"side_by_side: {len(E)} EoS / {len(G)} GBA keyframes, {time.time() - t0:.0f}s"
             f"  (sheets: sheet_NN.png, {a.rows} rows each; full size: kf/)", ""]
    for i, e, g in pairs:
        fl = flags(e, g)
        lines.append(f"#{i:03} [sheet_{i // a.rows + 1:02}] EoS {fmt_kf(e, 'eos')}")
        lines.append(f"     {'':10} GBA {fmt_kf(g, 'gba')}" + (f"   <- {' '.join(fl)}" if fl else ""))
    for name in caps:
        lines += ["", f"{name} changes (frame what value):"]
        lines += [f"  {f:6} {k} {v}" for f, k, v in caps[name].changes]
    (a.out / "report.txt").write_text("\n".join(lines) + "\n")

    for k in range(0, n, a.rows):
        sheet(pairs[k:k + a.rows], a.out / f"sheet_{k // a.rows + 1:02}.png", a.sheet_scale, a.eos_screens)

    def strip(kfs):
        return [{k: v for k, v in kf.items() if k != "img"} for kf in kfs]
    (a.out / "report.json").write_text(json.dumps(
        {"eos": strip(E), "gba": strip(G),
         "changes": {k: c.changes for k, c in caps.items()}}, indent=1))
    print(a.out / "report.txt")
    return 0


if __name__ == "__main__":
    sys.exit(main())
