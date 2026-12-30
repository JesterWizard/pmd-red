"""The sprites left out of the sky build (tools/sky_sprite_keep.py) are never
needed: no run opens one (src/file_system.c counts them in
gSkySpriteMissCount; the Decoy doll stands in for them)."""

import struct

from game import GROUND_LIVES
from harness import check, fail

# every sky ROM the suite plays (run.py's ROMS)
STORY_ROMS = ("divide", "after", "pit", "perf", "bluff", "bristle", "peak", "ch2", "ch3",
              "ch4", "waterfall", "ch5", "ch5cave", "ch6", "ch6sentry", "applewoods", "ch6b", "ch6b_cleared", "cafe", "ch7", "ch7coast", "ch7horn", "ch7paths", "ch7rock", "ch8", "ch8forest", "ch8path", "ch9", "ch9rest", "ch9peak", "ch10", "ch10night", "ch10town", "ch10dusk", "boards", "jobreward", "crossave", "sentry", "scenes", "sky", "opening", "skip", "shops", "town7", "town13", "cafe12", "beachcave", "bluffbush", "ch19", "ch20", "ch20tower", "ch20faint", "ch21", "skypeak", "peakroam", "peakgondola", "icearc")


def _missed_name(t, f):
    """The file name of the last left-out sprite opened, e.g. 'ax017'."""
    idx = struct.unpack("<i", f.read(t.syms["gSkySpriteMissLast"], 4))[0]
    files = t.syms["gMonsterFiles"]
    name_ptr = struct.unpack("<I", f.read(files + 8 * idx, 4))[0]
    return f.read(name_ptr, 8).split(b"\0", 1)[0].decode("latin-1")


def _no_missing_sprite(t):
    count_at = t.syms.get("gSkySpriteMissCount")
    if count_at is None:
        return "no sprite audit in this build"
    while True:
        f = yield
        if f is None:
            break
        if f.n % 60 == 0 and struct.unpack("<I", f.read(count_at, 4))[0]:
            fail(f"frame {f.n}: opened {_missed_name(t, f)}, a sprite the sky build leaves out "
                 "(add its species to tools/sky_sprite_keep_extra.txt, or to the story source "
                 "that shows it)")
    return "every sprite opened is linked"


for _rom in STORY_ROMS:
    check(_rom, "No sprite the sky build leaves out is opened (tools/sky_sprite_keep.py)",
          name=f"{_rom}_sprites_linked")(_no_missing_sprite)


# SetAnimation(2)'s standing pose by species (src/ground_lives.c, sub_80A9750): EoS's
# engine stands as Red's: most hold their first walk frame (0x300), fliers and
# floaters loop their idle (0x807), Diglett and Dugtrio hold their idle's first
# frame (0x307: the head out of the ground; their walk is the dirt mound).
def _stand_anim(live):
    return struct.unpack_from("<h", live, 0x168)[0] & 0xFFFF


@check("divide", "Zubat and Koffing at the guild's grate flap and float (idle loop 0x807, Red's species "
                 "switch), not a held walk frame (DEC-145)")
def thieves_idle_loop(t):
    from probes import dialogue_ready
    f = yield from t.wait(lambda f: dialogue_ready(t.game, f) and "Did you get a load" in f.text,
                          "Koffing's 'Hey, Zubat. Did you get a load of that?!'")
    lives = t.game.ground_lives(f)
    got = {name: (_stand_anim(lives[sid]) if sid in lives else None)
           for sid, name in ((41, "Zubat"), (109, "Koffing"))}
    bad = {k: v for k, v in got.items() if v != 0x807}
    if bad:
        t.snap(f, "thieves_idle")
        fail("animations " + ", ".join(f"{k} {v:#x}" if v is not None else f"{k} absent"
                                       for k, v in bad.items()) + ", expected 0x807")
    return "Zubat 0x807, Koffing 0x807 while they talk"


@check("ch2", "Diglett at the morning address stands with its head out (0x307, its idle's first frame), "
              "not the dirt mound of its walk (DEC-152)")
def diglett_head_out(t):
    f = yield from t.wait(lambda f: "HOORAY" in (f.text or ""), "the address's 'HOORAY!'")
    base = f.u32(t.game.syms["gGroundLives"])   # GroundLive: stride 0x1F4, kind at 2
    kinds = {}
    for i in range(GROUND_LIVES):
        e = f.read(base + i * 0x1F4, 0x1F4)
        if struct.unpack_from("<h", e, 0)[0] != -1:
            kinds[struct.unpack_from("<h", e, 2)[0]] = e
    if 151 not in kinds:   # SKY_LIVES_DIGLETT
        fail(f"no Diglett at the address (kinds on the map: {sorted(kinds)})")
    a = _stand_anim(kinds[151])
    if a != 0x307:
        t.snap(f, "diglett_stand")
        fail(f"Diglett's animation {a:#x}, expected 0x307")
    return "Diglett 0x307 at 'HOORAY!'"
