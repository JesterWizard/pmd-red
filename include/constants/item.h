#ifndef GUARD_CONSTANTS_ITEM_H
#define GUARD_CONSTANTS_ITEM_H

// Cannot include enums in this file since it's used by the data_item and data_monster assemblers

#define MAX_KECLEON_ITEM_SHOP_ITEMS 8
#define MAX_KECLEON_WARE_SHOP_ITEMS 4

#define MAX_TEAM_MONEY 99999
#define MAX_TEAM_SAVINGS 9999999

#define CATEGORY_THROWN_LINE 0
#define CATEGORY_THROWN_ARC 1
#define CATEGORY_BERRIES_SEEDS_VITAMINS 2
#define CATEGORY_FOOD_GUMMIES 3
#define CATEGORY_HELD_ITEMS 4
#define CATEGORY_TMS_HMS 5
#define CATEGORY_POKE 6
#define CATEGORY_7 7
#define CATEGORY_OTHER 8
#define CATEGORY_ORBS 9
#define CATEGORY_LINK_BOX 10
#define CATEGORY_USED_TM 11
#define NUM_ITEM_CATEGORIES 12

#define ITEM_ACTION_TYPE_NOTHING 0
#define ITEM_ACTION_TYPE_THROWABLE 1
#define ITEM_ACTION_TYPE_ROCKS 2
#define ITEM_ACTION_TYPE_RIBBONS 3
#define ITEM_ACTION_TYPE_FOOD 4
#define ITEM_ACTION_TYPE_HEALING 5
#define ITEM_ACTION_TYPE_CHESTNUT 6
#define ITEM_ACTION_TYPE_MONEY_WISH_STONE 7
#define ITEM_ACTION_TYPE_MISC 8
#define ITEM_ACTION_TYPE_TM 9
#define ITEM_ACTION_TYPE_LINK_BOX 10
#define ITEM_ACTION_TYPE_SPECS 11
#define ITEM_ACTION_TYPE_SCARFS 12
#define ITEM_ACTION_TYPE_ORBS 13

