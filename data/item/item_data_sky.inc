@ Explorers of Sky's items (ids 245-259), sky build only: data/system_sbin.s
@ appends them to gItemData. documentation/Features/EosItems.md.

.4byte ItemNameXEyeSeed
.4byte 60
.4byte 30
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 14
.2byte 0
.4byte ItemDescriptionXEyeSeed
.byte 0, 0, 1
.byte 0
.2byte 0
.byte 96
.byte 0, 0
.byte 4
.byte ITEM_ACTION_TYPE_FOOD
.byte 0

.4byte ItemNamePureSeed
.4byte 80
.4byte 40
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 14
.2byte 0
.4byte ItemDescriptionPureSeed
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 97
.byte 0, 0
.byte 4
.byte ITEM_ACTION_TYPE_FOOD
.byte 0

.4byte ItemNameViolentSeed
.4byte 300
.4byte 150
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 14
.2byte 0
.4byte ItemDescriptionViolentSeed
.byte 1, 0, 0
.byte 0
.2byte 0
.byte 92
.byte 0, 0
.byte 4
.byte ITEM_ACTION_TYPE_FOOD
.byte 0

.4byte ItemNameDropeyeSeed
.4byte 60
.4byte 30
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 14
.2byte 0
.4byte ItemDescriptionDropeyeSeed
.byte 0, 0, 1
.byte 0
.2byte 0
.byte 86
.byte 0, 0
.byte 4
.byte ITEM_ACTION_TYPE_FOOD
.byte 0

.4byte ItemNameReviserSeed
.4byte 300
.4byte 150
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 14
.2byte 0
.4byte ItemDescriptionReviserSeed
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 93
.byte 0, 0
.byte 4
.byte ITEM_ACTION_TYPE_FOOD
.byte 0

.4byte ItemNameSlipSeed
.4byte 100
.4byte 50
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 14
.2byte 0
.4byte ItemDescriptionSlipSeed
.byte 1, 0, 0
.byte 0
.2byte 0
.byte 95
.byte 0, 0
.byte 4
.byte ITEM_ACTION_TYPE_FOOD
.byte 0

.4byte ItemNameViaSeed
.4byte 50
.4byte 25
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 14
.2byte 0
.4byte ItemDescriptionViaSeed
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 97
.byte 0, 0
.byte 4
.byte ITEM_ACTION_TYPE_FOOD
.byte 0

.4byte ItemNameDoughSeed
.4byte 100
.4byte 50
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 14
.2byte 0
.4byte ItemDescriptionDoughSeed
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 91
.byte 0, 0
.byte 4
.byte ITEM_ACTION_TYPE_FOOD
.byte 0

.4byte ItemNameMixElixir
.4byte 300
.4byte 150
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 12
.2byte 0
.4byte ItemDescriptionMixElixir
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 101
.byte 0, 0
.byte 8
.byte ITEM_ACTION_TYPE_HEALING
.byte 0

.4byte ItemNameOrenBerry
.4byte 6
.4byte 1
.byte CATEGORY_BERRIES_SEEDS_VITAMINS
.byte 2
.2byte 0
.4byte ItemDescriptionOrenBerry
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 78
.byte 0, 0
.byte 1
.byte ITEM_ACTION_TYPE_FOOD
.byte 0

.4byte ItemNameSpurnOrb
.4byte 300
.4byte 150
.byte CATEGORY_ORBS
.byte 15
.2byte 0
.4byte ItemDescriptionSpurnOrb
.byte 0, 0, 0
.byte 0
.2byte MOVE_WARP
.byte 230
.byte 0, 0
.byte 0
.byte ITEM_ACTION_TYPE_ORBS
.byte 0

.4byte ItemNameAllMachOrb
.4byte 300
.4byte 150
.byte CATEGORY_ORBS
.byte 15
.2byte 0
.4byte ItemDescriptionAllMachOrb
.byte 0, 0, 0
.byte 0
.2byte MOVE_SPEED_BOOST
.byte 203
.byte 0, 0
.byte 0
.byte ITEM_ACTION_TYPE_ORBS
.byte 0

.4byte ItemNameFoeFearOrb
.4byte 300
.4byte 150
.byte CATEGORY_ORBS
.byte 15
.2byte 0
.4byte ItemDescriptionFoeFearOrb
.byte 0, 0, 0
.byte 0
.2byte MOVE_STAY_AWAY
.byte 220
.byte 0, 0
.byte 0
.byte ITEM_ACTION_TYPE_ORBS
.byte 0

.4byte ItemNameAllHitOrb
.4byte 300
.4byte 150
.byte CATEGORY_ORBS
.byte 15
.2byte 0
.4byte ItemDescriptionAllHitOrb
.byte 0, 0, 0
.byte 0
.2byte MOVE_ONE_SHOT
.byte 198
.byte 0, 0
.byte 0
.byte ITEM_ACTION_TYPE_ORBS
.byte 0

.4byte ItemNameFoeSealOrb
.4byte 300
.4byte 150
.byte CATEGORY_ORBS
.byte 15
.2byte 0
.4byte ItemDescriptionFoeSealOrb
.byte 0, 0, 0
.byte 0
.2byte MOVE_PETRIFY
.byte 199
.byte 0, 0
.byte 0
.byte ITEM_ACTION_TYPE_ORBS
.byte 0

/* Explorers of Sky's treasure boxes: Xatu appraises them (src/sky_appraisal.c) */

.4byte ItemNameGorgeousBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionGorgeousBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 6
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameHeavyBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionHeavyBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 0
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameShinyBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionShinyBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 3
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameNiftyBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionNiftyBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 4
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameDaintyBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionDaintyBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 9
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameGlitteryBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionGlitteryBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 10
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNamePrettyBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionPrettyBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 11
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameDeluxeBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionDeluxeBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 5
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameLightBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionLightBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 1
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameCuteBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionCuteBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 7
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameHardBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionHardBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 2
.byte ITEM_ACTION_TYPE_MISC
.byte 0

.4byte ItemNameSinisterBox
.4byte 8000
.4byte 200
.byte CATEGORY_OTHER
.byte 10
.2byte 0
.4byte ItemDescriptionSinisterBox
.byte 0, 0, 0
.byte 0
.2byte 0
.byte 236
.byte 0, 0
.byte 8
.byte ITEM_ACTION_TYPE_MISC
.byte 0
