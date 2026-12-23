#include "global.h"
// #include "globaldata.h" TODO: once gDungeons is moved to C
#include "dungeon_data.h"
#include "dungeon_map_access.h"
#include "constants/walkable_tile.h"

bool8 IsWaterDungeon(u32 r0)
{
    return gDungeonWaterType[r0] == DUNGEON_WATER_TYPE_WATER;
}

// TODO: gDungeons from `dungeon/dungeon_data.inc`

const u8 gInvalidDungeonIDs[11] =
{
    DUNGEON_BOSS_3,
    DUNGEON_BOSS_4,
    DUNGEON_BOSS_9,
    DUNGEON_WONDROUS_SEA,
    DUNGEON_AUTOPILOT,
    DUNGEON_D50,
    DUNGEON_D51,
    DUNGEON_D54,
    DUNGEON_POISON_MAZE,
    DUNGEON_D61,
    DUNGEON_OUT_ON_RESCUE
};

// NDS=020C3448
const ItemId gInvalidItemIDs[INVALID_ITEM_IDS_COUNT] =
{
    ITEM_G_MACHINE_6,
    ITEM_G_MACHINE_7,
    ITEM_G_MACHINE_8,
    ITEM_TM_SPIN_SLASH,
    ITEM_SWITCH_BOX,
    ITEM_ALERT_SPECS,
    ITEM_POSSESS_ORB,
    ITEM_REVIVER_ORB,
    ITEM_TM_EXCAVATE,
    ITEM_TOSS_ORB,
    ITEM_RING_D,
    ITEM_RING_E,
    ITEM_RING_F,
    ITEM_OBSERVER_ORB,
    ITEM_BEATUP_ORB,
    /* Recycle Shop exclusives: never job targets / rewards / password items. */
    ITEM_PRIZE_TICKET,
    ITEM_SILVER_TICKET,
    ITEM_GOLD_TICKET,
    ITEM_PRISM_TICKET,
    ITEM_WONDER_GUMMI,
    NUMBER_OF_ITEM_IDS
};

const bool8 gTacticsTargetLeader[NUM_TACTICS] =
{
    [TACTIC_LETS_GO_TOGETHER] = TRUE,
    [TACTIC_GO_THE_OTHER_WAY] = FALSE,
    [TACTIC_GO_AFTER_FOES] = FALSE,
    [TACTIC_AVOID_THE_FIRST_HIT] = FALSE,
    [TACTIC_ALL_FOR_ONE] = TRUE,
    [TACTIC_GROUP_SAFETY] = TRUE,
    [TACTIC_AVOID_TROUBLE] = TRUE,
    [TACTIC_BE_PATIENT] = TRUE,
    [TACTIC_KEEP_YOUR_DISTANCE] = TRUE,
    [TACTIC_WAIT_THERE] = FALSE,
    [TACTIC_GET_AWAY] = TRUE,
    [TACTIC_UNUSED] = FALSE
};

const s16 gReqTacticLvls[NUM_TACTICS] =
{
    [TACTIC_LETS_GO_TOGETHER] = 1,
    [TACTIC_GO_THE_OTHER_WAY] = 25,
    [TACTIC_GO_AFTER_FOES] = 1,
    [TACTIC_AVOID_THE_FIRST_HIT] = 1,
    [TACTIC_ALL_FOR_ONE] = 999,
    [TACTIC_GROUP_SAFETY] = 999,
    [TACTIC_AVOID_TROUBLE] = 35,
    [TACTIC_BE_PATIENT] = 40,
    [TACTIC_KEEP_YOUR_DISTANCE] = 20,
    [TACTIC_WAIT_THERE] = 15,
    [TACTIC_GET_AWAY] = 10,
    [TACTIC_UNUSED] = 999,
};

