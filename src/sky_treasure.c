/* Explorers of Sky demake: treasure boxes and Eggs (sky build only,
 * documentation/Features/SkyTreasure.md).
 *
 * EoS hands out both as job rewards: a box (Gorgeous Box .. Sinister Box,
 * items 260-271 here) waits for Xatu Appraisal to open it (sky_appraisal.c),
 * and an Egg goes straight to Chansey Day Care (sky_day_care.c), which hatches
 * it after a few days. A box holds an Exclusive Item or one of its kind's
 * ordinary items, with EoS's odds (SkyTreasure_OpenBox). The Egg's Pokémon are
 * babies whose sprites the sky build links (tools/sky_sprite_keep.py reads this
 * file's MONSTER_ names). */
#include "global.h"
#include "globaldata.h"
#include "constants/item.h"
#include "constants/monster.h"
#include "code_80958E8.h"
#include "event_flag.h"
#include "items.h"
#include "random.h"
#include "sky_exclusive.h"
#include "sky_treasure.h"

/* The ordinary items each box can hold (ITEM_NOTHING ends a list) */
static const ItemId sGorgeousBox[] = { ITEM_GOLD_RIBBON, ITEM_JOY_RIBBON, ITEM_BEAUTY_SCARF, ITEM_SUN_RIBBON,
                                       ITEM_LUNAR_RIBBON, ITEM_GOLD_FANG, ITEM_GOLD_GUMMI, ITEM_ROYAL_GUMMI, ITEM_NOTHING };
static const ItemId sHeavyBox[] = { ITEM_GRAVELEROCK, ITEM_GEO_PEBBLE, ITEM_IRON_THORN, ITEM_METAL_COAT,
                                    ITEM_TIGHT_BELT, ITEM_POWER_BAND, ITEM_HUGE_APPLE, ITEM_BIG_APPLE, ITEM_NOTHING };
static const ItemId sShinyBox[] = { ITEM_SILVER_SPIKE, ITEM_THUNDERSTONE, ITEM_MOON_STONE, ITEM_SUN_STONE,
                                    ITEM_FIRE_STONE, ITEM_WATER_STONE, ITEM_LEAF_STONE, ITEM_SILVER_GUMMI, ITEM_NOTHING };
static const ItemId sNiftyBox[] = { ITEM_X_RAY_SPECS, ITEM_GOGGLE_SPECS, ITEM_LOCKON_SPECS, ITEM_SCOPE_LENS,
                                    ITEM_TWIST_BAND, ITEM_PIERCE_BAND, ITEM_DETECT_BAND, ITEM_MOBILE_SCARF, ITEM_NOTHING };
static const ItemId sDaintyBox[] = { ITEM_HEAL_RIBBON, ITEM_PECHA_SCARF, ITEM_PERSIM_BAND, ITEM_FRIEND_BOW,
                                     ITEM_DIET_RIBBON, ITEM_PLAIN_RIBBON, ITEM_PINK_GUMMI, ITEM_WHITE_GUMMI, ITEM_NOTHING };
static const ItemId sGlitteryBox[] = { ITEM_LUMINOUS_ORB, ITEM_SCANNER_ORB, ITEM_RADAR_ORB, ITEM_KINGS_ROCK,
                                       ITEM_DRAGON_SCALE, ITEM_UPGRADE, ITEM_SKY_GUMMI, ITEM_GOLD_GUMMI, ITEM_NOTHING };
static const ItemId sPrettyBox[] = { ITEM_BEAUTY_SCARF, ITEM_JOY_RIBBON, ITEM_SUN_RIBBON, ITEM_CLEAR_GUMMI,
                                     ITEM_YELLOW_GUMMI, ITEM_ORANGE_GUMMI, ITEM_BLUE_GUMMI, ITEM_GRASS_GUMMI, ITEM_NOTHING };
static const ItemId sDeluxeBox[] = { ITEM_GINSENG, ITEM_LIFE_SEED, ITEM_REVIVER_SEED, ITEM_MAX_ELIXIR,
                                     ITEM_PROTEIN, ITEM_CALCIUM, ITEM_IRON, ITEM_ZINC, ITEM_NOTHING };
static const ItemId sLightBox[] = { ITEM_WARP_SCARF, ITEM_PASS_SCARF, ITEM_SNEAK_SCARF, ITEM_DODGE_SCARF,
                                    ITEM_QUICK_SEED, ITEM_PURE_SEED, ITEM_ESCAPE_ORB, ITEM_ALL_MACH_ORB, ITEM_NOTHING };
static const ItemId sCuteBox[] = { ITEM_ORAN_BERRY, ITEM_SITRUS_BERRY, ITEM_PECHA_BERRY, ITEM_CHERI_BERRY,
                                   ITEM_CHESTO_BERRY, ITEM_RAWST_BERRY, ITEM_OREN_BERRY, ITEM_HEAL_SEED, ITEM_NOTHING };
