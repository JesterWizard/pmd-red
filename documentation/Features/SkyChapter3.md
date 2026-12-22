# Sky demake: chapter 3

Explorers of Sky's chapter 3, "The Scream", on the GBA: it plays end to end,
from chapter 2's good night to the night of the dream, then the demo ends.
Same pipeline as chapter 2: maps (`tools/convert_eos_ground_map.py`),
sprites (`tools/convert_eos_wan_to_ax.py --ground-groups all`), the dungeon
(`tools/make_sky_dungeon_floors.py`), the scenes
(`tools/event_editor/eos_import.py --chapter3-station`, then
`tools/event_editor/ch3/free_roam.py` and `tools/event_editor/ch3/station.py`),
then the flow. The topic docs below are the plan the work followed, kept for
its notes.

This file is the index (split out of the former single-file chapter doc):

- [SkyCh3WhatPlays.md](SkyCh3WhatPlays.md) — the GBA flow: free roam and
  shops, sentry duty, differences from EoS, tests.
- [SkyCh3WhatEosPlays.md](SkyCh3WhatEosPlays.md) — EoS's chapter 3
  coroutine/script sequence.
- [SkyCh3NewPieces.md](SkyCh3NewPieces.md) — new pieces the chapter needed.
- [SkyCh3Sprites.md](SkyCh3Sprites.md) — ground actors, chapter 4's
  townsfolk, animation ids, objects, portraits, effect sprites.
- [SkyCh3MapsAndCGs.md](SkyCh3MapsAndCGs.md) — ground maps, station gs181,
  what each level's enter.sse places, story CGs.
- [SkyCh3MtBristle.md](SkyCh3MtBristle.md) — Mt. Bristle and its peak:
  floors, Drowzee, end/faint hooks, debug boot, tests.
