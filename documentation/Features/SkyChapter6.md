# Sky demake: chapter 6, "Team Skull"

EoS's chapter 6 on the GBA: the guild plans an expedition, Team Skull turns up
at the boards (Koffing and Zubat, the pair from the Beach Cave pit, and their
chief Skuntank), a day of jobs, sentry duty again, and Team Skull joining the
guild "as allies" until Wigglytuff's YOOM settles the matter. Chapter 6b
(EoS's M07 scripts, the Perfect Apples: SkyChapter6b.md) follows at (8, 0).

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 6` (44 of 72 scripts ported; what is left is listed under "Left
out").

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_HA_KI | the morning at (7, 0), after chapter 5's night (m05a0911) | c00a0201 with chapter 6's card ("Team Skull", over Apple Woods: D05P31A) |
| EVENT_M06_01 | leaving the crew room at (7, 0) | m06a0101 (G01P04A: the expedition announced; (7, 1)) |
| EVENT_M06_02 | the way up to B1F at (7, 1) | m06a0201 (G01P03A: (7, 2)), m01d0712 (D01P41A: Koffing and Zubat at the beach, remembered), m06a0203 (G01P03A: Team Skull at the boards, Skuntank's gas) |
| EVENT_M06_03 | the next morning, leaving the crew room | c00a0101 (sector 2), m06a0301 ("Today again...") |
| EVENT_M06_04 | the morning after | c00a0101 (sector 2), m06a0401 (Loudred: sentry duty, (7, 4); (7, 5) when the team says it knows the job), m06a0402 (V04P01A) / m06a0403 until (7, 5), then HA_MIHARIBAN (the mini-game, c00a1701) |
| EVENT_M06_05 | the next morning, at (7, 5) | m06a0501 (G01P04A: Team Skull introduced as the expedition's allies, Wigglytuff's YOOM, (7, 6)) |
| EVENT_HA_YU_KI | the day's end at (7, 6) | (8, 0) and EVENT_DIVIDE before dinner: EoS's M07 (SkyChapter6b.md) |

EoS's own triggers for EVENT_M06_02-05 are in arm9's tables, not in
unionall.ssb; the demake keys them as above: the first (7, 2) morning plays
EVENT_M06_03 and sets `SKY_CH6_FLAG_JOBS` ($SCENARIO_MAIN_BIT_FLAG bit 14),
the next (7, 2) morning plays EVENT_M06_04.

## How it is built

- **Station**: gs185 (Red's Sinister Woods end slot, unused by the sky build):
  [`events/sky/scenes/sky_d04p02_scenes.scene`](../../events/sky/scenes/sky_d04p02_scenes.scene),
  groups 1 c00a0201, 2 m06a0101, 3 m06a0201, 4 m01d0712, 5 m06a0203,
  6 m06a0301, 7 m06a0401, 8 m06a0402, 9 m06a0403, 10 m06a0501. Made by

  ```bash
  python3 tools/event_editor/ch6/station.py EOS.nds   # eos_import.py --chapter6-station + its touches
  ```

  The maps are earlier ones under map ids of their own that run gs185:
  `MAP_SKY_GUILD_B1F_CH6`, `_B2F_CH6`, `_CREW_ROOM_CH6`,
  `MAP_SKY_BEACH_CAVE_PIT_CH6`, `MAP_SKY_GUILD_CROSS_SECTION_CH6`. The morning
  address and sentry duty's results are chapter 4's (gs182 groups 2, 12).
- **Flow**: [`src/data/ground/sky/sky_ch6_events.h`](../../src/data/ground/sky/sky_ch6_events.h)
  in Red's slots `EVENT_M01E05B_L004`, `_L005`, `EVENT_M01E06A_L001-L003`
  (include/sky_story.h): `SKY_CH6_MORNING_EVENT`, `SKY_CH6_ADDRESS_EVENT`
  (the crew room's exit on a (7, x) morning: `SKY_CH3_ADDRESS` jumps there
  from (7, 0)), `SKY_CH6_B1F_EVENT` (gs181's trigger in front of B2F's ladder
  at (7, 1)). `SKY_DAY_END` (sky_ch4_events.h) takes (7, 6) to (8, 0) and
  chapter 6b's evening (SkyChapter6b.md); EVENT_DIVIDE / Continue at (7, 0) plays the card's morning
  unless it was saved, any other (7, x) is the free roam. A save from the old
  demo end at (7, 0) goes on with chapter 6's morning.
- **Actors**: `SKY_LIVES_SKUNTANK` (207, EoS NPC_SUKATANKU), its sprite
  regenerated from EoS with every ground group (`tools/convert_eos_wan_to_ax.py
  convert EOS.nds 477 skuntank --ground-groups all`), EoS's faces (Gen 4,
  graphics/portraits/skuntank). Koffing and Zubat are chapter 1's.
- **Music**: EoS bgm0104 / bgm0105 "Earthquake2" / "Earthquake3"
  (Wigglytuff's YOOM; Earthquake3 on the ambience player, EoS's second BGM
  player) as story songs 82 and 83 (`tools/eos_music/convert_eos_bgm.py`);
  "Team Skull" (bgm0134) is the Sky Jukebox's (`MUS_SKY_TEAM_SKULL` 957).
- **Sound**: EoS se 0x1A05 (6661, Skuntank's gas) as slot 566
  (`SE_SKY_SKUNTANK_GAS`, `tools/eos_music/sky_red_se_map.py`).
- **Skuntank's gas**: EoS's effect 639 on the SSA's type-3 performer, which
  then drifts across the crowd (m06a0203: 136 px east; m06a0501: (96, 80)).
  Its sprite is a WAN of a kind tools/make_sky_eos_effects.py does not read,
  so [`src/sky_gas.c`](../../src/sky_gas.c) draws purple puffs (EoS's colour,
  112/80/128, and a light and a dark shade) that billow out of a moving
  source: `SKY_GAS x y` / `SKY_GAS_MOVE dx dy` (special 0x83 / 0x84; the
  translator emits them). OBJ tiles 0x390-0x394, palette 14; the pieces and
  the saved palette are the confetti's (src/sky_confetti.c: never on the
  same map). The puffs go in front of the actors (`AddSpriteOnTop`,
  `src/sprite.c`; with `AddSprite`'s bucket 0, after the ground loop's
  `sub_8005180`, Skuntank and the crowd covered the cloud) at the actors'
  OBJ priority 2, under the text box. EoS's own picture (effect 639, a
  type-4 effect file, effect.bin 260, ten purple shades) is still not
  decoded.
- **Card**: `tools/make_sky_chapter_cards.py` (chapter 6 over D05P31A, the
  view EoS's back_SetBanner2 centres on (276, 128)).
- **Flashback**: m01d0712's `screen_FlushOut(.., 8, 0, 0, 0)` frames a memory
  in EoS's warm flashback tint (as chapter 4's m02d0112): `SKY_VISION_TINT_WARM`.

## Free roam

From (7, 0) every map of gs181's free roam shows EoS's um06 sets
(`tools/event_editor/ch3/free_roam.py`'s CH6A/CH6B/CH6C, spliced into
chapter 3's station file):

```bash
python3 tools/event_editor/ch3/free_roam.py EOS.nds
python3 tools/event_editor/ch6/free_roam_splice.py
```

- ch6a, um06 sector 2, (7, 0)-(7, 1): Chatot, Loudred, Diglett on B2F;
  Wigglytuff. At (7, 1) B2F's sector 21 adds the trigger in front of the
  ladder (EVENT_M06_02).
- ch6b, um06 sector 3, (7, 2)-(7, 5): the B1F crowd, Treasure Town's
  townsfolk, Wigglytuff, Chatot and Loudred.
- ch6c, um06 sector 5, (7, 6): Team Skull on B1F with the crew.
- Sharpedo Bluff: Dugtrio with EoS's own lines (um0601 from (7, 2), um0602
  at (7, 6): `tools/event_editor/ch6b/bluff_talk.py`).
- Spinda's Café (um06 sectors 35 + 36 from (7, 3), 5 at (7, 6)) and the Hot
  Spring (um06 sector 3, 5 at (7, 6)): SkyChapter6b.md, "Free roam"
  (`tools/event_editor/ch6b/cafe_spring.py`).
- The café's opening (EoS s30a0201-0202) plays at (7, 2) from a crossroads exit
  and sets (7, 3): SkyDemake.md, "Spinda's Café and Treasure Town's services".

Left out: EoS's empty um0600 stubs.

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH6_START`: (7, 0), the morning with the card.
- `make DEBUG_BOOT_EVENT=SKY_CH6_SENTRY_START`: the third morning (7, 2)
  after EVENT_M06_03: EVENT_M06_04 (sentry duty), then (7, 5) and EVENT_M06_05.

## Tests

`scripts/cloud/sky_regression.sh --rom ch6 --rom ch6sentry`
([`checks/chapter6.py`](../../scripts/cloud/sky_regression/checks/chapter6.py)):
`ch6` plays the card (compared with chapter6.png), the morning, Continue,
EVENT_M06_01 to (7, 1), the walk up B2F to the ladder and EVENT_M06_02 to
(7, 2) on B1F, checking each scene's map in EoS's order and the gas's
purple on screen; `ch6sentry` plays EVENT_M06_04 (the mini-game: its lines
name the hero and partner, bound by `SKY_SENTRY_DUTY_EVENT` itself), the
day's end, (7, 5) and EVENT_M06_05 to (7, 6). `ch5cave` now ends at chapter
6's morning. Snapshots: `SKY_CH5_SNAPS=1 SKY_SNAP_ROMS=ch6,ch6sentry ... -k
snaps` (SkyChapter5.md, Tests).
