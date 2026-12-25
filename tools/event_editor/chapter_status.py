#!/usr/bin/env python3
"""What of an Explorers of Sky chapter the GBA port has, as a short checklist.

    tools/event_editor/chapter_status.py EOS.nds --chapter 4            # the checklist (EoS's chapter 4)
    tools/event_editor/chapter_status.py EOS.nds --scripts 12           # EoS's M12 scripts (its chapter 10's second half)
    tools/event_editor/chapter_status.py EOS.nds --chapter 4 --missing m04a0105   # its lines not on the GBA
    tools/event_editor/chapter_status.py EOS.nds --chapter 4 --dump DIR # every script as .exps, to grep
    tools/event_editor/chapter_status.py EOS.nds --script m04a0105 --script c00a0501 ...

--chapter is EoS's in-game chapter (its card), as the port's chapters are
numbered (6b and 10b: the second halves of chapters 6 and 10, CHAPTER_SCRIPTS);
--scripts is EoS's script set (the NN of mNNa*, EVENT_MNN_*), which a chapter
spans one or two of.

Static: reads the ROM and the repository, runs no emulator. For each EoS
acting script of the chapter (SCRIPT/*/mNNx*.ssb and the umNN* station talk, plus the chapter's station
list in eos_import.py and --script), it says:

  * whether the port has it: a `group N  NAME  (EoS SCRIPT/...)` header in
    events/sky/scenes/*.scene (where), or only a mention elsewhere
    (src/, events/, tools/: e.g. a scene done in C);
  * how many of its messages are on the GBA (for the station talk, umNN*,
    only the branches EoS takes in the chapter's scenarios (N+1, x);
    --all-branches counts them all): each EoS message (text tags
    stripped, any variant of a SwitchTalk) looked for among the .scene files'
    texts (exact after normalising, else a close match in the same group);
  * how many `TODO eos` the group still has;

and lists unionall's coroutines for the chapter (EVENT_MNN_*) with whether the
repository mentions them. Decompiled scripts are cached in build/eos_cache/
(keyed by the ROM's sha1), so a second run takes about a second.
"""

from __future__ import annotations

import argparse
import difflib
import hashlib
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
import exps as X  # noqa: E402

SCENES = ROOT / "events" / "sky"
MENTION_DIRS = [ROOT / "src", ROOT / "events", ROOT / "include", ROOT / "tools" / "event_editor"]
MENTION_EXT = {".c", ".h", ".scene", ".cfg", ".py", ".inc"}


# ---------------------------------------------------------------- text

def norm(t: str) -> str:
    """Text without tags, case, punctuation or spacing, for matching EoS
    ([K], [hero], [CS:N]...) against the GBA ({WAIT_PRESS}, {NAME_0}, \\n...)."""
    t = t.replace("\\n", " ")
    t = re.sub(r"\[[^\]]*\]", " ", t)
    t = re.sub(r"\{[^}]*\}", " ", t)
    t = re.sub(r"[^0-9a-z]+", " ", t.lower())
    return " ".join(t.split())


def _texts(e):
    """English strings in an exps expression ('text' dicts, recursively)."""
    if isinstance(e, tuple) and e:
        if e[0] == "text" and isinstance(e[1], dict):
            v = e[1].get("english")
            if v:
                yield v
            return
        for x in e[1:]:
            yield from _texts(x)
    elif isinstance(e, list):
        for x in e:
            yield from _texts(x)


def eos_messages(text: str, scenarios=None) -> list:
    """[(line, [variants])] for every message_* text in a decompiled script, in
    source order. Menu choices are left out (the GBA words its menus itself).
    With scenarios [(main, sub), ...], only the branches EoS takes at one of
    them (scenario ifs and switches decided, as ch3/free_roam.py does)."""
    mod = X.parse(text)
    out = {}

    def walk(stmts):
        for s in stmts:
            if s.kind == "textswitch":
                vs = [v for _, d in s.cases for v in _texts(("text", d) if isinstance(d, dict) else d)]
                if vs:
                    out[s.line] = vs
            elif s.kind == "call" and s.name.startswith("message_") and s.name not in ("message_SwitchMenu", "message_Menu"):
                vs = [v for a in s.args for v in _texts(a)]
                if vs:
                    out[s.line] = vs
            walk(s.body)
            for c in s.cases:
                if isinstance(c, tuple) and len(c) == 2 and isinstance(c[1], list):
                    walk(c[1])
            for _, b in s.elifs:
                walk(b)
            if s.orelse:
                walk(s.orelse)
    for r in mod.routines:
        if scenarios is None:
            walk(r.body)
        else:
            for sc in scenarios:
                walk(_free_roam().specialise(r.body, r, sc))
    return sorted(out.items())