const s32 gReqIQSkillPts[NUM_IQ_SKILLS] =
{
    [IQ_NONE] = 9999,
    [IQ_TYPE_ADVANTAGE_MASTER] = 105,
    [IQ_ITEM_CATCHER] = 1,
    [IQ_COURSE_CHECKER] = 1,
    [IQ_SURE_HIT_ATTACKER] = 500,
    [IQ_QUICK_DODGER] = 100,
    [IQ_PP_CHECKER] = 2,
    [IQ_NONTRAITOR] = 40,
    [IQ_STATUS_CHECKER] = 25,
    [IQ_EXP_GO_GETTER] = 200,
    [IQ_EFFICIENCY_EXPERT] = 10,
    [IQ_WEAK_TYPE_PICKER] = 125,
    [IQ_ALL_TERRAIN_HIKER] = 400,
    [IQ_SUPER_MOBILE] = 990,
    [IQ_TRAP_AVOIDER] = 140,
    [IQ_HOUSE_AVOIDER] = 800,
    [IQ_ENERGY_SAVER] = 250,
    [IQ_NONSLEEPER] = 160,
    [IQ_SELF_CURER] = 70,
    [IQ_TRAP_SEER] = 600,
    [IQ_LAVA_EVADER] = 300,
    [IQ_DEDICATED_TRAVELER] = 1,
    [IQ_ITEM_MASTER] = 1,
    [IQ_EXCLUSIVE_MOVE_USER] = 1,
    [IQ_CONSERVER] = 100,
    [IQ_PP_SAVER] = 150,
    [IQ_TYPE_EXPERT] = 175,
    [IQ_TYPE_GUARD] = 175,
    [IQ_STATUS_EXPERT] = 130,
    [IQ_EFFICIENT_EATER] = 80,
    [IQ_TREASURE_SENSE] = 220,
    [IQ_DEEP_BREATHER] = 190,
    [IQ_COIN_WATCHER] = 90,
    [IQ_HIT_AND_RUNNER] = 165,
    [IQ_CONCENTRATOR] = 145,
    [IQ_SHARP_SHOOTER] = 185,
    [IQ_QUICK_HEALER] = 120,
    [IQ_STAIR_SENSOR] = 210,
    [IQ_POWER_PITCHER] = 135,
    [IQ_MULTITALENT] = 155,
    [IQ_EXP_ELITE] = 230,
    [IQ_TIME_TRIPPER] = 350,
    [IQ_NATURAL_GIFTER] = 500,
    [IQ_QUICK_STRIKER] = 550,
    [IQ_PIERCE_HURLER] = 600,
    [IQ_MAP_SURVEYOR] = 580,
    [IQ_INTIMIDATOR] = 560,
    [IQ_FAST_FRIEND] = 550,
    [IQ_EXTRA_STRIKER] = 520,
    [IQ_AGGRESSOR] = 220,
    [IQ_DEFENDER] = 230,
    [IQ_GAP_PROBER] = 170,
    [IQ_PRACTICE_SWINGER] = 195,
    [IQ_WISE_HEALER] = 175,
    [IQ_BRICK_TOUGH] = 100,
    [IQ_ACUTE_SNIFFER] = 50,
    [IQ_CHEERLEADER] = 30,
    [IQ_BODYGUARD] = 65,
};

