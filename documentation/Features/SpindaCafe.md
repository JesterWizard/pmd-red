# Spinda's Café (Whiscash Pond)

---

## Index

- [Introduction](#introduction)
- [Behavior](#behavior)
- [New Items](#new-items)
- [Explorers of Sky demake](#explorers-of-sky-demake)
- [Code Locations](#code-locations)
- [Limitations](#limitations)

---

## Introduction

Adds a PMD2-style **Spinda's Café** entered from Whiscash Pond (north of Pokémon Square): stairs + café sign ornaments on the west grass warp into an indoor café map with the Juice Bar (Spinda) and Recycle Shop (Wynaut). Wobbuffet is present and only says his name. Spinda dances while mixing each drink, and team members other than the leader and partner relax at the tables.

![Ordering a drink: Spinda hops, spins and serves it](images/spinda_dance.gif)

Toggle: `gRuntimeConfig.spinda_cafe` in [`configs/runtime.c`](../../configs/runtime.c) (default `TRUE`).

Unlock: stairs + indoor staff after `QUEST_CAN_ACCESS_JOBS`.

---

## Behavior

### Entrance (Whiscash Pond)

- Stairs ornament at `{15,45}` with café **sign** at `{18,45}` on the west grass (group 31).
- Stepping on the 3×3 warp event enters `MAP_SPINDA_CAFE`.
- Outdoor café NPCs are **not** on the pond; staff live only inside.

### Juice Bar (Spinda)

1. Mix Drink → pick a Toolbox food item (berries / seeds / vitamins / food / gummis).
2. Pick a teammate currently on the active team.
3. Item is consumed. Message flow (EoS s30a0701):
   - Spinda: " Added the [item]..." (EoS Joyous face).
   - Wobbuffet: " That's right!"
   - **Spinda's dance:** Spinda says "Shake it this way...", "Shake it that way...",
     "And stir it all around..." and "And it's done!" while EoS's own mixing
     animations play (`SetAnimation` 24 / 25 / 26, the converted ground groups
     15 / 16 / 17 from `MONSTER/m_ground.bin`). The shake/stir lines use EoS's
     `FACE_SIGH`, and "And it's done!" returns to `FACE_JOYOUS`; Spinda then
     turns back and hops.
   - Spinda: "Ta-da! Here you go〜♪"
   - **System:** `{NAME} drank the juice!`
   - Spinda reacts with EoS's Joyous / Normal / Worried faces; the vanilla
     Happy / Sad faces are not used. Miracle has its own line.
   - **System:** IQ / Attack / Defense / HP / level / Ginseng rises (amounts via `{VALUE_0}`).
   - **System:** If IQ rose past a skill threshold, each newly available IQ skill is announced (same as gummi feeding).
4. Effects:
   - **Permanent base (always):**
     - **Gummi:** type IQ via `GetGummiItemStatBoost` + at least one offense stat.
     - **Protein / Calcium / Iron / Zinc:** +3 to the matching offense stat.
     - **Life Seed:** +3 max HP; **Sitrus Berry:** +2 max HP.
     - **Joy Seed:** +1 level (stats/moves like a normal level-up).
     - **Ginseng:** +1 (12% +3) power on the set move, same as dungeon Ginseng.
     - **Doom Seed:** no positive effect (no level loss).
   - **Good feeling** (per-item chance; skipped for vitamins / Joy / Life / Sitrus / Doom / Hunger): ingredient-specific +IQ and/or +HP from [`src/data/spinda_juice_effects.h`](../../src/data/spinda_juice_effects.h). Gummis use 25% for +2 IQ.
   - **Miracle** (~1%; Hunger Seed allowed, other permanent boosters not): +2–5 to one of HP / Atk / Sp.Atk / Def / Sp.Def / IQ, on top of the base effect.

### Recycle Shop, sky build (`STORY=sky`)

The sky build runs Explorers of Sky's shop itself (`src/sky_recycle_shop.h`), read out of the NA ROM: the menus and trades from overlay 20, the draw from `SCRIPT/P01P04A/s30a0601.ssb`, the trade table from `arm9.bin` (0x020988CC) and the prize tables from `TABLEDAT/item04.dat`..`item15.dat` (`src/data/sky_recycle_shop.h`).

- **Menu:** Recycle / Prize Ticket / Info / Cancel.
- **Recycle:** ten fixed item trades that unlock as trades add up (0, 2, 4, 8, 10, .. 20) and the four tickets (4 / 6 / 8 / 10 of any items; Silver and Gold at those ranks, Prism at Diamond). Each trade counts once. Items come from storage and the bag together: fixed costs are taken from storage first; for a ticket you pick the items (A adds one, B takes one back). Throwing items and tickets can't be picked.
- **Offer:** from 22 trades on, one unlocked Offer at a time (Protein, Calcium, Iron, Zinc, Link Box, Life Seed, Curve Band, No-Aim Scope, Patsy Band, Joy Seed). It lasts two days, a day being one dungeon adventure; once traded it is sold out until the next day.
- **Tickets:** a traded ticket can be redeemed at once or kept. **Prize Ticket** draws with one from the bag.
- **Bonus:** 6–20 % of trades (per the table) come with a bonus ticket, redeemed then or thrown away.
- **Draw:** Red / Blue / Yellow card (cosmetic), then loss, win, a fake big win (consolation prize) or a big win:

| Ticket | Loss | Win | Fake big win | Big win |
|---|---|---|---|---|
| Prize | 51 % | 30 % | 15 % | 4 % |
| Silver | 51 % | 40 % | 5 % | 4 % |
| Gold | 41 % | 40 % | 10 % | 9 % |
| Prism | 31 % | 45 % | 10 % | 14 % |

Differences from the DS:

- Prizes Red doesn't have are left out of the tables (the Gen 4 TMs, Nectar, IQ Booster, Miracle Chest, Vile and Vanish Seed, Foe-Hold Orb); the rest keep their weights.
- Prism Tickets need Diamond Rank (EoS: Hyper, a rank Red doesn't have).
- The onlookers of the fake big win aren't staged (its lines are).
- The requirement list shares the one screen with the item list.

**Big-win dance.** On EoS's café map a big win stages s30a0601's dance: Ludicolo and four Bellossom come out from behind the counters to EoS's "Ludicolo Dance", with their EoS sprites and every ground group (`ludicolosky`, `bellossomsky`). The camera pans from the hero to the floor as the DS's (`SKY_CAMERA_PAN_TO`), the floor whites out at the end, and Wynaut, Wobbuffet and Spinda dance behind their counters. The shop returns result 0; the keepers' talk script spawns the sectors of gs181 (20: the keepers with dance scripts; 17 / 18 / 19: Ludicolo, then the Bellossom in pairs), cues them (cues 42 / 43 / 45 / 46), puts the keepers back (sector 1), and `SPECIAL_TEXT_RECYCLE_SHOP_RESUME` gives the prize. The dancers' scripts (`g17_dance_*` in `events/sky/scenes/sky_d02p02_scenes.scene`) are written by hand: `tools/event_editor/ch6b/cafe_spring.py` doesn't generate them. EoS's animation ids 42 / 43 / 44 are 30 / 31 / 32 in Red's table.

Saved: the trade count (`itemsRecycled`), the Offer and its day. Saves from before this hold no Offer. The check is `recycle_shop` (`sky_regression.sh --rom recycle`).

### Recycle Shop (Wynaut / Wobbuffet), Red story

Modelled on Explorers of Sky's shop, with Red's items. Menu: **Trade / Get Ticket / Lottery / Info / Cancel**.

![Recycle Shop menus, a lottery draw, and a teammate at a café table](images/spinda_cafe_recycle.png)

**Trade.** Fixed offers of the form "give N × item A, get item B". Five offers per page, plus **More Offers** when more are unlocked. Offers unlock as the lifetime recycle count (`itemsRecycled`) grows. Trades and ticket exchanges both add to it.

| Unlock at | Reward | Cost |
|---|---|---|
| 0 | Oran Berry | 2 Plain Seed |
| 0 | Big Apple | 2 Apple |
| 0 | Max Elixir | 3 Oran Berry |
| 4 | Heal Seed | 2 Pecha Berry |
| 6 | Sitrus Berry | 3 Oran Berry |
| 8 | Huge Apple | 2 Big Apple |
| 10 | Reviver Seed | 2 Escape Orb |
| 12 | Escape Orb | 2 Warp Seed |
| 14 | Power Band | 3 Blast Seed |
| 16 | Def. Scarf | 3 Sleep Seed |
| 18 | Special Band | 3 Totter Seed |
| 20 | Zinc Band | 3 Stun Seed |
| 25 | Joy Seed | 2 Sitrus Berry |
| 30 | Life Seed | 2 Huge Apple |
| 40 | Gold Gummi | 3 White Gummi |
| 50 | Reviver Orb | 2 Reviver Seed |
| 60 | Gold Ribbon | 3 Life Seed |
| 80 | Wonder Gummi | 3 Gold Gummi |

**Get Ticket.** Recycle any Toolbox items for a ticket. Sky's costs and rank gates:

| Ticket | Items to recycle | Rank needed | Lottery odds (loss / win / big win) |
|---|---|---|---|
| Prize Ticket | 4 | Normal | 65 / 30 / 5 % |
| Silver Ticket | 6 | Silver | 55 / 40 / 5 % |
| Gold Ticket | 8 | Gold | 45 / 45 / 10 % |
| Prism Ticket | 10 | Diamond | 30 / 50 / 20 % |

Stackable throwables (Stick, Iron Thorn, Silver Spike, Geo Pebble, thrown categories), money, Link Boxes and tickets cannot be recycled.

**Lottery.** Pick a ticket you hold (the menu shows how many of each you have), then **Left / Middle / Right Card**. The card only picks the draw; the outcome is rolled from the ticket's odds:

- **Loss:** a consolation item from the loss pool ("Aww... Not a winner. Take the … anyway!").
- **Win / big win:** a prize from that tier's pool, with a winning jingle. Big wins can award a higher ticket (Prize → Silver/Gold, Silver → Gold, Gold → Prism) and the Prism big-win pool holds the Wonder Gummi.

Pools are in [`src/data/recycle_shop.h`](../../src/data/recycle_shop.h).

**Bonus draw.** After a trade or ticket exchange there is a 1-in-32 chance of a free Prize Ticket draw.

If the Toolbox is full, the reward goes to storage and Wynaut says so.

### Team tables

Team members on the active team, other than the leader and the partner, sit beside the café tables (dynamic lives kinds 10–13). Empty slots don't spawn. Talk to one for a random café line (six lines). Recruits have no portrait, the same as vanilla team-base talk (legendaries excepted).

The café ignores `QUEST_CAN_DEPOSIT_PARTNER` when choosing members, so the partner never takes a table seat.

Progress (`itemsRecycled`) is saved in a `SPINDA_CAFE_SAVE_SIZE` (0x20) flash chunk after achievements. Saves from the older shop stored one abstract ticket (`ticketType`). On the first shop visit it is converted into the matching ticket item.

---

## New Items

Five items use the free IDs 240–244 (`NUMBER_OF_ITEM_IDS` is now 245):

| ID | Item | Category | Notes |
|---|---|---|---|
| 240 | Prize Ticket | Other | Red card sprite, sells for 100 |
| 241 | Silver Ticket | Other | Grey card, 200 |
| 242 | Gold Ticket | Other | Gold card, 400 |
| 243 | Prism Ticket | Other | Blue card, 800 |
| 244 | Wonder Gummi | Food / Gummi | Counts as the gummi type that suits the eater best (highest IQ gain for its types). Works in dungeons, from the Toolbox, and at the Juice Bar. |

The items are never in dungeon spawn tables or mail-job rewards. They are listed in `gInvalidItemIDs`, and the mail-job loop stops at `ITEM_FIRST_CUSTOM`.

Adding more items: append to [`data/item/item_data.json`](../../data/item/item_data.json), `item_names.s`, `item_descriptions.s`, `include/constants/item.h`, `src/effect_data.c`, the `tools/dungeonjson` item map, and the RescueEditor name/sprite/palette arrays. Spawn sets re-encode automatically: `make/dungeon_item.mk` depends on the `dungeonjson` tool, and the decoders clamp at the end of the array.

---

## Explorers of Sky demake

The sky build (`STORY=sky`) has EoS's café under the crossroads
(`MAP_SKY_SPINDA_CAFE`, EoS P01P04A). Its story scenes, and when the Juice Bar
and the Recycle Shop open, are in
[SkyDemake.md](SkyServices.md#spindas-café-and-treasure-towns-services). The
shops are this page's menus. The keepers stand behind counters, so A at a
counter runs the talk on the hero; the Juice Bar talk cues Spinda's own
actor, so EoS's mixing dialogue and dance play there too. Each `SPECIAL_TEXT`
result's `COND_EQUAL` must come right after it (after a `LABEL` it is skipped).

**Juice Bar, as the DS runs it** (compared screen by screen): the welcome
already has the menu (Order / Info / Cancel); the picked item has Give / Info /
Exit; the drinker has Drink / Summary / Moves / Check IQ / Exit; "Use X to make
a drink for NAME?" Yes / No ("No": "Please select another ingredient."). After
the dance: a good-feeling line if one rolled, "NAME drank the Oran Berry
Smoothie!" (EoS's 18 drink names, picked at random), a flavor line, then the
stat messages in EoS's wording or "NAME felt happy!". The text is in
`src/data/sky_spinda_juice.h`. Still different: the item list is Red's whole
bag, the drinker is picked from a menu under Spinda's question instead of EoS's
list window, and the thresholds between EoS's four "IQ went up" lines are
guesses. The Red-story bar keeps its old flow.

**Recycle Shop:** the list is headed "Item" or "Offer", and the picked item has
Recycle / Info / Cancel. The requirement window shares the screen with the list
(EoS puts it on the top screen, headed "Trade Requirement | Held").

## Code Locations

| Area | Paths |
|------|--------|
| Toggle | [`include/runtime.h`](../../include/runtime.h), [`configs/runtime.c`](../../configs/runtime.c) |
| Pond stairs / warp | [`src/data/ground/vanilla/ground_data_t01p02a_station.h`](../../src/data/ground/vanilla/ground_data_t01p02a_station.h) / [`custom/`](../../src/data/ground/custom/) (group 31; keep both packs in sync) |
| Indoor map / NPCs | [`src/data/ground/vanilla/ground_data_cafe_station.h`](../../src/data/ground/vanilla/ground_data_cafe_station.h) / [`custom/`](../../src/data/ground/custom/) (`MAP_SPINDA_CAFE` / gs229) |
| Map conversion | [`src/ground_map_conversion_table.c`](../../src/ground_map_conversion_table.c) (`unk0 = 6` dual-layer) |
| Map art source | [`graphics/custom/spinda_cafe.png`](../../graphics/custom/spinda_cafe.png) → `data/map_bg/T01P08*` via [`tools/convert_ground_map_png.py`](../../tools/convert_ground_map_png.py); VRAM streaming in [`src/ground_bg_tile_stream.c`](../../src/ground_bg_tile_stream.c) |
| Stairs / sign ornaments | [`graphics/ornament/Stairs01/`](../../graphics/ornament/Stairs01/), [`graphics/ornament/Sign01/`](../../graphics/ornament/Sign01/), [`src/data/ornament/stairs01.h`](../../src/data/ornament/stairs01.h), [`src/data/ornament/sign01.h`](../../src/data/ornament/sign01.h) (from [`graphics/custom/spinda_cafe_stairs.png`](../../graphics/custom/spinda_cafe_stairs.png) / [`spinda_cafe_sign.png`](../../graphics/custom/spinda_cafe_sign.png)) |
| Special text | [`include/constants/script_cmd.h`](../../include/constants/script_cmd.h), [`src/textbox.c`](../../src/textbox.c) |
| Juice Bar | [`src/spinda_cafe.c`](../../src/spinda_cafe.c), [`include/spinda_cafe.h`](../../include/spinda_cafe.h) |
| Good-feeling table | [`src/data/spinda_juice_effects.h`](../../src/data/spinda_juice_effects.h) |
| Recycle Shop | [`src/recycle_shop.c`](../../src/recycle_shop.c), offers / tickets / pools in [`src/data/recycle_shop.h`](../../src/data/recycle_shop.h) |
| Spinda's dance | Juice Bar talk + Spinda's behaviour script in the café station files (cues 40 / 41); it plays EoS `SetAnimation` 24 / 25 / 26 (converted ground groups 15 / 16 / 17), and `SPECIAL_TEXT_SPINDA_JUICE_SERVE` resumes the order after the dance. Each of the two Juice Bar texts returns -1 when the player leaves; its `COND_EQUAL(-1, …)` must come right after the `SPECIAL_TEXT` (a result is only matched by the COND commands directly after it, not after a `LABEL`), or leaving loops back into the dance |
| Team tables | Café lives kinds 10–13; member selection `GetTeamSlotMembers` in [`src/ground_lives.c`](../../src/ground_lives.c) |
| New items | [`include/constants/item.h`](../../include/constants/item.h), [`data/item/`](../../data/item/), Wonder Gummi in [`src/items.c`](../../src/items.c) (`GetBestGummiIndexForTypes`) and [`src/dungeon_item_action.c`](../../src/dungeon_item_action.c) |
| Strings | [`src/data/locale/spinda_cafe_usa.h`](../../src/data/locale/spinda_cafe_usa.h) |
| Save | [`src/save.c`](../../src/save.c), `savedSpindaCafe` (reuses former `fill42C`) |

### Map art workflow (BMA is LZ)

The café BMA is read from the committed `data/map_bg_lz/T01P08m.bma.lz` (GMLZ). The BPC `data/map_bg/T01P08c.bpc` stays raw for streaming. Both are referenced in [`src/ground_map_files_10.c`](../../src/ground_map_files_10.c). Regenerating only the raw map is a trap: a new BPC paired with an old BMA garbled the room. The Makefile now has a `ground_lz.stamp` rule. It re-runs `tools/compress_ground_assets.py` whenever a `data/map_bg/*` file (or the script) is newer than the stamp, so the committed `.lz` copies cannot go stale.

1. Edit `graphics/custom/spinda_cafe.png` or `tools/convert_ground_map_png.py`.
2. `python3 tools/convert_ground_map_png.py graphics/custom/spinda_cafe.png`
3. `make` (recompresses automatically).
4. Commit both `data/map_bg` and `data/map_bg_lz` changes.

---

## Limitations

- Indoor art source is **520×400** (~146 colors, ~1840 unique 8×8 tiles). GBA **4bpp** multi-bank BGs cannot reproduce that art 1:1 (some tiles use 16+ colors; co-occurrence exceeds 14×15 palette slots). The café therefore uses **8bpp / 256-color** BG2+BG3 (`gGroundMap8bpp`), with art tiles at **CHARBASE1 indices 128–767** (`0x6000–0xFFFF`, 640 slots — font/chrome at `0x4F00–0x5FFF` preserved like title 8bpp) and maps at **SB 0/1**. Window tile gfx starts at **tile 128** (`ShowWindowsInternal`) so dialogue cannot overwrite those maps; UI (BG0/BG1) maps stay at **SB 6/7** while exploring (256 window tiles). Unique tiles still exceed VRAM, so **[dynamic tile loading](../gba_techniques/DynamicTileLoading.md)** streams the visible window from an **uncompressed ROM BPC**. Convert with `tools/convert_ground_map_png.py --bpp 8` (asserts 100% PNG match). Map conversion stays **`unk0 = 6`** so sprites sit between layers — do not use `unk0 = 5`. The 640-slot pool covers typical top-of-room windows (~550–630 unique); Remap uses two-pass stamp-then-alloc over the full **32×24** buffer.
- **Wide UI (dynamic):** `ShowWindows` counts the window stack. If it needs more than 256 tiles, art tilemaps move to **SB 30/31** (streamer pool capped at 704), window gfx loads from **tile 2** in low VRAM (`0x06000000+`), and art cells under each menu rect are cleared (invisible under opaque UI — frees those streamer tiles). BG2/BG3 stay on so the café remains visible around menus. Closing remaps art back to SB 0/1. Dialogue width / Toolbox row caps still avoid flipping for small boxes. A dialogue that will open a menu reserves the menu's tiles up front (`gGroundMap8bppUiReserveTiles`), so wide UI is chosen before the text is drawn. Switching later would move the window tiles and blank the dialogue and portrait.
- **Collision (hand-authored):** for rows `0..37` the walkable tiles come from `CAFE_WALKABLE_SPANS` in [`tools/convert_ground_map_png.py`](../../tools/convert_ground_map_png.py) (inclusive x spans per row; unlisted rows are solid). Rows `38+` (the stairs) still use the luminance heuristic. `CAFE_BAR_RECTS`, `CAFE_TABLE_DISKS` and `CAFE_NPC_WALKABLE` were removed. Counters are solid through `y=19`, and the player can stand directly in front of them at `y=20` (the old invisible blocks on rows 20–22 are gone). The back wall and ceiling (rows 0–14) and the side walls are solid, so the player can no longer climb the walls. Tables, plants, crates, barrels and signs are solid and match the art. Walkable tiles went from 1081 to 680.
- **Talk zones:** the three invisible kind-4 objects in `s_gs229_g1_s0_objs` (in both `ground_data_cafe_station.h` packs) moved from `y=22` to the counter's front row `y=19`. Spinda's is 15 tiles wide, centred at x=20 (half-tile). Wynaut's is 7 wide at x=40 and Wobbuffet's is 7 wide at x=47. Pressing A anywhere along a counter's front talks to that counter's staff (verified in-game for all three).
- **Bar occlusion:** `CAFE_BAR_FG_RECTS = ()`, so **BMA layer0 (BG2)** is empty. Spinda, Wynaut and Wobbuffet draw over the counter's back edge. Their feet are no longer hidden under a 4px lip. The map conversion entry stays `unk0 = 6`.
- **Streaming stalls:** the remaining lag is isolated single frames when first entering the top of the room, where many new tiles arrive at once. The per-frame cost is in [DynamicTileLoading](../gba_techniques/DynamicTileLoading.md#frame-loop).
- No cup-dungeon unlocks, door recruits, or Project P dungeon unlocks.
- No bad drinks (Hunger / Grimy lookalike stat drops).
- Good-feeling chances are approximate (community-tested rates), not decomp-verified.
- Trade offers and prize pools are Red-adapted, not a full Sky dump. Ticket costs, rank gates and Prize/Silver odds follow Sky; Gold/Prism odds are estimates.
- The lottery is a menu pick; there is no card-flip animation.
- Picked items are not marked in the Toolbox list during a ticket exchange. Picking the same slot twice is refused.
- Stairs / NPC positions may need in-game tuning.
- **Known, not fixed:** Wobbuffet's speaker name shows "Invalidity:" instead of "Wobbuffet:" (pre-existing).
- Spinda's drink dialogue and dance follow EoS s30a0701 (`Shake it this way...`,
  `And it's done!`) after the EoS welcome / pick / confirm lines.
