# Sky demake: Spinda's Café and Treasure Town's services

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## Spinda's Café and Treasure Town's services

What is open depends only on the scenario, so a jump with the debug menu's
Scenes list finds the same town as the story.

**The café's story** (EoS S30_01..03, `events/sky/scenes/sky_d08p02_scenes.scene`,
station gs194 on `MAP_SKY_SPINDA_CAFE_EV`; started from the crossroads' exits by
`SKY_CAFE_STORY_EVENT`, `src/data/ground/sky/sky_cafe_events.h`):

| Scenario | EoS | What plays |
|---|---|---|
| (6, 2), (6, 3) | s30a0101 | Spinda's dream at the crossroads; sets (6, 4) |
| (7, 2) | s30a0201, s30a0202 | the café's opening; sets (7, 3) |
| (8, 4) | s30a0301..0304 | Project P (its four slides, `SKY_OBJ_S14P01A1..4`); sets (8, 5) |
| (8, 5) | | the next crossroads entry sets (8, 6) |

As in EoS, the chapter 6 day end leaves (8, 4) and (8, 5) alone: the café's
story is the way on. From (6, 4) the crossroads shows the café's stairs
(`MAP_SKY_CROSSROADS_OPEN`, EoS's P01P03A art). From (7, 2) Spinda's counter
opens Red's Juice Bar with EoS's mixing dialogue and Spinda's dance (the
counter talk cues Spinda's own actor), and Wynaut's counter the Recycle Shop
(EoS's own: [SpindaCafe.md](SpindaCafe.md), "Recycle Shop, sky build"; `src/sky_recycle_shop.h`).

Project P's slides are 15 sprite VRAM units each (of 22), so each slide is
removed when the next shows. `SKY_SHOW_MAP SKY_MAP_ONLY_HIDDEN` hides the map
and keeps the sprites (EoS's level S14P01A is the slides on black). The four
slides share one palette: `tools/add_sky_ornament.py --merge-palette` (one per
other WAN) merges their palette rows, and `--share-palette` points the others
at it. `tools/convert_eos_wan_to_ax.py` now converts WANs whose fragments use
several palette rows.

**Treasure Town** (gs181 g8 sectors 36, 37; g9 sector 31):

| From | Who | Where | Service |
|---|---|---|---|
| (8, 0) | Electivire (`NPC_EREKIBURU`) | square (23, 20.5), counter (23, 22.5) | Red's Link Shop with EoS's Electivire lines (`LINK_SHOP_KEEPER`, `gulpin_shop_usa.h`; always the awake mode) |
| (12, 0) | Chansey (`NPC_RAKKII`, `SKY_LIVES_CHANSEY`) | square (34, 44.5) | Chansey Day Care: the Egg a job paid hatches there ([SkyTreasure.md](SkyTreasure.md)) |
| (12, 0) | Xatu (`NPC_NEITYIO`, `SKY_LIVES_XATU`) | west side (30, 43.5), ledge (30, 45.5) | Xatu Appraisal: opens a treasure box for 150 Poké ([SkyTreasure.md](SkyTreasure.md)) |

Checks: `cafe_spring` (the Juice Bar), `town_shops` (ROM `shops`, (12, 5)).
