/*
 * Explorers of Sky demake: EoS's items Red lacks (ids 245-259, sky build
 * only). Their data is data/item/item_*_sky.*; documentation/Features/EosItems.md.
 *
 * The effects follow EoS's item descriptions, with Red's own status code:
 *  - X-Eye Seed: cross-eyed; Pure Seed: a warp next to the stairs; Via Seed:
 *    a random warp; Violent Seed: Attack and Sp. Atk. to their maximums;
 *  - Dropeye Seed: STATUS_DROPEYE (blinker class), the floor dark around the
 *    Pokemon even in rooms; Slip Seed: STATUS_SLIP (invisible class), water
 *    crossable (src/dungeon_logic.c). Both last the floor;
 *  - Reviser Seed: Item Master's revive (src/dungeon_damage.c), eaten a Plain
 *    Seed; Dough Seed: a team member eating it brings more Poke on the next
 *    floor; Mix Elixir: Linoone's PP; Oren Berry: 10 damage;
 *  - Spurn Orb: the room's enemies warped; All-Mach Orb: the team on the
 *    floor sped up; Foe-Fear Orb: the room's enemies terrified (cowering);
 *    All-Hit Orb: the team in the room focused (critical hits); Foe-Seal Orb:
 *    the room's enemies paused.
 */
#include "global.h"
#include "globaldata.h"
#include "sky_eos_items.h"
#include "constants/dungeon_exit.h"
#include "constants/iq_skill.h"
#include "constants/residual_damage.h"
#include "constants/status.h"
#include "constants/targeting.h"
#include "dungeon_8041AD0.h"
#include "dungeon_config.h"
#include "dungeon_damage.h"
#include "dungeon_items.h"
#include "dungeon_logic.h"
#include "dungeon_map.h"
#include "dungeon_map_access.h"
#include "dungeon_message.h"
#include "dungeon_random.h"
#include "dungeon_range.h"
#include "dungeon_strings.h"
#include "dungeon_tilemap.h"
#include "dungeon_util.h"
#include "items.h"
#include "move_orb_actions_1.h"
#include "move_orb_effects_1.h"
#include "move_orb_effects_2.h"
#include "structs/map.h"
#include "structs/str_dungeon.h"
#include "warp_target.h"

#define OREN_BERRY_DAMAGE 10 // EoS overlay10
#define DOUGH_SEED_POKE_PILES 4

// A team member ate a Dough Seed: the next floor gets more Poke.
static EWRAM_DATA bool8 sDoughSeedEaten = FALSE;
// The piles the last Dough Seed added (the self-test reads it).
static EWRAM_DATA u8 sDoughSeedPiles = 0;

static void DropeyeStatusTarget(Entity *user, Entity *target)
{
    EntityInfo *info;

    if (!EntityIsValid(target))
        return;
    info = GetEntInfo(target);
    SubstitutePlaceholderStringTags(gFormatBuffer_Monsters[0], target, 0);
    if (info->blinkerClassStatus.status != STATUS_DROPEYE) {
        sub_8041E1C(target);
        info->blinkerClassStatus.status = STATUS_DROPEYE;
        info->blinkerClassStatus.turns = 1;
        TryDisplayDungeonLoggableMessage3_Async(user, target, _("{POKEMON_0}'s surroundings went dark!"));
        UpdateCamera(1);
        UpdateTrapsVisibility();
        UpdateMinimap();
    }
    else {
        TryDisplayDungeonLoggableMessage3_Async(user, target, _("{POKEMON_0}'s surroundings are already dark!"));
    }
    UpdateStatusIconFlags(target);
}

static void SlipStatusTarget(Entity *user, Entity *target)
{
    EntityInfo *info;

    if (!EntityIsValid(target))
        return;
    info = GetEntInfo(target);
    SubstitutePlaceholderStringTags(gFormatBuffer_Monsters[0], target, 0);
    if (info->invisibleClassStatus.status != STATUS_SLIP) {
        // Slip replaces the class's other statuses (as Mobile does)
        info->invisibleClassStatus.status = STATUS_SLIP;
        info->invisibleClassStatus.turns = 1;
        TryDisplayDungeonLoggableMessage3_Async(user, target, _("{POKEMON_0} can walk on water now!"));
    }
    else {
        TryDisplayDungeonLoggableMessage3_Async(user, target, _("{POKEMON_0} can already walk on water!"));
    }
    UpdateStatusIconFlags(target);
}