// see https://bulbapedia.bulbagarden.net/wiki/List_of_items_by_index_number_(Rescue_Team)
#define ITEM_NOTHING 0
#define ITEM_STICK 1
#define ITEM_IRON_THORN 2
#define ITEM_SILVER_SPIKE 3
#define ITEM_GOLD_FANG 4
#define ITEM_CACNEA_SPIKE 5
#define ITEM_CORSOLA_TWIG 6
#define ITEM_GRAVELEROCK 7
#define ITEM_GEO_PEBBLE 8
#define ITEM_MOBILE_SCARF 9
#define ITEM_HEAL_RIBBON 10
#define ITEM_TWIST_BAND 11
#define ITEM_SCOPE_LENS 12
#define ITEM_PATSY_BAND 13
#define ITEM_NOSTICK_CAP 14
#define ITEM_PIERCE_BAND 15
#define ITEM_JOY_RIBBON 16
#define ITEM_X_RAY_SPECS 17
#define ITEM_PERSIM_BAND 18
#define ITEM_POWER_BAND 19
#define ITEM_PECHA_SCARF 20
#define ITEM_INSOMNISCOPE 21
#define ITEM_WARP_SCARF 22
#define ITEM_TIGHT_BELT 23
#define ITEM_SNEAK_SCARF 24
#define ITEM_GOLD_RIBBON 25
#define ITEM_GOGGLE_SPECS 26
#define ITEM_DIET_RIBBON 27
#define ITEM_TRAP_SCARF 28
#define ITEM_RACKET_BAND 29
#define ITEM_DEF_SCARF 30
#define ITEM_STAMINA_BAND 31
#define ITEM_PLAIN_RIBBON 32
#define ITEM_SPECIAL_BAND 33
#define ITEM_ZINC_BAND 34
#define ITEM_DETECT_BAND 35
#define ITEM_ALERT_SPECS 36
#define ITEM_DODGE_SCARF 37
#define ITEM_BOUNCE_BAND 38
#define ITEM_CURVE_BAND 39
#define ITEM_WHIFF_SPECS 40
#define ITEM_NO_AIM_SCOPE 41
#define ITEM_LOCKON_SPECS 42
#define ITEM_MUNCH_BELT 43
#define ITEM_PASS_SCARF 44
#define ITEM_WEATHER_BAND 45
#define ITEM_FRIEND_BOW 46
#define ITEM_BEAUTY_SCARF 47
#define ITEM_SUN_RIBBON 48
#define ITEM_LUNAR_RIBBON 49
#define ITEM_RING_D 50
#define ITEM_RING_E 51
#define ITEM_RING_F 52
#define ITEM_HEAL_SEED 53
#define ITEM_WISH_STONE 54
#define ITEM_ORAN_BERRY 55
#define ITEM_SITRUS_BERRY 56
#define ITEM_EYEDROP_SEED 57
#define ITEM_REVIVER_SEED 58
#define ITEM_BLINKER_SEED 59
#define ITEM_DOOM_SEED 60
#define ITEM_ALLURE_SEED 61
#define ITEM_LIFE_SEED 62
#define ITEM_RAWST_BERRY 63
#define ITEM_HUNGER_SEED 64
#define ITEM_QUICK_SEED 65
#define ITEM_PECHA_BERRY 66
#define ITEM_CHERI_BERRY 67
#define ITEM_TOTTER_SEED 68
#define ITEM_SLEEP_SEED 69
#define ITEM_PLAIN_SEED 70
#define ITEM_WARP_SEED 71
#define ITEM_BLAST_SEED 72
#define ITEM_GINSENG 73
#define ITEM_JOY_SEED 74
#define ITEM_CHESTO_BERRY 75
#define ITEM_STUN_SEED 76
#define ITEM_MAX_ELIXIR 77
#define ITEM_PROTEIN 78
#define ITEM_CALCIUM 79
#define ITEM_IRON 80
#define ITEM_ZINC 81
#define ITEM_APPLE 82
#define ITEM_BIG_APPLE 83
#define ITEM_GRIMY_FOOD 84
#define ITEM_HUGE_APPLE 85
#define ITEM_WHITE_GUMMI 86
#define ITEM_RED_GUMMI 87
#define ITEM_BLUE_GUMMI 88
#define ITEM_GRASS_GUMMI 89
#define ITEM_YELLOW_GUMMI 90
#define ITEM_CLEAR_GUMMI 91
#define ITEM_ORANGE_GUMMI 92
#define ITEM_PINK_GUMMI 93
#define ITEM_BROWN_GUMMI 94
#define ITEM_SKY_GUMMI 95
#define ITEM_GOLD_GUMMI 96
#define ITEM_GREEN_GUMMI 97
#define ITEM_GRAY_GUMMI 98
#define ITEM_PURPLE_GUMMI 99
#define ITEM_ROYAL_GUMMI 100
#define ITEM_BLACK_GUMMI 101
#define ITEM_SILVER_GUMMI 102
#define ITEM_BANANA 103
#define ITEM_CHESTNUT 104
#define ITEM_POKE 105
#define ITEM_UPGRADE 106
#define ITEM_KINGS_ROCK 107
#define ITEM_THUNDERSTONE 108
#define ITEM_DEEPSEASCALE 109
#define ITEM_DEEPSEATOOTH 110
#define ITEM_SUN_STONE 111
#define ITEM_MOON_STONE 112
#define ITEM_FIRE_STONE 113
#define ITEM_WATER_STONE 114
#define ITEM_METAL_COAT 115
#define ITEM_LEAF_STONE 116
#define ITEM_DRAGON_SCALE 117
#define ITEM_LINK_CABLE 118
#define ITEM_ICE_PART 119
#define ITEM_STEEL_PART 120
#define ITEM_ROCK_PART 121
#define ITEM_MUSIC_BOX 122
#define ITEM_KEY 123
#define ITEM_TM_USED_TM 124
#define ITEM_TM_FOCUS_PUNCH 125
#define ITEM_TM_DRAGON_CLAW 126
#define ITEM_TM_WATER_PULSE 127
#define ITEM_TM_CALM_MIND 128
#define ITEM_TM_ROAR 129
#define ITEM_TM_TOXIC 130
#define ITEM_HAIL_ORB 131
#define ITEM_TM_BULK_UP 132
#define ITEM_TM_BULLET_SEED 133
#define ITEM_TM_HIDDEN_POWER 134
#define ITEM_SUNNY_ORB 135
#define ITEM_TM_TAUNT 136
#define ITEM_TM_ICE_BEAM 137
#define ITEM_TM_BLIZZARD 138
#define ITEM_TM_HYPER_BEAM 139
#define ITEM_TM_LIGHT_SCREEN 140
#define ITEM_TM_PROTECT 141
#define ITEM_RAINY_ORB 142
#define ITEM_TM_GIGA_DRAIN 143
#define ITEM_TM_SAFEGUARD 144
#define ITEM_TM_FRUSTRATION 145
#define ITEM_TM_SOLARBEAM 146
#define ITEM_TM_IRON_TAIL 147
#define ITEM_TM_THUNDERBOLT 148
#define ITEM_TM_THUNDER 149
#define ITEM_TM_EARTHQUAKE 150
#define ITEM_TM_RETURN 151
#define ITEM_TM_DIG 152
#define ITEM_TM_PSYCHIC 153
#define ITEM_TM_SHADOW_BALL 154
#define ITEM_TM_BRICK_BREAK 155
#define ITEM_EVASION_ORB 156
#define ITEM_TM_REFLECT 157
#define ITEM_TM_SHOCK_WAVE 158
#define ITEM_TM_FLAMETHROWER 159
#define ITEM_TM_SLUDGE_BOMB 160
#define ITEM_SANDY_ORB 161
#define ITEM_TM_FIRE_BLAST 162
#define ITEM_ROCKY_ORB 163
#define ITEM_TM_AERIAL_ACE 164
#define ITEM_TM_TORMENT 165
#define ITEM_TM_FACADE 166
#define ITEM_TM_SECRET_POWER 167
#define ITEM_TM_REST 168
#define ITEM_TM_ATTRACT 169
#define ITEM_TM_THIEF 170
#define ITEM_TM_STEEL_WING 171
#define ITEM_TM_SKILL_SWAP 172
#define ITEM_SNATCH_ORB 173
#define ITEM_TM_OVERHEAT 174
#define ITEM_TM_WIDE_SLASH 175
#define ITEM_TM_EXCAVATE 176
#define ITEM_TM_SPIN_SLASH 177
#define ITEM_SEE_TRAP_ORB 178
#define ITEM_MUG_ORB 179
#define ITEM_REBOUND_ORB 180
#define ITEM_LOB_ORB 181
#define ITEM_SWITCHER_ORB 182
#define ITEM_BLOWBACK_ORB 183
#define ITEM_WARP_ORB 184
#define ITEM_TRANSFER_ORB 185
#define ITEM_SLOW_ORB 186
#define ITEM_QUICK_ORB 187
#define ITEM_LUMINOUS_ORB 188
#define ITEM_PETRIFY_ORB 189
#define ITEM_STAYAWAY_ORB 190
#define ITEM_POUNCE_ORB 191
#define ITEM_TRAWL_ORB 192
#define ITEM_CLEANSE_ORB 193
#define ITEM_OBSERVER_ORB 194
#define ITEM_DECOY_ORB 195
#define ITEM_SLUMBER_ORB 196
#define ITEM_TOTTER_ORB 197
#define ITEM_TWO_EDGE_ORB 198
#define ITEM_SILENCE_ORB 199
#define ITEM_ESCAPE_ORB 200
#define ITEM_SCANNER_ORB 201
#define ITEM_RADAR_ORB 202
#define ITEM_DROUGHT_ORB 203
#define ITEM_TRAPBUST_ORB 204
#define ITEM_ROLLCALL_ORB 205
#define ITEM_INVISIFY_ORB 206
#define ITEM_ONE_SHOT_ORB 207
#define ITEM_IDENTIFY_ORB 208
#define ITEM_TM_VACUUM_CUT 209
#define ITEM_REVIVER_ORB 210
#define ITEM_SHOCKER_ORB 211
#define ITEM_SIZEBUST_ORB 212
#define ITEM_ONE_ROOM_ORB 213
#define ITEM_FILL_IN_ORB 214
#define ITEM_TRAPPER_ORB 215
#define ITEM_POSSESS_ORB 216
#define ITEM_ITEMIZER_ORB 217
#define ITEM_HURL_ORB 218
#define ITEM_MOBILE_ORB 219
#define ITEM_TOSS_ORB 220
#define ITEM_STAIRS_ORB 221
#define ITEM_LONGTOSS_ORB 222
#define ITEM_PIERCE_ORB 223
#define ITEM_HM_CUT 224
#define ITEM_HM_FLY 225
#define ITEM_HM_SURF 226
#define ITEM_HM_STRENGTH 227
#define ITEM_HM_FLASH 228
#define ITEM_HM_ROCK_SMASH 229
#define ITEM_HM_WATERFALL 230
#define ITEM_HM_DIVE 231
#define ITEM_LINK_BOX 232
#define ITEM_SWITCH_BOX 233
#define ITEM_WEAVILE_FIG 234
#define ITEM_MIME_JR_FIG 235
#define ITEM_BEATUP_ORB 236
#define ITEM_G_MACHINE_6 237
#define ITEM_G_MACHINE_7 238
#define ITEM_G_MACHINE_8 239
/* Spinda's Café Recycle Shop (not in vanilla Red). */
#define ITEM_PRIZE_TICKET 240
#define ITEM_SILVER_TICKET 241
#define ITEM_GOLD_TICKET 242
#define ITEM_PRISM_TICKET 243
#define ITEM_WONDER_GUMMI 244
/* Explorers of Sky's items Red lacks (documentation/Features/EosItems.md).
 * Sky build only (STORY=sky). Ids past 255 are 16-bit in memory (ItemId); in saves an id keeps its 8 bits and its
 * bit 8 rides in a spare bit (ITEM_FLAG_ID_HIGH, src/items.c). */