def _free_roam():
    sys.path.insert(0, str(HERE / "ch3"))
    import free_roam
    return free_roam


def is_station(name: str) -> bool:
    """umNNxx: a station's free-roam talk, which branches on the scenario."""
    return bool(re.match(r"^um\d", name, re.I))


# ---------------------------------------------------------------- the GBA side

GROUP_HDR = re.compile(r"^#\s+group\s+(\d+)\s+(\w+)\s+\(EoS SCRIPT/(\w+)/(\w+)\.ssb\)")
SCRIPT_RE = re.compile(r"^script\s+g(\d+)_")
# a free-roam talk script: `script g1_talk_um0401   # EoS G01P04A um0401 (NPC_DOGOOMU)`
TALK_RE = re.compile(r"^script\s+g(\d+)_\w*\s+#\s*EoS\s+([A-Z]\d\w+)\s+(\w+)")
TEXT_RE = re.compile(r'\btext="((?:[^"\\]|\\.)*)"')


class Port:
    """The .scene files: which EoS script is which group, and every text."""

    def __init__(self):
        self.groups = {}     # (EoS level, script name) -> [(file, group)]
        self.texts = {}      # (file, group) -> [normalised text]
        self.todo = {}       # (file, group) -> count of `TODO eos`
        self.all = set()     # every normalised text
        for p in sorted(SCENES.rglob("*.scene")):
            rel = p.relative_to(ROOT).as_posix()
            draft = "/draft/" in rel
            group = None
            for line in p.read_text(errors="replace").splitlines():
                m = GROUP_HDR.match(line)
                if m and not draft:
                    self.groups.setdefault((m.group(3).upper(), m.group(4).lower()), []).append((rel, int(m.group(1))))
                    continue
                m = TALK_RE.match(line)
                if m and not draft:
                    w = (rel, int(m.group(1)))
                    lst = self.groups.setdefault((m.group(2).upper(), m.group(3).lower()), [])
                    if w not in lst:
                        lst.append(w)
                m = SCRIPT_RE.match(line)
                if m:
                    group = int(m.group(1))
                if draft:
                    continue
                key = (rel, group)
                if "TODO eos" in line:
                    self.todo[key] = self.todo.get(key, 0) + 1
                for t in TEXT_RE.findall(line):
                    n = norm(t)
                    if n:
                        self.texts.setdefault(key, []).append(n)
                        self.all.add(n)

    def mentions(self, names):
        """{name: [files]} for files outside events/sky/scenes that name it."""
        out = {n: [] for n in names}
        if not names:
            return out
        canon = {n.lower(): n for n in names}
        pat = re.compile(r"\b(" + "|".join(re.escape(n) for n in sorted(canon, key=len, reverse=True)) + r")\b", re.I)
        for d in MENTION_DIRS:
            for p in d.rglob("*"):
                if p.suffix not in MENTION_EXT or not p.is_file() or "/scenes/" in p.as_posix():
                    continue
                if "draft" in p.parts or p.name == Path(__file__).name:
                    continue
                try:
                    t = p.read_text(errors="replace")
                except OSError:
                    continue
                for hit in {m.lower() for m in pat.findall(t)}:
                    out[canon[hit]].append(p.relative_to(ROOT).as_posix())
        return out

    def found(self, variants, where):
        """'exact' / 'close' / None for an EoS message among the GBA texts."""
        ns = [norm(v) for v in variants]
        ns = [n for n in ns if n]
        if not ns:
            return "exact"  # nothing to show (a lone tag)
        if any(n in self.all for n in ns):
            return "exact"
        pool = [t for k in where for t in self.texts.get(k, [])]
        for n in ns:
            if difflib.get_close_matches(n, pool, n=1, cutoff=0.8):
                return "close"
        # a text split or merged differently on the GBA: all its words in one text
        for n in ns:
            if len(n) > 12 and any(n in t for t in pool):
                return "close"
        return None


# ---------------------------------------------------------------- the EoS side