bool8 EosItems_ApplyFood(Entity *user, Entity *target, ItemId itemId)
{
    switch (itemId) {
        case ITEM_X_EYE_SEED:
            CrossEyeVisionTarget(user, target);
            return TRUE;
        case ITEM_PURE_SEED:
            WarpTarget(user, target, 1, NULL);
            return TRUE;
        case ITEM_VIA_SEED:
            WarpTarget(user, target, 0, NULL);
            return TRUE;
        case ITEM_VIOLENT_SEED:
            BoostOffensiveStat(user, target, gStatIndexAtkDef, 99);
            BoostOffensiveStat(user, target, gStatIndexSpecial, 99);
            return TRUE;
        case ITEM_DROPEYE_SEED:
            DropeyeStatusTarget(user, target);
            return TRUE;
        case ITEM_SLIP_SEED:
            SlipStatusTarget(user, target);
            return TRUE;
        case ITEM_REVISER_SEED:
            // Eaten, it is a Plain Seed (it revives only with Item Master)
            TryDisplayDungeonLoggableMessage3_Async(user, target, gUnknown_80F89F4);
            return TRUE;
        case ITEM_DOUGH_SEED:
            if (EntityIsValid(target) && !GetEntInfo(target)->isNotTeamMember) {
                sDoughSeedEaten = TRUE;
                TryDisplayDungeonLoggableMessage3_Async(user, target, _("It feels like there will be more money\non the next floor!"));
            }
            else {
                TryDisplayDungeonLoggableMessage3_Async(user, target, gUnknown_80F89F4);
            }
            return TRUE;
        case ITEM_MIX_ELIXIR:
            if (EntityIsValid(target) && GetEntInfo(target)->id == MONSTER_LINOONE)
                RestorePPTarget(user, target, 999);
            else
                TryDisplayDungeonLoggableMessage3_Async(user, target, gUnknown_80F89F4);
            return TRUE;
        case ITEM_OREN_BERRY:
            if (EntityIsValid(target)) {
                SubstitutePlaceholderStringTags(gFormatBuffer_Monsters[0], target, 0);
                TryDisplayDungeonLoggableMessage3_Async(user, target, _("Ouch! The Berry was awful!"));
                DealDamageToEntity_Async(target, OREN_BERRY_DAMAGE, RESIDUAL_DAMAGE_REGULAR, DUNGEON_EXIT_FAINTED_FROM_ITEM);
            }
            return TRUE;
    }
    return FALSE;
}

bool8 EosItems_IsOrb(ItemId itemId)
{
    return itemId >= ITEM_SPURN_ORB && itemId <= ITEM_FOE_SEAL_ORB;
}

// The orb's targets: the room's (or, in a corridor, the nearby) Pokemon.
static bool8 OrbReaches(Entity *user, Entity *mon)
{
    return mon == user || IsPositionActuallyInSight(&user->pos, &mon->pos);
}

static bool8 IsEnemyOf(Entity *user, Entity *mon)
{
    return GetTreatmentBetweenMonsters(user, mon, TRUE, FALSE) == TREATMENT_TREAT_AS_ENEMY;
}

bool8 EosItems_UseOrb_Async(Entity *user, ItemId itemId)
{
    s32 i;
    s32 hits = 0;
    Entity *targets[DUNGEON_MAX_POKEMON];
    s32 count = 0;

    // the targets first: a warp or a faint changes the list
    if (itemId == ITEM_ALL_MACH_ORB) {
        for (i = 0; i < MAX_TEAM_MEMBERS; i++) {
            Entity *mon = gDungeon->teamPokemon[i];
            if (EntityIsValid(mon))
                targets[count++] = mon;
        }
    }
    else {
        for (i = 0; i < DUNGEON_MAX_POKEMON; i++) {
            Entity *mon = gDungeon->activePokemon[i];
            bool8 enemy;

            if (!EntityIsValid(mon) || !OrbReaches(user, mon))
                continue;
            enemy = (mon != user && IsEnemyOf(user, mon));
            if ((itemId == ITEM_ALL_HIT_ORB) != enemy)
                targets[count++] = mon;
        }
    }

    for (i = 0; i < count; i++) {
        Entity *mon = targets[i];

        if (!EntityIsValid(user))
            break;
        if (!EntityIsValid(mon))
            continue;
        hits++;
        switch (itemId) {
            case ITEM_SPURN_ORB:
                WarpTarget(user, mon, 0, NULL);
                break;
            case ITEM_ALL_MACH_ORB:
                BoostSpeed(user, mon, 0, TRUE);
                break;
            case ITEM_FOE_FEAR_ORB:
                CowerStatusTarget(user, mon, TRUE);
                break;
            case ITEM_ALL_HIT_ORB:
                FocusEnergyStatusTarget(user, mon);
                break;
            case ITEM_FOE_SEAL_ORB:
                PausedStatusTarget(user, mon, 0, CalculateStatusTurns(mon, gPauseTurnRange, TRUE), TRUE);
                break;
        }
    }

    if (hits == 0 && EntityIsValid(user))
        LogMessageByIdWithPopupCheckUser_Async(user, gUnknown_80F89F4);
    return TRUE;
}

