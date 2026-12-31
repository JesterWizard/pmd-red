# Sky demake: treasure boxes, Xatu Appraisal, Eggs and Chansey Day Care

Sky build only (`STORY=sky`); the vanilla build has none of this.

In Explorers of Sky, jobs can pay a **treasure box** or an **Egg**. Xatu
Appraisal in Treasure Town opens a box for a fee. Chansey Day Care keeps an
Egg until it hatches, and the Pokémon can then join the team. This port adds
both, open from scenario (12, 0) as Xatu and Chansey are
([SkyDemake.md](SkyServices.md#spindas-café-and-treasure-towns-services)).

## The boxes (items 260-271)

Gorgeous, Heavy, Shiny, Nifty, Dainty, Glittery, Pretty, Deluxe, Light, Cute,
Hard and Sinister Box: EoS's names and 4-line descriptions ("...Have it
opened by {Xatu}..."), sold for 200 Poké, as EoS's Link Box (`CATEGORY_OTHER`,
no use in a dungeon). Their data is in `data/item/item_data_sky.inc`,
`item_names_sky.s` and `item_descriptions_sky.s`; ids are in
`include/constants/item.h` (`ITEM_FIRST_BOX` .. `ITEM_LAST_BOX`,
`NUMBER_OF_ITEM_IDS` 272). Ids past 255 already fit the save format
([EosItems.md](EosItems.md#item-ids-past-255)).

What a box holds uses EoS's odds for a box a monster drops (overlay 29 at
0x23460dc; the weights are each species' `monster.md` record at +0x3C, the
same 21/27/28 for every starter family): 21 in 76 an ordinary item, 27 in 76
the species' first 1-star Exclusive Item (the "Claw"), 28 in 76 its second.
The species is the leader's or the partner's (`SkyExcl_BoxItem`). Ordinary
items come from the box's own themed list (`sBoxContents`,
`src/sky_treasure.c`): ribbons in the Gorgeous Box, evolution stones in the
Shiny Box, and so on.

Differences from EoS: the roll is made at appraisal, not when the box is
made; EoS takes the ordinary item from the dungeon's floor items, which a job
reward has none of; monsters drop no boxes (they come from jobs); 3-star items
come only from the Swap Shop.

## Xatu Appraisal (`src/sky_appraisal.c`)

`SPECIAL_TEXT SPECIAL_TEXT_SKY_APPRAISAL` (Xatu's talk,
`events/sky/scenes/sky_d02p02_scenes.scene`). EoS's lines are
`MESSAGE/text_e.str` 982-995: the welcome and the 150 Poké fee
(`SKY_APPRAISAL_FEE`); "you have no items in need of appraisal" without a box;
the bag to pick a box (any other item: "that is no box for me to appraise");
"Your Gorgeous Box? And you will pay 150 Poké?"; then "Within the box... was
this <item>!". The item takes the box's bag slot. With too little money,
Xatu says "you are short on money".

## Eggs and Chansey Day Care (`src/sky_day_care.c`)

The Egg a job pays goes straight to Chansey, as in EoS. Its species and days
are two sky-only script vars, `SKY_EGG_SPECIES` (s16) and `SKY_EGG_DAYS`
(u8), in bytes of the script-var buffer that older saves hold as zero (no Egg).
So the save layout does not change. One Egg at a time: a job does not offer an
Egg while one is held or another Egg job is on the boards or in the Job List.

- An Egg takes three days to hatch (`SKY_EGG_HATCH_DAYS`): each day's end
  (`SkyBoards_NewDay`, `src/pelipper_board.c`) counts one off.
- Chansey (`SPECIAL_TEXT_SKY_DAY_CARE`): Check Egg / Info / Cancel, with EoS's
  lines (`text_e.str` 913-920): the Egg is well, almost ready, or hatching.
  Then "Accept <species> into the team?". Yes: it joins at level 1
  (`TryAddLevel1PokemonToRecruited`; its Friend Area is unlocked if needed).
  No: it goes off on its own. If the team is full, Chansey keeps the hatched
  Pokémon until there is room.
- The species is one of 11 baby Pokémon whose sprites the sky build links
  (`sSkyEggSpecies`: Pichu, Togepi, Elekid, Magby, Azurill, Wynaut, Budew,
  Chingling, Bonsly, Munchlax, Riolu; `tools/sky_sprite_keep.py` scans the
  file).

## Job rewards

From scenario (12, 1), a new job (`GeneratePelipperJobs`,
`src/code_80958E8.c`) can pay a box (about 2 in 16) or an Egg (1 in 16) in
place of Red's reward (3 in 16 when no Egg can be offered). The roll is a hash of the job's dungeon seed and
client, not the RNG, so the story's random numbers are unchanged.

- `WonderMail.rewardType` 11 (`SKY_REWARD_TYPE_BOX`) and 12
  (`SKY_REWARD_TYPE_EGG`) fit its saved 4 bits. `itemReward` is the box kind or
  the Egg's index.
- `sub_803C21C` (`src/code_803C1B4.c`) makes them `MissionRewards` types 6 and
  7. The reward screen (`src/mission_reward.c`) gives the box like an item,
  and the Egg with EoS's "please take this Egg" and "received an Egg!"
  (`text_e.str` 657, 625). If an Egg is already in Chansey's care, it pays a
  box instead.
- The Job List and the boards name the reward ("Gorgeous Box", "Egg";
  `src/pokemon_mail.c`).

## Tests

```bash
scripts/cloud/sky_regression.sh --rom treasure --rom jobtreasure --rom tools
```

- `treasure` (ROM `make DEBUG_SKY_TREASURE=1`, Treasure Town at (12, 5)): the
  new game starts with a Gorgeous Box, 1000 Poké and an Egg due to hatch
  (`SkyTreasure_DebugSetup`). Chansey hatches it and the Pichu joins; Xatu
  opens the box, money 850.
- `job_treasure` (ROM `jobtreasure`, `SKY_JOB_REWARD_DEBUG_EVENT` and
  `DEBUG_SKY_TREASURE=2`): the two jobs done pay a Sinister Box and an Egg.
- `items_table`: the boxes' names and ids.