/* Skills in the same group are mutually exclusive when enabled. */
const s32 gIQSkillGroups[NUM_IQ_SKILLS] = {
    [IQ_NONE] = 9999,
    [IQ_TYPE_ADVANTAGE_MASTER] = 4,
    [IQ_ITEM_CATCHER] = 1,
    [IQ_COURSE_CHECKER] = 2,
    [IQ_SURE_HIT_ATTACKER] = 4,
    [IQ_QUICK_DODGER] = 4,
    [IQ_PP_CHECKER] = 6,
    [IQ_NONTRAITOR] = 7,
    [IQ_STATUS_CHECKER] = 8,
    [IQ_EXP_GO_GETTER] = 9,
    [IQ_EFFICIENCY_EXPERT] = 9,
    [IQ_WEAK_TYPE_PICKER] = 9,
    [IQ_ALL_TERRAIN_HIKER] = 10,
    [IQ_SUPER_MOBILE] = 10,
    [IQ_TRAP_AVOIDER] = 11,
    [IQ_HOUSE_AVOIDER] = 11,
    [IQ_ENERGY_SAVER] = 14,
    [IQ_NONSLEEPER] = 14,
    [IQ_SELF_CURER] = 14,
    [IQ_TRAP_SEER] = 16,
    [IQ_LAVA_EVADER] = 16,
    [IQ_DEDICATED_TRAVELER] = 9,
    [IQ_ITEM_MASTER] = 17,
    [IQ_EXCLUSIVE_MOVE_USER] = 6,
    [IQ_CONSERVER] = 6,
    [IQ_PP_SAVER] = 6,
    [IQ_TYPE_EXPERT] = 4,
    [IQ_TYPE_GUARD] = 4,
    [IQ_STATUS_EXPERT] = 8,
    [IQ_EFFICIENT_EATER] = 14,
    [IQ_TREASURE_SENSE] = 16,
    [IQ_DEEP_BREATHER] = 6,
    [IQ_COIN_WATCHER] = 17,
    [IQ_HIT_AND_RUNNER] = 7,
    [IQ_CONCENTRATOR] = 4,
    [IQ_SHARP_SHOOTER] = 4,
    [IQ_QUICK_HEALER] = 14,
    [IQ_STAIR_SENSOR] = 16,
    [IQ_POWER_PITCHER] = 17,
    [IQ_MULTITALENT] = 6,
    [IQ_EXP_ELITE] = 9,
    [IQ_TIME_TRIPPER] = 10,
    [IQ_NATURAL_GIFTER] = 17,
    [IQ_QUICK_STRIKER] = 4,
    [IQ_PIERCE_HURLER] = 17,
    [IQ_MAP_SURVEYOR] = 16,
    [IQ_INTIMIDATOR] = 7,
    [IQ_FAST_FRIEND] = 9,
    [IQ_EXTRA_STRIKER] = 4,
    [IQ_AGGRESSOR] = 2,
    [IQ_DEFENDER] = 2,
    [IQ_GAP_PROBER] = 2,
    [IQ_PRACTICE_SWINGER] = 1,
    [IQ_WISE_HEALER] = 14,
    [IQ_BRICK_TOUGH] = 1,
    [IQ_ACUTE_SNIFFER] = 16,
    [IQ_CHEERLEADER] = 7,
    [IQ_BODYGUARD] = 7,
};

// LUT for money item stack size -> money amount
// NDS=020C359C
const s32 gUnknown_810A3F0[100] = {
    4,     6,    10,    14,    22,    26,    34,    38,    46,    58,
    62,    74,    82,    86,    94,   106,   118,   122,   134,   142,
    146,   158,   166,   178,   194,   202,   206,   214,   218,   226,
    254,   262,   274,   278,   298,   302,   314,   326,   334,   346,
    358,   362,   382,   386,   394,   398,   422,   446,   454,   458,
    466,   478,   482,   502,   514,   526,   538,   542,   554,   562,
    566,   586,   614,   622,   626,   634,   662,   674,   694,   698,
    706,   718,   734,   746,   758,   768,   778,   794,   802,   818,
    838,   842,   862,   866,   878,   886,   898,   914,   922,   926,
    934,   958,   974,   982,   998,  1000,  1100,  1300,  1500, 20000
};