bool8 EosItems_CameraDropeye(void)
{
    Entity *mon = gDungeon->unk181e8.cameraTarget;

    return EntityIsValid(mon) && GetEntInfo(mon)->blinkerClassStatus.status == STATUS_DROPEYE;
}

void EosItems_SpawnDoughSeedPoke(void)
{
    s32 piles = 0;
    s32 tries;

    if (!sDoughSeedEaten)
        return;
    sDoughSeedEaten = FALSE;

    for (tries = 0; tries < 400 && piles < DOUGH_SEED_POKE_PILES; tries++) {
        DungeonPos pos;
        const Tile *tile;
        Item item;

        pos.x = DungeonRandInt(DUNGEON_MAX_SIZE_X);
        pos.y = DungeonRandInt(DUNGEON_MAX_SIZE_Y);
        tile = GetTile(pos.x, pos.y);
        if (GetTerrainType(tile) != TERRAIN_TYPE_NORMAL || tile->room >= MAX_ROOM_COUNT)
            continue;
        if (tile->terrainFlags & (TERRAIN_TYPE_STAIRS | TERRAIN_TYPE_SHOP | TERRAIN_TYPE_IN_MONSTER_HOUSE))
            continue;
        if (tile->object != NULL)
            continue;
        CreateItemWithStickyChance(&item, ITEM_POKE, FORCE_STICKY_NEVER);
        SpawnItem(&pos, &item, TRUE);
        piles++;
    }
    sDoughSeedPiles = piles;
}

#ifdef DEBUG_EOS_ITEMS
/*
 * The regression suite's self-test (make DEBUG_EOS_ITEMS=1, the "items" test
 * ROM; scripts/cloud/sky_regression/checks/items.py reads gEosItemsTest):
 * on each floor's start, the effects on the leader, then undone so the
 * driver can walk on. One value per field; 0xFF: not run.
 */
#include "data_serializer.h"
#include "constants/walkable_tile.h"

struct EosItemsTest {
    u8 floors;          // floors the test ran on
    u8 slotRoundTrip;   // an id-259 item slot (sticky) written and read back
    u8 heldRoundTrip;   // an id-256 held item, and an id-60 one (quantity 5)
    u8 violentAtk;      // offensive stages after the Violent Seed
    u8 violentSpAtk;
    u8 slip;            // invisible-class status after the Slip Seed
    u8 slipTerrain;     // the leader's crossable terrain with Slip (CROSSABLE_TERRAIN_*)
    u8 floorWater;      // the floor's water: CROSSABLE_TERRAIN_LIQUID, or REGULAR on a lava floor
    u8 dropeye;         // blinker-class status after the Dropeye Seed
    u8 dropeyeCamera;   // EosItems_CameraDropeye() then
    u8 xEye;            // blinker-class status after the X-Eye Seed
    u8 orenDamage;      // HP lost to the Oren Berry
    u8 allMachSpeed;    // speed stage after the All-Mach Orb
    u8 pureStairsDist;  // the leader's distance to the stairs after the Pure Seed
    u8 doughPiles;      // Poke piles the Dough Seed added (floor 2)
    u8 categoryOk;      // categories / action types of ids 245-259 as data/item/item_data_sky.inc
    u8 floorPoke;       // every Poke pile on floor 2
    u8 viaStairsDist;   // the leader's distance to the stairs after the Via Seed (from the stairs)
};
EWRAM_DATA struct EosItemsTest gEosItemsTest = {0};

static bool8 SlotRoundTrip(void)
{
    u8 buf[16];
    DataSerializer seri;
    Item a, b;

    a.flags = ITEM_FLAG_EXISTS | ITEM_FLAG_STICKY;
    a.quantity = 0;
    a.id = ITEM_FOE_SEAL_ORB;
    memset(&b, 0, sizeof(b));
    InitBitWriter(&seri, buf, sizeof(buf));
    WriteItemSlotBits(&seri, &a);
    FinishBitSerializer(&seri);
    InitBitReader(&seri, buf, sizeof(buf));
    ReadItemSlotBits(&seri, &b);
    FinishBitSerializer(&seri);
    return b.id == a.id && b.flags == a.flags && b.quantity == a.quantity;
}

static bool8 HeldRoundTrip(ItemId id, u8 quantity)
{
    u8 buf[16];
    DataSerializer seri;
    BulkItem a, b;

    a.id = id;
    a.quantity = quantity;
    memset(&b, 0, sizeof(b));
    InitBitWriter(&seri, buf, sizeof(buf));
    WriteHeldItemBits(&seri, &a);
    FinishBitSerializer(&seri);
    InitBitReader(&seri, buf, sizeof(buf));
    ReadHeldItemBits(&seri, &b);
    FinishBitSerializer(&seri);
    return b.id == a.id && b.quantity == a.quantity;
}