#define ITEM_X_EYE_SEED 245
#define ITEM_PURE_SEED 246
#define ITEM_VIOLENT_SEED 247
#define ITEM_DROPEYE_SEED 248
#define ITEM_REVISER_SEED 249
#define ITEM_SLIP_SEED 250
#define ITEM_VIA_SEED 251
#define ITEM_DOUGH_SEED 252
#define ITEM_MIX_ELIXIR 253
#define ITEM_OREN_BERRY 254
#define ITEM_SPURN_ORB 255
#define ITEM_ALL_MACH_ORB 256
#define ITEM_FOE_FEAR_ORB 257
#define ITEM_ALL_HIT_ORB 258
#define ITEM_FOE_SEAL_ORB 259
#define ITEM_FIRST_EOS ITEM_X_EYE_SEED
/* Explorers of Sky's treasure boxes (one per EoS kind; Xatu appraises them, src/sky_appraisal.c). */
#define ITEM_GORGEOUS_BOX 260
#define ITEM_HEAVY_BOX 261
#define ITEM_SHINY_BOX 262
#define ITEM_NIFTY_BOX 263
#define ITEM_DAINTY_BOX 264
#define ITEM_GLITTERY_BOX 265
#define ITEM_PRETTY_BOX 266
#define ITEM_DELUXE_BOX 267
#define ITEM_LIGHT_BOX 268
#define ITEM_CUTE_BOX 269
#define ITEM_HARD_BOX 270
#define ITEM_SINISTER_BOX 271
#define ITEM_FIRST_BOX ITEM_GORGEOUS_BOX
#define ITEM_LAST_BOX ITEM_SINISTER_BOX
#define NUM_SKY_BOXES (ITEM_LAST_BOX - ITEM_FIRST_BOX + 1)