const s16 gTypeGummiIQBoost[NUM_TYPES][NUMBER_OF_GUMMIS] =
{
    [TYPE_NONE] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    [TYPE_NORMAL] = {0x00, 0x07,  0x03,  0x03,  0x03,  0x03,  0x03,  0x04,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x01,  0x03,  0x03,  0x03},
    [TYPE_FIRE] = {0x00, 0x03,  0x07,  0x04,  0x02,  0x03,  0x02,  0x03,  0x03,  0x04,  0x03,  0x03,  0x02,  0x04,  0x03,  0x03,  0x03,  0x02},
    [TYPE_WATER] = {0x00, 0x03,  0x02,  0x07,  0x04,  0x04,  0x02,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x02},
    [TYPE_GRASS] = {0x00, 0x03,  0x04,  0x02,  0x07,  0x02,  0x04,  0x03,  0x04,  0x02,  0x04,  0x03,  0x04,  0x03,  0x03,  0x03,  0x03,  0x03},
    [TYPE_ELECTRIC] = {0x00, 0x03,  0x03,  0x03,  0x03,  0x07,  0x03,  0x03,  0x03,  0x04,  0x02,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x02},
    [TYPE_ICE] = {0x00, 0x03,  0x04,  0x03,  0x03,  0x03,  0x07,  0x04,  0x03,  0x03,  0x03,  0x03,  0x03,  0x04,  0x03,  0x03,  0x03,  0x04},
    [TYPE_FIGHTING] = {0x00, 0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x07,  0x03,  0x03,  0x04,  0x04,  0x02,  0x02,  0x03,  0x03,  0x02,  0x03},
    [TYPE_POISON] = {0x00, 0x03,  0x03,  0x03,  0x02,  0x03,  0x03,  0x02,  0x07,  0x04,  0x03,  0x04,  0x02,  0x03,  0x03,  0x03,  0x03,  0x03},
    [TYPE_GROUND] = {0x00, 0x03,  0x03,  0x04,  0x04,  0x01,  0x04,  0x03,  0x02,  0x07,  0x03,  0x03,  0x03,  0x02,  0x03,  0x03,  0x03,  0x03},
    [TYPE_FLYING] = {0x00, 0x03,  0x03,  0x03,  0x02,  0x04,  0x04,  0x02,  0x03,  0x01,  0x07,  0x03,  0x02,  0x04,  0x03,  0x03,  0x03,  0x03},
    [TYPE_PSYCHIC] = {0x00, 0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x02,  0x03,  0x03,  0x03,  0x07,  0x04,  0x03,  0x04,  0x03,  0x04,  0x03},
    [TYPE_BUG] = {0x00, 0x03,  0x04,  0x03,  0x02,  0x03,  0x03,  0x02,  0x03,  0x02,  0x04,  0x03,  0x07,  0x04,  0x03,  0x03,  0x03,  0x03},
    [TYPE_ROCK] = {0x00, 0x02,  0x02,  0x04,  0x04,  0x03,  0x03,  0x04,  0x02,  0x04,  0x02,  0x03,  0x03,  0x07,  0x03,  0x03,  0x03,  0x04},
    [TYPE_GHOST] = {0x00, 0x01,  0x03,  0x03,  0x03,  0x03,  0x03,  0x01,  0x02,  0x03,  0x03,  0x04,  0x02,  0x03,  0x07,  0x03,  0x04,  0x03},
    [TYPE_DRAGON] = {0x00, 0x03,  0x02,  0x02,  0x02,  0x02,  0x04,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x07,  0x03,  0x03},
    [TYPE_DARK] = {0x00, 0x03,  0x03,  0x03,  0x03,  0x03,  0x03,  0x04,  0x03,  0x03,  0x03,  0x01,  0x04,  0x03,  0x02,  0x03,  0x07,  0x03},
    [TYPE_STEEL] = {0x00, 0x02,  0x04,  0x03,  0x02,  0x03,  0x02,  0x04,  0x01,  0x04,  0x02,  0x02,  0x02,  0x02,  0x02,  0x02,  0x02,  0x07},
};