class Eos:
    def __init__(self, rom_path: Path, cache: Path):
        self.path = rom_path
        h = hashlib.sha1(rom_path.read_bytes()).hexdigest()[:12]
        self.cache = cache / h
        self._rom = None
        self._paths = None

    @property
    def rom(self):
        if self._rom is None:
            from eos_import import Rom
            self._rom = Rom(self.path)
        return self._rom

    def scripts(self):
        """Every SCRIPT/<LEVEL>/<name>.ssb in the ROM (cached)."""
        if self._paths is None:
            idx = self.cache / "scripts.txt"
            if idx.exists():
                self._paths = idx.read_text().split()
            else:
                def walk(folder, prefix):
                    for f in folder.files:
                        yield prefix + f
                    for n, sub in folder.folders:
                        yield from walk(sub, prefix + n + "/")
                self._paths = sorted(p for p in walk(self.rom.rom.filenames, "")
                                     if p.startswith("SCRIPT/") and p.endswith(".ssb"))
                idx.parent.mkdir(parents=True, exist_ok=True)
                idx.write_text("\n".join(self._paths) + "\n")
        return self._paths

    def find(self, name):
        name = name.lower()
        return [p for p in self.scripts() if p.rsplit("/", 1)[-1][:-4].lower() == name]

    def exps(self, path: str) -> str:
        """The script decompiled to ExplorerScript (cached)."""
        out = self.cache / (path[:-4] + ".exps")
        if out.exists():
            return out.read_text()
        import contextlib
        import io
        from skytemple_files.script.ssb.handler import SsbHandler
        r = self.rom
        noise = io.StringIO()  # the decompiler's warnings: not ours to show
        with contextlib.redirect_stdout(noise), contextlib.redirect_stderr(noise):
            ssb = SsbHandler.deserialize(r.rom.getFileByName(path), r.cfg)
            text, _ = ssb.to_explorerscript()
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(text)
        return text


def chapter_scripts(eos: Eos, chapter: int, extra) -> list:
    """[(path, sector-or-None)] for the chapter, in a stable order."""
    # mNNa0101...: the acting scripts; umNNxx: the station (free-roam) talk
    pat = re.compile(rf"^u?m{chapter:02d}[a-z]?\d+$", re.I)
    picked = {}
    try:
        import eos_import as EI
        station = getattr(EI, f"CHAPTER{chapter}_STATION", [])
    except Exception:
        station = []
    for item in station:
        level, name = item[0], item[1]
        picked.setdefault(f"SCRIPT/{level}/{name}.ssb", None)
    for p in eos.scripts():
        if pat.match(p.rsplit("/", 1)[-1][:-4]):
            picked.setdefault(p, None)
    for n in extra:
        hits = eos.find(n) if "/" not in n else [n if n.endswith(".ssb") else n + ".ssb"]
        if not hits:
            print(f"note: {n}: no such script", file=sys.stderr)
        for h in hits:
            picked.setdefault(h, None)
    return list(picked)


def coroutines(eos: Eos, chapter: int) -> list:
    """unionall's coroutine names for the chapter (EVENT_M04*, ...)."""
    text = eos.exps("SCRIPT/COMMON/unionall.ssb")
    want = re.compile(rf"^\s*coro\s+(EVENT_M{chapter:02d}\w*)", re.M)
    return want.findall(text)


# ---------------------------------------------------------------- report