static s32 Dist(DungeonPos a, DungeonPos b)
{
    s32 dx = a.x - b.x, dy = a.y - b.y;

    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx > dy ? dx : dy;
}

void EosItems_DebugSelfTest_Async(void)
{
    Entity *leader = GetLeader();
    EntityInfo *info;
    s32 i;

    if (!EntityIsValid(leader))
        return;
    info = GetEntInfo(leader);
    gEosItemsTest.floors++;
    if (gEosItemsTest.floors == 2) {
        s32 piles = 0;

        for (i = 0; i < DUNGEON_MAX_ITEMS; i++) {
            Entity *it = gDungeon->items[i];
            if (EntityIsValid(it) && GetItemInfo(it)->id == ITEM_POKE)
                piles++;
        }
        gEosItemsTest.doughPiles = sDoughSeedPiles;
        gEosItemsTest.floorPoke = piles;
        return;
    }
    if (gEosItemsTest.floors != 1)
        return;

    gEosItemsTest.slotRoundTrip = SlotRoundTrip();
    gEosItemsTest.heldRoundTrip = HeldRoundTrip(ITEM_ALL_MACH_ORB, 1) && HeldRoundTrip(ITEM_BLAST_SEED, 5);
    gEosItemsTest.categoryOk = GetItemCategory(ITEM_X_EYE_SEED) == CATEGORY_BERRIES_SEEDS_VITAMINS
        && GetItemCategory(ITEM_OREN_BERRY) == CATEGORY_BERRIES_SEEDS_VITAMINS
        && GetItemCategory(ITEM_SPURN_ORB) == CATEGORY_ORBS && GetItemCategory(ITEM_FOE_SEAL_ORB) == CATEGORY_ORBS
        && GetItemActionType(ITEM_FOE_SEAL_ORB) == ITEM_ACTION_TYPE_ORBS
        && GetItemActionType(ITEM_DOUGH_SEED) == ITEM_ACTION_TYPE_FOOD;

    EosItems_ApplyFood(leader, leader, ITEM_VIOLENT_SEED);
    gEosItemsTest.violentAtk = info->offensiveStages[0];
    gEosItemsTest.violentSpAtk = info->offensiveStages[1];
    info->offensiveStages[0] = info->offensiveStages[1] = DEFAULT_STAT_STAGE;

    EosItems_ApplyFood(leader, leader, ITEM_SLIP_SEED);
    gEosItemsTest.slip = info->invisibleClassStatus.status;
    gEosItemsTest.slipTerrain = SkyEntityCrossableTerrain(info);
    gEosItemsTest.floorWater = gWalkableTileToCrossableTerrain[MOVEMENT_TYPE_WATER];
    info->invisibleClassStatus.status = 0;

    EosItems_ApplyFood(leader, leader, ITEM_DROPEYE_SEED);
    gEosItemsTest.dropeye = info->blinkerClassStatus.status;
    gEosItemsTest.dropeyeCamera = EosItems_CameraDropeye();
    info->blinkerClassStatus.status = 0;

    EosItems_ApplyFood(leader, leader, ITEM_X_EYE_SEED);
    gEosItemsTest.xEye = info->blinkerClassStatus.status;
    info->blinkerClassStatus.status = 0;
    UpdateStatusIconFlags(leader);
    UpdateCamera(1);
    UpdateTrapsVisibility();
    UpdateMinimap();

    {
        s32 hp = info->HP;

        EosItems_ApplyFood(leader, leader, ITEM_OREN_BERRY);
        gEosItemsTest.orenDamage = hp - info->HP;
        info->HP = hp;
    }

    EosItems_UseOrb_Async(leader, ITEM_ALL_MACH_ORB);
    gEosItemsTest.allMachSpeed = info->speedStage;

    EosItems_ApplyFood(leader, leader, ITEM_PURE_SEED);
    gEosItemsTest.pureStairsDist = EntityIsValid(leader) ? Dist(leader->pos, gDungeon->stairsSpawn) : 0xFF;
    // the Via Seed's random warp takes the leader off the stairs again (the driver walks to them)
    EosItems_ApplyFood(leader, leader, ITEM_VIA_SEED);
    gEosItemsTest.viaStairsDist = EntityIsValid(leader) ? Dist(leader->pos, gDungeon->stairsSpawn) : 0xFF;

    EosItems_ApplyFood(leader, leader, ITEM_DOUGH_SEED);
}
#endif