const s16 gUnknown_810A808[NUM_TYPES][NUMBER_OF_GUMMIS] =
{
    [TYPE_NONE] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    [TYPE_NORMAL] = {0x00, 0x3c, 0x19, 0x19, 0x19, 0x19, 0x19, 0x1e, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x05, 0x19, 0x19, 0x19},
    [TYPE_FIRE] = {0x00, 0x19, 0x3c, 0x1e, 0x14, 0x19, 0x14, 0x19, 0x19, 0x1e, 0x19, 0x19, 0x14, 0x1e, 0x19, 0x19, 0x19, 0x14},
    [TYPE_WATER] = {0x00, 0x19, 0x14, 0x3c, 0x1e, 0x1e, 0x14, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x14},
    [TYPE_GRASS] = {0x00, 0x19, 0x1e, 0x14, 0x3c, 0x14, 0x1e, 0x19, 0x1e, 0x14, 0x1e, 0x19, 0x1e, 0x19, 0x19, 0x19, 0x19, 0x19},
    [TYPE_ELECTRIC] = {0x00, 0x19, 0x19, 0x19, 0x19, 0x3c, 0x19, 0x19, 0x19, 0x1e, 0x14, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x14},
    [TYPE_ICE] = {0x00, 0x19, 0x1e, 0x19, 0x19, 0x19, 0x3c, 0x1e, 0x19, 0x19, 0x19, 0x19, 0x19, 0x1e, 0x19, 0x19, 0x19, 0x1e},
    [TYPE_FIGHTING] = {0x00, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x3c, 0x19, 0x19, 0x1e, 0x1e, 0x14, 0x14, 0x19, 0x19, 0x14, 0x19},
    [TYPE_POISON] = {0x00, 0x19, 0x19, 0x19, 0x14, 0x19, 0x19, 0x14, 0x3c, 0x1e, 0x19, 0x1e, 0x14, 0x19, 0x19, 0x19, 0x19, 0x19},
    [TYPE_GROUND] = {0x00, 0x19, 0x19, 0x1e, 0x1e, 0x05, 0x1e, 0x19, 0x14, 0x3c, 0x19, 0x19, 0x19, 0x14, 0x19, 0x19, 0x19, 0x19},
    [TYPE_FLYING] = {0x00, 0x19, 0x19, 0x19, 0x14, 0x1e, 0x1e, 0x14, 0x19, 0x05, 0x3c, 0x19, 0x14, 0x1e, 0x19, 0x19, 0x19, 0x19},
    [TYPE_PSYCHIC] = {0x00, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x14, 0x19, 0x19, 0x19, 0x3c, 0x1e, 0x19, 0x1e, 0x19, 0x1e, 0x19},
    [TYPE_BUG] = {0x00, 0x19, 0x1e, 0x19, 0x14, 0x19, 0x19, 0x14, 0x19, 0x14, 0x1e, 0x19, 0x3c, 0x1e, 0x19, 0x19, 0x19, 0x19},
    [TYPE_ROCK] = {0x00, 0x14, 0x14, 0x1e, 0x1e, 0x19, 0x19, 0x1e, 0x14, 0x1e, 0x14, 0x19, 0x19, 0x3c, 0x19, 0x19, 0x19, 0x1e},
    [TYPE_GHOST] = {0x00, 0x05, 0x19, 0x19, 0x19, 0x19, 0x19, 0x05, 0x14, 0x19, 0x19, 0x1e, 0x14, 0x19, 0x3c, 0x19, 0x1e, 0x19},
    [TYPE_DRAGON] = {0x00, 0x19, 0x14, 0x14, 0x14, 0x14, 0x1e, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x3c, 0x19, 0x19},
    [TYPE_DARK] = {0x00, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x1e, 0x19, 0x19, 0x19, 0x05, 0x1e, 0x19, 0x14, 0x19, 0x3c, 0x19},
    [TYPE_STEEL] = {0x00, 0x14, 0x1e, 0x19, 0x14, 0x19, 0x14, 0x1e, 0x05, 0x1e, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x3c},
};