static const ItemId sHardBox[] = { ITEM_DEF_SCARF, ITEM_ZINC_BAND, ITEM_SPECIAL_BAND, ITEM_STAMINA_BAND,
                                   ITEM_RACKET_BAND, ITEM_NOSTICK_CAP, ITEM_IRON, ITEM_ZINC, ITEM_NOTHING };
static const ItemId sSinisterBox[] = { ITEM_DOOM_SEED, ITEM_VIOLENT_SEED, ITEM_DROPEYE_SEED, ITEM_TWO_EDGE_ORB,
                                       ITEM_FOE_FEAR_ORB, ITEM_FOE_SEAL_ORB, ITEM_PETRIFY_ORB, ITEM_BLACK_GUMMI, ITEM_NOTHING };

static const ItemId *const sBoxContents[NUM_SKY_BOXES] = {
    sGorgeousBox, sHeavyBox, sShinyBox, sNiftyBox, sDaintyBox, sGlitteryBox,
    sPrettyBox, sDeluxeBox, sLightBox, sCuteBox, sHardBox, sSinisterBox,
};

/* The Egg's Pokémon (the index is the job's itemReward) */
static const s16 sSkyEggSpecies[] = {
    MONSTER_PICHU, MONSTER_TOGEPI, MONSTER_ELEKID, MONSTER_MAGBY, MONSTER_AZURILL, MONSTER_WYNAUT,
    MONSTER_BUDEW, MONSTER_CHINGLING, MONSTER_BONSLY, MONSTER_MUNCHLAX, MONSTER_RIOLU,
};

bool8 SkyTreasure_IsBox(ItemId id)
{
    return id >= ITEM_FIRST_BOX && id <= ITEM_LAST_BOX;
}

ItemId SkyTreasure_BoxItem(u8 kind)
{
    if (kind >= NUM_SKY_BOXES)
        kind = 0;
    return ITEM_FIRST_BOX + kind;
}

/* What Xatu finds in the box, with EoS's odds for a box a monster drops
 * (overlay 29, 0x23460dc): the species' weights in EoS's monster.md (+0x3C),
 * 21 for an ordinary item, 27 and 28 for the first and the second of the
 * species' 1-star Exclusive Items (every starter family's weights). The GBA's
 * boxes are job rewards, so the species is the leader's or the partner's (the
 * ones its Exclusive Items cover); an ordinary item comes from the kind's list
 * (EoS takes it from the dungeon's floor items, which a job reward has none
 * of). */
#define BOX_WEIGHT_ORDINARY 21
#define BOX_WEIGHT_FIRST 27
#define BOX_WEIGHT_SECOND 28

ItemId SkyTreasure_OpenBox(ItemId box)
{
    const ItemId *list;
    s32 n, roll;

    if (!SkyTreasure_IsBox(box))
        return ITEM_NOTHING;
    roll = RandInt(BOX_WEIGHT_ORDINARY + BOX_WEIGHT_FIRST + BOX_WEIGHT_SECOND);
    if (roll >= BOX_WEIGHT_ORDINARY) {
        ItemId exclusive = SkyExcl_BoxItem(roll < BOX_WEIGHT_ORDINARY + BOX_WEIGHT_FIRST ? 0 : 1);

        if (exclusive != ITEM_NOTHING)
            return exclusive;
    }
    list = sBoxContents[box - ITEM_FIRST_BOX];
    for (n = 0; list[n] != ITEM_NOTHING; n++)
        ;
    return list[RandInt(n)];
}

s32 SkyTreasure_BoxesInBag(void)
{
    s32 i, n = 0;

    for (i = 0; i < INVENTORY_SIZE; i++) {
        if (ItemExists(&gTeamInventoryRef->teamItems[i]) && SkyTreasure_IsBox(gTeamInventoryRef->teamItems[i].id))
            n++;
    }
    return n;
}

s32 SkyTreasure_EggSpeciesCount(void)
{
    return ARRAY_COUNT(sSkyEggSpecies);
}

s16 SkyTreasure_EggSpecies(u8 index)
{
    if (index >= ARRAY_COUNT(sSkyEggSpecies))
        index = 0;
    return sSkyEggSpecies[index];
}

/* The species in Chansey's Egg, or MONSTER_NONE */
s16 SkyTreasure_HeldEgg(void)
{
    s32 species = (s16)GetScriptVarValue(NULL, SKY_EGG_SPECIES);

    if (species <= MONSTER_NONE || species >= MONSTER_MAX)
        return MONSTER_NONE;
    return species;
}

s32 SkyTreasure_EggDaysLeft(void)
{
    return GetScriptVarValue(NULL, SKY_EGG_DAYS);
}

/* A job's Egg goes to Chansey; FALSE when she already looks after one. */
bool8 SkyTreasure_ReceiveEgg(u8 index)
{
    if (SkyTreasure_HeldEgg() != MONSTER_NONE)
        return FALSE;
    SetScriptVarValue(NULL, SKY_EGG_SPECIES, SkyTreasure_EggSpecies(index));
    SetScriptVarValue(NULL, SKY_EGG_DAYS, SKY_EGG_HATCH_DAYS);
    return TRUE;
}