#ifdef SKY_STORY
#include "constants/sky_exclusive_items.h"
/* EoS's lookalike items and the Sky Gift, after the Exclusive Items (ids saves
 * hold do not move; floors spawn them past NUMBER_OF_SPAWN_ITEM_IDS through
 * the EoS floor lists, src/sky_story.c). */
#define ITEM_VILE_SEED 497
#define ITEM_GRAVELYROCK 498
#define ITEM_NOSLIP_CAP 499
#define ITEM_GONE_PEBBLE 500
#define ITEM_WANDER_GUMMI 501
#define ITEM_GAGGLE_SPECS 502
#define ITEM_YRAY_SPECS 503
#define ITEM_SKY_GIFT 504
#define ITEM_FIRST_LOOKALIKE ITEM_VILE_SEED
#define ITEM_LAST_LOOKALIKE ITEM_SKY_GIFT
/* The rest of EoS's items (TMs, stones, bows, treasures: ids 505 on, past the
 * 9 bits the lookalikes fit; tools/make_sky_more_items.py). */
#include "constants/sky_more_items.h"
#define NUMBER_OF_ITEM_IDS (ITEM_MORE_LAST + 1)
#else
#define NUMBER_OF_ITEM_IDS (ITEM_WONDER_GUMMI + 1)
#endif
/* The ids floors, shops and item sets can spawn: the Exclusive Items never do,
 * and the dungeon's per-id tables live on the (nearly full) heap. */