const FriendAreaSettings gFriendAreaSettings[FRIEND_AREA_COUNT] =
{
    [FRIEND_AREA_NONE] = {
        .num_pokemon = 0,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 0,
    },
    [FRIEND_AREA_BOUNTIFUL_SEA] = {
        .num_pokemon = 9,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 5500,
    },
    [FRIEND_AREA_TREASURE_SEA] = {
        .num_pokemon = 10,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 4500,
    },
    [FRIEND_AREA_SERENE_SEA] = {
        .num_pokemon = 4,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 8000,
    },
    [FRIEND_AREA_DEEP_SEA_FLOOR] = {
        .num_pokemon = 12,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 5500,
    },
    [FRIEND_AREA_DEEP_SEA_CURRENT] = {
        .num_pokemon = 1,
        .unlock_condition = UNLOCK_LEGENDARY_REQUEST,
        .price = 0,
    },
    [FRIEND_AREA_SEAFLOOR_CAVE] = {
        .num_pokemon = 1,
        .unlock_condition = UNLOCK_LEGENDARY_REQUEST,
        .price = 0,
    },
    [FRIEND_AREA_SHALLOW_BEACH] = {
        .num_pokemon = 5,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 5000,
    },
    [FRIEND_AREA_MT_DEEPGREEN] = {
        .num_pokemon = 12,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 130,
    },
    [FRIEND_AREA_MT_CLEFT] = {
        .num_pokemon = 9,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 5000,
    },
    [FRIEND_AREA_MT_MOONVIEW] = {
        .num_pokemon = 6,
        .unlock_condition = UNLOCK_WONDER_MAIL,
        .price = 0,
    },
    [FRIEND_AREA_RAINBOW_PEAK] = {
        .num_pokemon = 1,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 6500,
    },
    [FRIEND_AREA_WILD_PLAINS] = {
        .num_pokemon = 13,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 100,
    },
    [FRIEND_AREA_BEAU_PLAINS] = {
        .num_pokemon = 12,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 600,
    },
    [FRIEND_AREA_SKY_BLUE_PLAINS] = {
        .num_pokemon = 13,
        .unlock_condition = UNLOCK_WONDER_MAIL,
        .price = 0,
    },
    [FRIEND_AREA_SAFARI] = {
        .num_pokemon = 15,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 700,
    },
    [FRIEND_AREA_SCORCHED_PLAINS] = {
        .num_pokemon = 10,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 5000,
    },
    [FRIEND_AREA_SACRED_FIELD] =  {
        .num_pokemon = 3,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 6500
    },
    [FRIEND_AREA_MIST_RISE_FOREST] = {
        .num_pokemon = 14,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 150
    },
    [FRIEND_AREA_FLYAWAY_FOREST] = {
        .num_pokemon = 12,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 550
    },
    [FRIEND_AREA_OVERGROWN_FOREST] = {
        .num_pokemon = 9,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 600
    },
    [FRIEND_AREA_ENERGETIC_FOREST] = {
        .num_pokemon = 15,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 5000
    },
    [FRIEND_AREA_MUSHROOM_FOREST] = {
        .num_pokemon = 7,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 500
    },
    [FRIEND_AREA_HEALING_FOREST] = {
        .num_pokemon = 1,
        .unlock_condition = UNLOCK_LEGENDARY_REQUEST,
        .price = 0
    },
    [FRIEND_AREA_TRANSFORM_FOREST] = {
        .num_pokemon = 6,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 500
    },
    [FRIEND_AREA_SECRETIVE_FOREST] = {
        .num_pokemon = 9,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 6500
    },
    [FRIEND_AREA_RUB_A_DUB_RIVER] = {
        .num_pokemon = 7,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 500
    },
    [FRIEND_AREA_TADPOLE_POND] = {
        .num_pokemon = 9,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 500
    },
    [FRIEND_AREA_TURTLESHELL_POND] = {
        .num_pokemon = 10,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 5500
    },
    [FRIEND_AREA_MYSTIC_LAKE] = {
        .num_pokemon = 4,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 2500
    },
    [FRIEND_AREA_WATERFALL_LAKE] = {
        .num_pokemon = 4,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 3500
    },
    [FRIEND_AREA_PEANUT_SWAMP] = {
        .num_pokemon = 7,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 2500
    },
    [FRIEND_AREA_POISON_SWAMP] = {
        .num_pokemon = 6,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 8500
    },
    [FRIEND_AREA_ECHO_CAVE] = {
        .num_pokemon = 11,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 7500
    },
    [FRIEND_AREA_CRYPTIC_CAVE] = {
        .num_pokemon = 1,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 6500
    },
    [FRIEND_AREA_DRAGON_CAVE] = {
        .num_pokemon = 3,
        .unlock_condition = UNLOCK_WONDER_MAIL,
        .price = 0
    },
    [FRIEND_AREA_BOULDER_CAVE] = {
        .num_pokemon = 4,
        .unlock_condition = UNLOCK_WONDER_MAIL,
        .price = 0
    },
    [FRIEND_AREA_JUNGLE] = {
        .num_pokemon = 13,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 800
    },
    [FRIEND_AREA_DECREPIT_LAB] = {
        .num_pokemon = 7,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 1000
    },
    [FRIEND_AREA_MT_DISCIPLINE] = {
        .num_pokemon = 11,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 1200
    },
    [FRIEND_AREA_THUNDER_MEADOW] = {
        .num_pokemon = 11,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 1000
    },
    [FRIEND_AREA_POWER_PLANT] = {
        .num_pokemon = 6,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 600
    },
    [FRIEND_AREA_CRATER] = {
        .num_pokemon = 7,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 7500
    },
    [FRIEND_AREA_FURNACE_DESERT] = {
        .num_pokemon = 7,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 8500
    },
    [FRIEND_AREA_AGED_CHAMBER_AN] = {
        .num_pokemon = 14,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 5500
    },
    [FRIEND_AREA_AGED_CHAMBER_O_EXCLAIM] = {
        .num_pokemon = 14,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 5500
    },
    [FRIEND_AREA_ANCIENT_RELIC] = {
        .num_pokemon = 6,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 8000
    },
    [FRIEND_AREA_DARKNESS_RIDGE] = {
        .num_pokemon = 13,
        .unlock_condition = UNLOCK_LEGENDARY_REQUEST,
        .price = 0
    },
    [FRIEND_AREA_FRIGID_CAVERN] = {
        .num_pokemon = 7,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 9000
    },
    [FRIEND_AREA_ICE_FLOE_BEACH] = {
        .num_pokemon = 5,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 9500
    },
    [FRIEND_AREA_VOLCANIC_PIT] = {
        .num_pokemon = 1,
        .unlock_condition = UNLOCK_LEGENDARY_REQUEST,
        .price = 0
    },
    [FRIEND_AREA_STRATOS_LOOKOUT] = {
        .num_pokemon = 1,
        .unlock_condition = UNLOCK_LEGENDARY_REQUEST,
        .price = 0
    },
    [FRIEND_AREA_RAVAGED_FIELD] = {
        .num_pokemon = 5,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 1000
    },
    [FRIEND_AREA_MAGNETIC_QUARRY] = {
        .num_pokemon = 3,
        .unlock_condition = UNLOCK_SHOP_STORY,
        .price = 1000
    },
    [FRIEND_AREA_LEGENDARY_ISLAND] = {
        .num_pokemon = 3,
        .unlock_condition = UNLOCK_LEGENDARY_REQUEST,
        .price = 7500
    },
    [FRIEND_AREA_SOUTHERN_ISLAND] = {
        .num_pokemon = 2,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 9500
    },
    [FRIEND_AREA_ENCLOSED_ISLAND] = {
        .num_pokemon = 1,
        .unlock_condition = UNLOCK_LEGENDARY_REQUEST,
        .price = 0
    },
    [FRIEND_AREA_FINAL_ISLAND] = {
        .num_pokemon = 1,
        .unlock_condition = UNLOCK_SHOP_POST_GAME,
        .price = 8500
    },
};

