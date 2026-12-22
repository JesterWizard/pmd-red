# Sky demake: Dungeon talk

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## Dungeon talk

Talking to a team member in a dungeon, and a team member levelling up, show
EoS's lines, picked the way EoS picks them. Red keeps these lines in
per-species files (`talkNN`, and `talkpNN` for the partner: 4 lines per
species for HP high / half / low and level-up), opened by `sub_806A3D4` in
[`src/dungeon_misc.c`](../../src/dungeon_misc.c); the sky ROM leaves those
files out and calls `SkyStory_TalkLine`
([`src/sky_dungeon_talk.c`](../../src/sky_dungeon_talk.c)) instead.

How EoS does it (NA ROM: `MESSAGE/tbl_talk.tlk`, `GetTalkLine` arm9
0x202598C, `GetPersonalityIndex` ov29 0x234CFEC, the talk handler ov29
0x22F5A40, the level-up message in ov29 0x2302CC8; checked on DeSmuME in
Beach Cave, where an Eevee partner said "We'd better approach any Kabuto
carefully."):

- `tbl_talk.tlk` holds personality groups; each lists, per talk type
  (healthy, half HP, pinch, level up, and two waiting types), offsets into
  `text_e.str` from `TBL_TALK_GROUP_STRING_ID_START`. A byte per species
  picks the group; 36 more bytes are special personalities.
- **The partner** (joined at 0xD7) uses special personality 0, 1 or 2 by the
  `PARTNER_TALK_KIND` script variable, set from `PARTNER_TALK_KIND_TABLE`
  when the partner is chosen: kind 1 for Squirtle, Totodile, Chimchar, Meowth
  and Munchlax, kind 3 for Torchic, Chikorita, Eevee, Vulpix and Skitty,
  kind 2 for every other partner (Turtwig, Piplup, Riolu, Pikachu, ...). Each
  has 15 healthy lines and 5 each for half HP, pinch and level up. Other team
  members use their species' group (17 groups of 4-12 lines).
- **The situation**: healthy at HP ≥ 80% of max, pinch below 25%, half HP in
  between. In a full-floor fixed room (Beach Cave Pit) the line is always the
  group's third; in a future dungeon or on a secret floor one of the first
  two; elsewhere any. A line naming a move is retried, up to 20 times, when
  the speaker knows no move.
- **Tags**: `[player]` the hero, `[kind:0]` a random species of the floor's
  spawn list (not Kecleon), `[kind:1]` the speaker's species, `[move:1]` one
  of its moves, `[item:0]` a random item of the floor's item list.
- **Level up**: team members other than the leader say a level-up line; the
  hero says none. In a pinch the partner's portrait is the pained one.

[`tools/make_sky_dungeon_talk.py`](../../tools/make_sky_dungeon_talk.py)
reads `tbl_talk.tlk`, `text_e.str` and the partner table from the EoS ROM and
writes [`src/data/sky_dungeon_talk.h`](../../src/data/sky_dungeon_talk.h): the
30 groups the sky build's species and partners use (460 lines, about 19 KB),
a group per species (`MONSTER_MAX` entries, Red and Gen 4) and the partner
kinds. Tags become Red placeholders (`[player]` → `$m1`, `[kind:0]` → `$m2`,
`[kind:1]` → `$m3`, `[move:1]` → `$i0`, `[item:0]` → `$i1`) that
`SkyStory_TalkLine` fills before copying the line. Every hero / partner
choice of the sky build (Red's starters and Turtwig, Chimchar, Piplup,
Munchlax, Riolu) has lines; the old Gen 4 → Red talk-file remapping
(`SkyStory_TalkSpecies`) is gone.

![Squirtle (kind 1) on B1F, Eevee (kind 3) on B1F, Piplup (kind 2) naming its move on B4F, Eevee's level-up line, Eevee's fixed third line in Beach Cave Pit, the Pit](images/sky_dungeon_talk.png)

---