# EoS's chapters (their cards) -> its script sets. Two chapters end in the next
# set: 6 in m08a01xx-05xx, 11 in m14a01xx-08xx (its card 12 is in m14a0901).
# Chapter 19 starts at M24 (its card is in m24a0102; SkyChapter18.md); later
# sets are checked with --scripts until their chapter span is verified.
CHAPTER_SCRIPTS = {"1": [1], "2": [2], "3": [3], "4": [4], "5": [5], "6": [6], "6b": [7],
                   "7": [8], "8": [9], "9": [10], "10": [11], "10b": [12], "11": [13, 14], "12": [14, 15], "13": [16], "14": [17, 18], "15": [18, 19], "16": [20], "17": [21, 22], "18": [22, 23], "19": [24], "20": [25], "21": [26]}


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("rom", type=Path, help="Explorers of Sky (US) .nds")
    ap.add_argument("--chapter", help="EoS's chapter (its card), e.g. 9, 10 or 10b (CHAPTER_SCRIPTS)")
    ap.add_argument("--scripts", type=int, help="EoS's script set NN (mNNa*, EVENT_MNN_*)")
    ap.add_argument("--script", action="append", default=[], help="also this script (name or SCRIPT/LVL/name)")
    ap.add_argument("--missing", action="append", default=[], metavar="NAME",
                    help="list this script's messages that are not on the GBA")
    ap.add_argument("--all-lines", action="store_true", help="with --missing: every message, marked")
    ap.add_argument("--all-branches", action="store_true",
                    help="count every branch of the station talk (umNN*), not only the chapter's scenarios")
    ap.add_argument("--dump", type=Path, metavar="DIR", help="write each script's .exps under DIR")
    ap.add_argument("--cache", type=Path, default=ROOT / "build" / "eos_cache")
    a = ap.parse_args(argv)
    if a.chapter is not None:
        if a.chapter not in CHAPTER_SCRIPTS:
            ap.error(f"--chapter: one of {', '.join(CHAPTER_SCRIPTS)}")
        sets = CHAPTER_SCRIPTS[a.chapter]
        rest = list(argv if argv is not None else sys.argv[1:])
        i = rest.index("--chapter")
        del rest[i:i + 2]
        if len(sets) > 1:
            for m in sets:
                print(f"=== chapter {a.chapter}: EoS's M{m:02d} scripts")
                main(rest + ["--scripts", str(m)])
            return 0
        a.scripts = sets[0]
    a.chapter = a.scripts
    if a.chapter is None and not a.script and not a.missing:
        ap.error("give --chapter N, --scripts NN, --script NAME or --missing NAME")

    eos = Eos(a.rom, a.cache)
    port = Port()
    paths = chapter_scripts(eos, a.chapter, a.script) if a.chapter is not None else \
        chapter_scripts(eos, -1, a.script)
    for n in a.missing:
        for h in eos.find(n) if "/" not in n else [n if n.endswith(".ssb") else n + ".ssb"]:
            if h not in paths:
                paths.append(h)

    names = [p.rsplit("/", 1)[-1][:-4].lower() for p in paths]
    corolist = coroutines(eos, a.chapter) if a.chapter is not None else []
    ment = port.mentions(names + corolist)

    if a.dump:
        for p in paths:
            out = a.dump / (p[:-4] + ".exps")
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_text(eos.exps(p))
        print(f"wrote {len(paths)} scripts under {a.dump}")

    rows, tot = [], [0, 0, 0]
    todo_seen = set()
    for p, name in zip(paths, names):
        scen = None
        if is_station(name) and a.chapter is not None and not a.all_branches:
            scen = [(a.chapter + 1, sub) for sub in range(32)]   # EoS: chapter N is scenario (N+1, x)
        msgs = eos_messages(eos.exps(p), scen)
        where = port.groups.get((p.split("/")[1].upper(), name), [])
        hit = [port.found(v, where) for _, v in msgs]
        n_ok = sum(1 for h in hit if h)
        todo = sum(port.todo.get(w, 0) for w in where)
        if where:
            state = "ported"
            loc = ", ".join(f"{Path(f).name} g{g}" for f, g in where)
        elif ment[name]:
            state = "mention"
            loc = ", ".join(ment[name][:3]) + (" ..." if len(ment[name]) > 3 else "")
        else:
            state = "MISSING"
            loc = ""
        tot[0] += len(msgs)
        tot[1] += n_ok
        tot[2] += sum(port.todo.get(w, 0) for w in where if w not in todo_seen)
        todo_seen.update(where)
        rows.append((state, name, p.split("/")[1], len(msgs), n_ok, todo, loc))
        if any(m.lower() in (name, p.lower(), p[:-4].lower()) for m in a.missing):
            print(f"--- {p}: {len(msgs) - n_ok} of {len(msgs)} messages not on the GBA"
                  + (f" ({loc})" if loc else ""))
            for (line, vs), h in zip(msgs, hit):
                if h and not a.all_lines:
                    continue
                mark = {"exact": "  ok ", "close": "  ~  ", None: "  -- "}[h]
                print(f"{mark}l{line:<5} {' '.join(vs[-1].split())[:150]}")

    title = f"EoS's M{a.chapter:02d} scripts" if a.chapter is not None else "scripts"
    n_port = sum(1 for r in rows if r[0] == "ported")
    print(f"{title}: {len(rows)} EoS scripts: {n_port} ported, "
          f"{sum(1 for r in rows if r[0] == 'mention')} only mentioned, "
          f"{sum(1 for r in rows if r[0] == 'MISSING')} missing; messages on the GBA {tot[1]}/{tot[0]}; "
          f"TODO eos {tot[2]} (in their groups)")
    print(f"  {'state':8}{'script':10}{'level':9}{'msgs':>9}  {'todo':>4}  where")
    for state, name, level, n, ok, todo, loc in rows:
        print(f"  {state:8}{name:10}{level:9}{ok:>4}/{n:<4}  {todo:>4}  {loc}")
    if corolist:
        print(f"unionall coroutines ({len(corolist)}):")
        for c in corolist:
            print(f"  {'mention' if ment[c] else 'MISSING':8}{c}" + (f"  {ment[c][0]}" if ment[c] else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