const s16 gPowerBandBoost = 12;
const s16 gSpecialBandBoost = 12;
const s16 gDefScarfBoost = 8;
const s16 gZincBandBoost = 8;
const s16 gMunchBeltBoost = 8;

const u8 gBestResistTypeTable[NUM_TYPES] =
{
    [TYPE_NONE] = TYPE_NONE,
    [TYPE_NORMAL] = TYPE_GHOST,
    [TYPE_FIRE] = TYPE_WATER,
    [TYPE_WATER] = TYPE_GRASS,
    [TYPE_GRASS] = TYPE_BUG,
    [TYPE_ELECTRIC] = TYPE_GROUND,
    [TYPE_ICE] = TYPE_FIRE,
    [TYPE_FIGHTING] = TYPE_GHOST,
    [TYPE_POISON] = TYPE_STEEL,
    [TYPE_GROUND] = TYPE_FLYING,
    [TYPE_FLYING] = TYPE_ROCK,
    [TYPE_PSYCHIC] = TYPE_DARK,
    [TYPE_BUG] = TYPE_POISON,
    [TYPE_ROCK] = TYPE_FIGHTING,
    [TYPE_GHOST] = TYPE_NORMAL,
    [TYPE_DRAGON] = TYPE_STEEL,
    [TYPE_DARK] = TYPE_DARK,
    [TYPE_STEEL] = TYPE_ELECTRIC,
};

