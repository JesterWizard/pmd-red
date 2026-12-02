"""The sprites left out of the sky build (tools/sky_sprite_keep.py) are never
needed: no run opens one (src/file_system.c counts them in
gSkySpriteMissCount; the Decoy doll stands in for them)."""

import struct

from harness import check, fail

# every sky ROM the suite plays (run.py's ROMS)
STORY_ROMS = ("divide", "after", "pit", "perf", "bluff", "bristle", "peak", "ch2", "ch3",
              "ch4", "waterfall", "ch5", "ch5cave", "ch6", "ch6sentry", "applewoods", "ch6b", "ch6b_cleared", "cafe", "ch7", "ch7coast", "ch7horn", "ch7paths", "ch7rock", "ch8", "ch8forest", "ch8path", "ch9", "ch9rest", "ch9peak", "ch10", "ch10night", "ch10town", "ch10dusk", "boards", "jobreward", "crossave", "sentry", "scenes", "sky", "opening", "skip", "town7", "town13", "cafe12", "beachcave", "bluffbush")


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
