# Sky demake: Explorers of Sky's items

The sky build (`STORY=sky`) has the 15 items EoS added to Red's catalogue,
as Red items 245-259. The vanilla build (`STORY=vanilla`) has none of this
and stays byte-identical (the regression suite's `vanilla_sha1`).

| Id | Item | Effect (from EoS's item text) |
|---|---|---|
| 245 | X-Eye Seed | Cross-eyed: hallucinations (Red's `CrossEyeVisionTarget`) |
| 246 | Pure Seed | Warps the Pokémon to the stairs (`WarpTarget` type 1) |
| 247 | Violent Seed | Attack and Sp. Atk. to their maximums (stage 20) |
| 248 | Dropeye Seed | `STATUS_DROPEYE`: the floor is dark around the Pokémon, even in rooms, for the floor |
| 249 | Reviser Seed | With **Item Master**, held or in the bag, it revives a fainted Pokémon and becomes a Plain Seed (as the Reviver Seed does there). Eaten, it does nothing |
| 250 | Slip Seed | `STATUS_SLIP`: walks on the floor's water for the floor (nothing on a lava floor) |
| 251 | Via Seed | A random warp on the floor |
| 252 | Dough Seed | Eaten by a team member: 4 more piles of Poké on the next floor |
| 253 | Mix Elixir | Restores a Linoone's PP. Other Pokémon: no effect |
| 254 | Oren Berry | 10 damage (EoS overlay 10's value) |
| 255 | Spurn Orb | Warps the room's enemies |
| 256 | All-Mach Orb | Speeds up every team member on the floor |
| 257 | Foe-Fear Orb | The room's enemies cower ("Terrified") |
| 258 | All-Hit Orb | Focus Energy on the team in the room (critical hits) |
| 259 | Foe-Seal Orb | Pauses the room's enemies (Red's pause turns) |

Ids 497-504 (after the Exclusive Items, so no saved id moves) are EoS's
lookalike items, its Vile Seed and the Sky Gift:

| Id | Item | Effect |
|---|---|---|
| 497 | Vile Seed | Defense and Sp. Def. to their lowest, a little belly |
| 498 | Gravelyrock | Eaten: belly; raises Bonsly's and Sudowoodo's IQ |
| 499 | No-Slip Cap | Held: 1% a turn an item in the bag gets sticky |
| 500 | Gone Pebble | Used: enduring ("sobs") |
| 501 | Wander Gummi | Eaten: blinker |
| 502 | Gaggle Specs | Held: foes hit the holder more (as the Detect Band, reversed) |
| 503 | Y-Ray Specs | Leader: no items or enemies on the map; anyone else: blinker |
| 504 | Sky Gift | Sent to friends at Shaymin's Delivery Service (below); sells |

The floors spawn them past the per-id spawn tables from the EoS floor lists
(`SkyStory_GetExtraFloorItem`, `src/sky_story.c`). Storage counts past 497 are
saved in their own chunk after the runtime config (`SaveSkyStorage`, a magic
byte: an older save has none). EoS's No-Stick Cap is Red's.

EoS's Foe-Hold Orb is Red's Petrify Orb (EoS renamed it).

Ids 260-271 are EoS's twelve treasure boxes (Gorgeous, Heavy, Shiny, Nifty,
Dainty, Glittery, Pretty, Deluxe, Light, Cute, Hard, Sinister Box): jobs pay
them and Xatu Appraisal opens them. See [SkyTreasure.md](SkyTreasure.md).

They appear where EoS puts them: the EoS floors' item lists
(`tools/make_sky_dungeon_floors.py`, `src/data/sky_*_floors.h`) carry them
with EoS's weights, including EoS's guaranteed Oren Berry on Drenched Bluff
B5F. Before this, X-Eye Seed stood in as a Totter Seed and the rest were left
out. As in Red, the AI's item weights (`dungeon_ai_item_weight.c`) give
items it does not list a weight of 0, so the AI does not use these.

## The rest of EoS's items (ids 505-632)

With these, the sky build has every EoS item apart from Exclusive Items: of
those it has only the ones below (species you can start as); the type ones and
other species' are not ported. (EoS's Foe-Hold Orb is Red's Petrify Orb.) `tools/make_sky_more_items.py baserom.nds`
writes them (`include/constants/sky_more_items.h`, `src/data/sky_more_items.h`,
`data/item/item_*_sky_more.*`); the logic is `src/sky_more_items.c`.

| Items | Effect in the demake |
|---|---|
| Gold Thorn, Rare Fossil | Thrown, as the Silver Spike and the Geo Pebble |
| Gabite Scale | Heals (as a Heal Seed) |
| Golden Seed | 5 levels |
| Vanish Seed | Invisible |
| Nectar | IQ up |
| Golden Apple | Belly full, and its maximum up |
| 16 Bows | Held: all four stats up a little |
| Space Globe | Held: Attack and Sp. Atk. up a lot |
| 28 Unown stones | Held by the stone's Unown: attack up |
| Golden Mask .. Sky Melodica (instruments, treasures) | Held by the leader: recruiting up (most for one type only) |
| Miracle and Wonder Chest | Held: a quarter more Exp. |
| IQ Booster | Held: half the floors start with a little IQ |
| Evolution items, Gracidea, Mystery Part, Secret Slab, Wonder Egg, Lost Loot | Only sell; no Use in the dungeon menu |
| 44 TMs | Teach their move to the species EoS lets learn it; the HMs EoS lists as TMs (Cut, Fly, ...) are Red's |

Item descriptions say what they do here, which is simpler than EoS in places.
The EoS floor lists spawn the TMs (and any of the others they list) as EoS
does; the other new items are not on floors and come from Sky Gift replies.

## Sky Gifts and friend delivery

At Shaymin's Delivery Service (the village, after Sky Peak is open) you send
a Sky Gift from the bag to one of 11 friends, one on the way to each at a
time. Each day that passes, a gift on its way arrives with a 70% chance (EoS's
odds); Spinda then hands over the reply and an item at the café, if the bag
has room. The item is rolled from the demake's own table
(`src/sky_delivery.c`): EoS's reward table is not ported. The talk is written
by `tools/event_editor/skypeak/sky_gift.py`; the state is the script variables
`SKY_GIFT_SENT` and `SKY_GIFT_ARRIVED`.

## Item ids past 255

`ItemId` (`include/global.h`) is `u16` in the sky build and Red's `u8` in the
vanilla build. `Item` is `{u8 flags, u8 quantity, ItemId id}` and `BulkItem`
is `{ItemId id, u8 quantity}`. Both stay 4 bytes either way, so no EWRAM
layout changes.

**Saves keep their layout.** An id is still written in 8 bits, and its 9th
bit rides in a bit the old format never set:

- an item slot (bag, storage, quicksave items, mail): flags bit 7
  (`ITEM_FLAG_ID_HIGH`, serialized only; `src/items.c`,
  `src/dungeon_serializer.c`, `src/code_8094F88.c`);
- a held item (no flags): quantity 127 (`HELD_ITEM_ID_HIGH_QTY`), which no
  older save has (quantities stop at 99). Such an item is held singly.

Ids from 512 on use a second bit (`ITEM_FLAG_ID_HIGH2`, flags bit 6; held
items: quantity 126 or 125), so ids up to 1023 fit and older saves load
unchanged. Storage counts of the new items are saved in 4 bits (at most 15),
under a new magic byte; the old record still loads. The chunk is the last
0x80 of `unk448` (sky `SAVE_CHUNKS_SIZE` 0x5B00); a save from before it still
loads (`ReadSaveSector` checks its shorter checksum). The item achievements'
bit array (`itemsEverGot`, a bit per id below 256) leaves ids 256 and up out.

## Exclusive Items

EoS's Exclusive Items for every species the demake can start you with, hero
or partner, their evolutions included: 225 items, ids 272 to 496
(`include/constants/sky_exclusive_items.h`). The type ones are not in: they
would not fit under id 511. `tools/make_sky_exclusive_items.py` generates the
ids, item data, names, descriptions and tables from the DS ROM (names, team
members, rarity, effect, stat boosts and swap recipes are EoS's).

- **In effect** while the item is in the Treasure Bag, on every team member
  of its family (`src/sky_exclusive.c`). The same item twice counts once.
- **Effects** are EoS's, with these stand-ins: extra maximum HP is damage
  scaled by max / (max + 10); more maximum PP and "occasionally no PP" are
  both a 12% chance to spend none; "more treasure" is a 15% chance that a
  foe with no item drops an Oran Berry or an Apple; "find Hidden Stairs"
  shows the floor's stairs on the map (the GBA has no Hidden Stairs).
- **Sources**: 55 in 76 treasure boxes hold one for the leader or partner
  (1 star: EoS's odds, SkyTreasure.md); Croagunk's Swap Shop makes the rest.
- **Swap Shop**: from scenario (8, 3) the first walk up to Croagunk plays
  its opening (EoS m00p0201, `SKY_SWAP_OPEN_EVENT`). "Swap" and "View List"
  open one screen: five rewards a page, and what the highlighted one takes,
  each marked In Bag, In storage or Missing.
- **Storage** holds at most 15 of each id from 480 up: those counts are 4-bit,
  in the spare bytes after the money in the team inventory chunk, so the save
  layout does not move and older saves load.
- **Colour**: the Swap Shop writes their names in EoS's `[CS:Z]` periwinkle;
  the bag and the dungeon log still write them in the item pink.
- Checks: `croagunk_swap`, `treasure`. The dungeon effects have no check.

## Where things are

- Ids and counts: `include/constants/item.h` (`ITEM_X_EYE_SEED` ..
  `ITEM_FOE_SEAL_ORB`, then `ITEM_GORGEOUS_BOX` .. `ITEM_SINISTER_BOX`;
  `NUMBER_OF_ITEM_IDS` is 497 in the sky build, with the Exclusive Items).
- Data: `data/item/item_data_sky.inc`, `item_names_sky.s`,
  `item_descriptions_sky.s`, appended to Red's tables by `data/system_sbin.s`
  in the sky build; their thrown/eaten effect ids are in `src/effect_data.c`.
- Effects: `src/sky_eos_items.c`. The foods and the Mix Elixir go through
  `ApplyBerrySeedEffect` (`src/dungeon_item_action.c`), so they also work
  when thrown. The orbs go through `HandleUseOrbAction_Async`
  (`src/dungeon_ai_attack.c`).
- Statuses: Slip is invisible-class value 4 and Dropeye is blinker-class
  value 4 (`include/constants/status.h`). Both last the floor
  (`dungeon_turn_effects.c`). Their names are `gStatusNames` /
  `gFormattedStatusNames` 89-90 and `gStatusDescriptions` 98-99.
  - Slip: `SkyEntityCrossableTerrain` (`dungeon_logic.c`).
  - Dropeye: the corridor dim and reveal radius in rooms
    (`dungeon_tilemap.c`, `DiscoverMinimap`).
- Reviser Seed: `IS_ITEM_MASTER_REVIVER` (`src/dungeon_damage.c`).
- Dough Seed: `EosItems_SpawnDoughSeedPoke` after `CreateFloorItems`.

## Tests

`scripts/cloud/sky_regression.sh --rom items --rom tools`
([`checks/items.py`](../../scripts/cloud/sky_regression/checks/items.py)).

The `items` ROM (`make DEBUG_EOS_ITEMS=1`, Drenched Bluff) runs
`EosItems_DebugSelfTest_Async` at B1F's start. It:

- writes and reads back an id-259 item slot and an id-256 held item;
- applies the Violent, Slip, Dropeye, X-Eye, Pure, Via, Oren and Dough Seeds
  and the All-Mach Orb to the leader, and records the results;
- on B2F, counts the Dough Seed's Poké piles.

`items_table` checks the data files' names and ids.