const bool8 gIsTypePhysicalTable[NUM_TYPES] = {
    [TYPE_NONE] = TRUE,
    [TYPE_NORMAL] = TRUE,
    [TYPE_FIGHTING] = TRUE,
    [TYPE_POISON] = TRUE,
    [TYPE_GROUND] = TRUE,
    [TYPE_FLYING] = TRUE,
    [TYPE_BUG] = TRUE,
    [TYPE_ROCK] = TRUE,
    [TYPE_GHOST] = TRUE,
    [TYPE_STEEL] = TRUE,
};
const s32 gUnknown_810AC90[10] = {2, 4, 6, 7, 8, 9, 0xA, 0xD, 0xF, 0x11};
const s16 gFrenzyPlantIQReq = 333;
const s16 gHydroCannonIQReq = 333;
const s16 gBlastBurnIQReq = 333;
const s16 gVoltTackleIQReq = 333;

const u8 gDungeonWaterType[76] = {
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_WATER,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x1B: SKY_DUSK_FOREST_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x1C: SKY_DUSK_FOREST_DEEP_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
    DUNGEON_WATER_TYPE_NONE,
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x1E: SKY_DEEP_DUSK_FOREST_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x1F: SKY_DEEP_DUSK_FOREST_DEEP_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x20: SKY_BRINE_CAVE_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x21: SKY_BRINE_CAVE_DEEP_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_WATER,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x29: SKY_DARK_HILL_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
    DUNGEON_WATER_TYPE_NONE,
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x2B: SKY_DARK_HILL_DEEP_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_LAVA,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_LAVA,
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x31: Crystal Crossing (SKY_CRYSTAL_CROSSING_TILESET) */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
    DUNGEON_WATER_TYPE_NONE,
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x33: SKY_SEALED_RUIN_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
    DUNGEON_WATER_TYPE_NONE,
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x35: SKY_SEALED_RUIN_PIT_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x36: SKY_BRINE_SEA_CAVE_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
#ifdef SKY_STORY
    DUNGEON_WATER_TYPE_WATER, /* 0x37: SKY_LOWER_BRINE_TILESET */
#else
    DUNGEON_WATER_TYPE_NONE,
#endif
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_LAVA,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_LAVA,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
    DUNGEON_WATER_TYPE_NONE,
};

const struct ExclusivePokemon gExclusivePokemon[NUM_EXCLUSIVE_POKEMON] = {

    RED_EXCLUSIVE(MONSTER_PORYGON),
    BLUE_EXCLUSIVE(MONSTER_PORYGON2),
    BLUE_EXCLUSIVE(MONSTER_MAGIKARP),
    BLUE_EXCLUSIVE(MONSTER_GYARADOS),
    RED_EXCLUSIVE(MONSTER_FEEBAS),
    RED_EXCLUSIVE(MONSTER_MILOTIC),
    RED_EXCLUSIVE(MONSTER_PLUSLE),
    BLUE_EXCLUSIVE(MONSTER_MINUN),
    BLUE_EXCLUSIVE(MONSTER_LAPRAS),
    RED_EXCLUSIVE(MONSTER_MANTINE),
    RED_EXCLUSIVE(MONSTER_ROSELIA),
    BLUE_EXCLUSIVE(MONSTER_AIPOM),
};