void SkyTreasure_ClearEgg(void)
{
    SetScriptVarValue(NULL, SKY_EGG_SPECIES, MONSTER_NONE);
    SetScriptVarValue(NULL, SKY_EGG_DAYS, 0);
}

/* A day passed (SkyBoards_NewDay): the Egg is a day closer to hatching. */
void SkyTreasure_NewDay(void)
{
    s32 days;

    if (SkyTreasure_HeldEgg() == MONSTER_NONE)
        return;
    days = GetScriptVarValue(NULL, SKY_EGG_DAYS);
    if (days > 0)
        SetScriptVarValue(NULL, SKY_EGG_DAYS, days - 1);
}

bool8 SkyTreasure_IsValidMailReward(u8 rewardType, u8 itemReward)
{
    if (rewardType == SKY_REWARD_TYPE_BOX)
        return itemReward < NUM_SKY_BOXES;
    if (rewardType == SKY_REWARD_TYPE_EGG)
        return itemReward < ARRAY_COUNT(sSkyEggSpecies);
    return FALSE;
}

static bool8 IsEggJob(const WonderMail *mail)
{
    return mail->mailType != MAIL_TYPE_NONE && mail->rewardType == SKY_REWARD_TYPE_EGG;
}

/* Another Egg is on offer: on a board, or among the taken jobs. */
static bool8 EggJobListed(const WonderMail *except)
{
    s32 i;

    for (i = 0; i < MAX_PELIPPER_BOARD_JOBS; i++) {
        const WonderMail *mail = &gUnknown_203B490->pelipperBoardJobs[i];

        if (mail != except && IsEggJob(mail))
            return TRUE;
    }
    for (i = 0; i < MAX_ACCEPTED_JOBS; i++) {
        if (IsEggJob(&gUnknown_203B490->jobSlots[i]))
            return TRUE;
    }
    return FALSE;
}

/* A new board job: sometimes a box (3 in 16) or an Egg (1 in 16) instead of
 * Red's reward, once Xatu and Chansey are open ((12, 1), as in EoS). The draw
 * comes from the job's own dungeon seed, so the game's random sequence (and the
 * story's dungeons) stays as it was. One Egg at a time: none while Chansey
 * looks after one or another Egg job is listed. */
void SkyTreasure_RollJobReward(WonderMail *mail)
{
    u32 hash;
    u32 roll;

    if (ScriptVarScenarioBefore(SCENARIO_MAIN, 12, 1))
        return;
    hash = (mail->dungeonSeed.seed ^ ((u32)mail->clientSpecies << 12)) * 2654435761u;
    roll = (hash >> 24) & 15;
    if (roll == 0 && SkyTreasure_HeldEgg() == MONSTER_NONE && !EggJobListed(mail)) {
        mail->rewardType = SKY_REWARD_TYPE_EGG;
        mail->itemReward = ((hash >> 8) & 0xFF) % ARRAY_COUNT(sSkyEggSpecies);
    }
    else if (roll <= 2) {
        mail->rewardType = SKY_REWARD_TYPE_BOX;
        mail->itemReward = ((hash >> 8) & 0xFF) % NUM_SKY_BOXES;
    }
}

/* A reward's item (a box's id is past what MissionRewards' u8 holds) */
ItemId SkyTreasure_RewardItem(const MissionRewards *rewards, s32 index)
{
    if (rewards->rewardType == SKY_MISSION_REWARD_EGG)
        return ITEM_NOTHING;
    if (rewards->rewardType == SKY_MISSION_REWARD_BOX)
        return index == 0 ? SkyTreasure_BoxItem(rewards->itemRewards[0]) : ITEM_NOTHING;
    return rewards->itemRewards[index];
}

#if defined(DEBUG_SKY_TREASURE) && DEBUG_SKY_TREASURE == 1
/* The regression suite's "treasure" ROM (make DEBUG_SKY_TREASURE=1): a new
 * game holds a Gorgeous Box and 1000 Poké, and Chansey an Egg due to hatch
 * (scripts/cloud/sky_regression/checks/treasure.py). */
void SkyTreasure_DebugSetup(void)
{
    Item box;

    ItemIdToItem(&box, ITEM_GORGEOUS_BOX, FALSE);
    AddItemToInventory(&box);
    /* a set for the Croagunk Swap Shop (the "swap" ROM) */
    {
        ItemId first, need[3];
        s32 i, n;

        if (SkyExcl_TeamRecipes(&first, 1) != 0) {
            n = SkyExcl_Recipe(first, need);
            for (i = 0; i < n; i++) {
                ItemIdToItem(&box, need[i], FALSE);
                AddItemToInventory(&box);
            }
        }
    }
    gTeamInventoryRef->teamMoney = 1000;
    SkyTreasure_ReceiveEgg(0);
    SetScriptVarValue(NULL, SKY_EGG_DAYS, 0);
}
#endif