#ifdef SKY_STORY
#define NUMBER_OF_SPAWN_ITEM_IDS ITEM_EXCL_FIRST
#else
#define NUMBER_OF_SPAWN_ITEM_IDS NUMBER_OF_ITEM_IDS
#endif
/* First id added by this hack; vanilla data (job items, spawn LUTs) stops before it. */
#define ITEM_FIRST_CUSTOM ITEM_PRIZE_TICKET

#define NUMBER_OF_GUMMIS 18
#define INVENTORY_SIZE_VANILLA 20
#define INVENTORY_SIZE 48 /* physical array / save max */
#define INVENTORY_SIZE_RANK_BAG_MAX 48
#define BAG_ITEMS_PER_PAGE_VANILLA 10
#define BAG_ITEMS_PER_PAGE_RANK 8
#define BAG_PAGES_MIN 2
#define BAG_PAGES_MAX 6

/* Kangaskhan storage: u8 count per item id. Sized for future catalog growth
 * (up to 480 ids; Item.id is u16, saves carry 10 bits: ids up to 1023);
 * NUMBER_OF_ITEM_IDS remains the live catalog size. */
#define STORAGE_BASE_SIZE 480 /* 8-bit counts in the save */
#ifdef SKY_STORY
/* The ids past 480 (Exclusive Items) are saved after the chunk's money, in
 * the bytes it has spare, as 4-bit counts: the save layout does not move. */
#define STORAGE_CHUNK_SIZE 498 /* the ids the team inventory chunk holds */
#define STORAGE_SIZE 633       /* and the lookalikes and the rest, in their own chunk */
/* magic byte, a count per lookalike id (to 504), then 4-bit counts from 505 */
#define SKY_STORAGE_LOOKALIKE_END 505
#define SKY_STORAGE_SAVE_SIZE (1 + SKY_STORAGE_LOOKALIKE_END - STORAGE_CHUNK_SIZE \
                               + (STORAGE_SIZE - SKY_STORAGE_LOOKALIKE_END + 1) / 2)
#define STORAGE_EXTRA_BITS 4
#define STORAGE_EXTRA_MAX 15
#else
#define STORAGE_SIZE STORAGE_BASE_SIZE
#endif
#define TEAM_INVENTORY_SAVE_SIZE 0x290 /* was 0x230; fits STORAGE_SIZE * 8-bit counts */

/* Kangaskhan storage per-id caps (counts are u8; see GetMaxStorageQuantity) */
#define MAX_STORAGE_QUANTITY_COMPACT 99
#define MAX_STORAGE_QUANTITY_U8 255
#define STORAGE_QUANTITY_BITS 8 /* was 10 with vanilla u16/999 */

/* Rank-based total storage capacity (sum of all quantities); PMD2-style */
#define STORAGE_CAPACITY_NORMAL 64
#define STORAGE_CAPACITY_BRONZE 96
#define STORAGE_CAPACITY_SILVER 200
#define STORAGE_CAPACITY_GOLD 320
#define STORAGE_CAPACITY_PLATINUM 480
#define STORAGE_CAPACITY_UNLIMITED 0x7FFFFFFF

#define MIN_SPAWN_AMOUNT 0
#define MAX_SPAWN_AMOUNT 1

#endif // GUARD_CONSTANTS_ITEM_H
