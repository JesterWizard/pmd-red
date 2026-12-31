#include "global.h"
#include "globaldata.h"
#include "ground_object.h"
#include "structs/str_ground_script.h"
#include "debug.h"
#include "data_script.h"
#include "event_flag.h"
#include "ground_script.h"
#include "ground_script_file.h"
#include "ground_sprite.h"
#include "ground_sprite_util.h"
#include "ground_lives.h"
#include "ground_map.h"
#include "memory.h"

typedef struct GroundObject {
    // size: 0x1C4
    u8 unk0[4];
    s16 id;
    s16 kind; // kind
    s16 group; // scriptID / group
    s8 sector; // sector
    u8 unused;
    PixelPos unkC;
    PixelPos unk14;
    s8 direction1;
    PixelPos unk20;
    PixelPos unk28;
    PixelPos unk30;
    Action action;
    u32 flags;
    s8 direction;
    PixelPos unk124;
    PixelPos unk12C;
    PixelPos unk134;
    u8 directionRelated;
    s16 unk13E;
    s16 unk140;
    struct UnkGroundSpriteStruct unk144;
} GroundObject;

IWRAM_INIT GroundObject *gGroundObjects = NULL;
#define NUM_GROUND_OBJECTS 0x10

struct GroundObjectTypeData
{
    s16 unk0;
    u8 unk2;
    u8 unk3;
};

extern struct GroundObjectTypeData gGroundObjectTypes[];

static void GroundObject_Delete(s32 index_);
static s32 TryMoveObjectRelative_80AC6AC(GroundObject *param_1, PixelPos *param_2);
static s16 CallbackObjectGetIndex(void *ptr);
static void CallbackObjectGetSize(void *objectPtr_, PixelPos *out);
static void CallbackObjectSetHitboxPos(void *objectPtr_, PixelPos *posOrNull);
static void CallbackObjectSetPositionBounds(void *objectPtr_, PixelPos *from, PixelPos *to);
static void CallbackObjectGetHitboxCenter(void *objectPtr_, PixelPos *out);
static s32 CallbackObjectMoveReal(void *objectPtr_, PixelPos *pos);
static void CallbackObjectGetPosHeightAndUnk(void *objectPtr_, u32 *height, u32 *unk);
static void CallbackObjectSetPosHeight(void *objectPtr_, u32 height);
static void CallbackObjectGetDirection(void *objectPtr_, s8 *dir);
static void CallbackObjectSetDirection(void *objectPtr_, s32 dir_);
static void CallbackObjectSetEventIndex(void *objectPtr_, u16 a1);
static void CallbackObjectSetUnk_80AC998(void *objectPtr_, s32 a1_, s32 a2);
static bool8 CallbackObjectSpriteRelatedCheck_80AC9B8(void *objectPtr_);
static bool8 CallbackObjectSpriteRelated_80AC9DC(void *objectPtr_);
static void CallbackObjectGetFlags(void *objectPtr_, u32 *flags);
static void CallbackObjectSetFlags(void *objectPtr_, u32 flags);
static void CallbackObjectClearFlags(void *objectPtr_, u32 flags);
static s32 CallbackObjectMoveRelative(void *objectPtr_, PixelPos *pos);


static const CallbackData gGroundObjectCallbacks = {
    .maybeId = 2,
    .getIndex = CallbackObjectGetIndex,
    .getSize = CallbackObjectGetSize,
    .getHitboxCenter = CallbackObjectGetHitboxCenter,
    .getPosHeightAndUnk = CallbackObjectGetPosHeightAndUnk,
    .getDirection = CallbackObjectGetDirection,
    .getFlags = CallbackObjectGetFlags,
    .setHitboxPos = CallbackObjectSetHitboxPos,
    .setPositionBounds = CallbackObjectSetPositionBounds,
    .moveReal = CallbackObjectMoveReal,
    .setPosHeight = CallbackObjectSetPosHeight,
    .setDirection = CallbackObjectSetDirection,
    .setEventIndex = CallbackObjectSetEventIndex,
    .livesOnlyNullsub = NULL,
    .func38 = CallbackObjectSetUnk_80AC998,
    .setFlags = CallbackObjectSetFlags,
    .clearFlags = CallbackObjectClearFlags,
    .func44_livesOnlySpriteRelated = NULL,
    .moveRelative = CallbackObjectMoveRelative,
    .func4C_spriteRelatedCheck = CallbackObjectSpriteRelatedCheck_80AC9B8,
    .func50_spriteRelated = CallbackObjectSpriteRelated_80AC9DC,
};
const u8 gGroundObjectFileName[];
#define FAKE_FILENAME gGroundObjectFileName

static const struct ScriptCommand gUnknown_81182F4[] = {
    DEBUGINFO_O(159),
    LABEL(0),
    WAIT(0x78),
    JUMP_LABEL(0),
};

ALIGNED(4) const u8 gGroundObjectFileName[] = "../ground/ground_object.c";

static const struct ScriptCommand gUnknown_8118350[] = {
    DEBUGINFO_O(166),
    { 0x54, 0, 1, 0, 0, NULL },
    LABEL(0),
    WAIT(0x78),
    JUMP_LABEL(0),
};

/* Below the DEBUGINFO scripts: modern builds use __LINE__ there. */
#ifdef SKY_STORY
#include "sky_story.h"
/* Object kinds the demake adds past the 70 vanilla gGroundObjectTypes
 * entries: type 1 (plain prop, no flags), hitbox from GroundObjectData. */
static const struct GroundObjectTypeData sSkyGroundObjectTypes[] = {
    [SKY_OBJ_TOTEM_POLE_1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_TOTEM_POLE_2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_GUILD_GATE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_EXPLORATION_KIT - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_DINNER - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_PEARL - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_OUTLAW_BOARD_PANEL - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_APPLE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_TOTEM_POLE_3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_TOTEM_POLE_4 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_DOJO_WARP - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_BOARD_PANEL_BACK - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_DUGTRIO_HOLE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_TIME_GEAR - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_TIME_GEAR_GLOW - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRUMBLING_ROCK - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_SPLASH - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_LEAF - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_GEYSER - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_APPLE_TREE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CAMP_SPARKLE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_RUNE_STONE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_RUNE_STONE_STILL - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    /* type 9 (flags 1 | 4): the team cannot walk through it, and A finds nothing (no 0x80 / 0x100); EoS H01P99A: DEC-169 */
    [SKY_OBJ_SHARPEDO_BOULDER - SKY_OBJ_TOTEM_POLE_1] = { 9, 0, 0 },
    [SKY_OBJ_LAKE_LIGHT_1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_LAKE_LIGHT_2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_LAKE_LIGHT_3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_LAKE_WATER - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_SKULL_GAS - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_STEAM_2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_STEAM_3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_AMP_SPARKS - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_AMP_TIME_GEAR - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_LETTER - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_BLUE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_PURPLE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_RED - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_ORANGE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_YELLOW - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_GREEN - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_GLOW - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_WAY - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_VIEW_1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_VIEW_2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_VIEW_3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CRYSTAL_VIEW_4 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_KANGASKHAN_ROCK - SKY_OBJ_TOTEM_POLE_1] = { 5, 0, 0 }, /* as Red kind 15: solid, talked to */
    [SKY_OBJ_S14P01A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_S14P01A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_S14P01A3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_S14P01A4 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    /* the Assembly Post's sign in front of the crossroads' watering hole:
     * solid and talked to (as EoS's NULL_6 hitbox there) */
    [SKY_OBJ_ASSEMBLY_SIGN - SKY_OBJ_TOTEM_POLE_1] = { 5, 0, 0 },
    [SKY_OBJ_BIDOOF_DIARY - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_SUNFLORA_DIARY - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_DIMENSION_HOLE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_PRIMAL_DIALGA - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_STOCKADE_ROPES - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_SPIRIT_SWIRL - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_ODD_KEYSTONE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_STOCKADE_SLASH - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_PASSAGE_OF_TIME - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_CELEBI_LIGHT - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_DIALGA_SHADOW - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_DIALGA_CHARGE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_PASSAGE_GLOW - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_P26P01A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_P26P01A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_P26P01A3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_P20P01A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_H02P99C1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_H02P99C2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V21P02A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V22P01A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V22P02A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V22P02A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V22P03A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V22P03A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_P11P01A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_P11P01A3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V23P04A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V23P04A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P01A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P01A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P01A3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P02A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P02A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P03A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P03A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P03A3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P04A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P04A3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P05A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P05A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P05A3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P05A4 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P05A5 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V24P06A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P32A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P33A4 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P33A5 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D30P33A4 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P33A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P33A3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P33A6 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P33A7 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P33A8 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P34A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P34A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D28P34A3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_P12P01A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V25P03A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D01P11B2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D01P11B3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D30P33A5 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V25P04A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V25P04A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V26P04A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V26P04A2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V26P05A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V26P07A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_V26P10A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_D31P31A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_P14P01A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_H02P99A1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_PEAK_PROP_1 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_PEAK_PROP_2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_PEAK_PROP_3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_PEAK_PROP_4 - SKY_OBJ_TOTEM_POLE_1] = { 0xA, 0, 0 },
    [SKY_OBJ_PEAK_PROP_5 - SKY_OBJ_TOTEM_POLE_1] = { 0xA, 0, 0 },
    [SKY_OBJ_PEAK_PROP_6 - SKY_OBJ_TOTEM_POLE_1] = { 0xA, 0, 0 },
    [SKY_OBJ_PEAK_PROP_7 - SKY_OBJ_TOTEM_POLE_1] = { 0xA, 0, 0 },
    [SKY_OBJ_PEAK_CAMPFIRE - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_ICE_BLOCK - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_SEA_EGG - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_AEGIS_EXIT - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_AEGIS_MARK_1 - SKY_OBJ_TOTEM_POLE_1] = { 5, 0, 0 },   /* the stone marker: solid, talked to */
    [SKY_OBJ_AEGIS_MARK_2 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_AEGIS_MARK_3 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_AEGIS_MARK_4 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_AEGIS_MARK_5 - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
    [SKY_OBJ_AEGIS_STAIRS - SKY_OBJ_TOTEM_POLE_1] = { 1, 0, 0 },
};
#endif

static const s16 gUnknown_81183A0[] = {
-1,
0x800,
0x801,
0x1000,
0x1001,
0x1002,
0x1003,
0x800,
0x801,
0x802,
0x803,
0x804,
0x805,
0x806,
0x807,
0x808,
0x809,
0x80A,
0x80B,
0x80C,
0x80D,
0x80E,
0x80F,
0,
#ifdef SKY_STORY
/* 24 .. 26 (chapter 14): EoS's object SetAnimation 21 (sequence 4 once), 9
 * and 12 (sequence 0 / 3 held on its first frame) */
0x1004,
0x300,
0x303,
#endif
};

void AllocGroundObjects(void)
{
    GroundObject *ptr;
    s32 index;

    gGroundObjects = MemoryAlloc(sizeof(GroundObject) * NUM_GROUND_OBJECTS, MEMALLOC_GROUP_6);

    for (index = 0,  ptr = &gGroundObjects[index]; index < NUM_GROUND_OBJECTS; index = (s16)(index + 1), ptr++) {
        ptr->kind = -1;
    }
    DeleteGroundObjects();
}

void DeleteGroundObjects(void)
{
    GroundObject *ptr;
    s32 index;

    ptr = &gGroundObjects[0];
    for (index = 0; index < NUM_GROUND_OBJECTS; index = (s16)(index + 1), ptr++) {
        if (ptr->kind != -1)
            GroundObject_Delete(index);
    }
}

void FreeGroundObjects(void)
{
    DeleteGroundObjects();
    MemoryFree(gGroundObjects);
    gGroundObjects = NULL;
}

void GroundObject_Select(s32 scriptID, s32 group, s32 sector)
{
    const struct GroundScriptHeader *scriptPtr;
    const struct GroundScriptSector *sectorPtr;
    const struct GroundScriptGroup *groupPtr;

    s32 i;
    s32 size;
    const GroundObjectData *objectData;
    s32 sector_s32;
    s32 group_s32;
    s32 scriptID_s32;

    scriptID_s32 = (s16)scriptID;
    group_s32 = (s16)group;
    sector_s32 = (s8)sector;
    scriptPtr = GetGroundScript(scriptID_s32, DEBUG_LOC_PTR(gGroundObjectFileName, 0x126, "GroundObject_Select"));
    Log(0,"GroundObject Select %3d  %3d  %3d", scriptID_s32, group_s32, sector_s32);

    groupPtr = &scriptPtr->groups[group_s32];
    sectorPtr = &groupPtr->sectors[sector_s32];
    objectData = sectorPtr->objects;

    size = sectorPtr->nObjects;
    for (i = 0; i < size; i++, objectData++)
    {
        GroundObject_Add(-1,objectData,group_s32,sector_s32);
    }
}

void GroundObject_Cancel(s32 scriptID, s32 sector)
{
    s32 index;
    GroundObject *ptr;
    s32 sector_s32;
    s32 scriptID_s32;

    scriptID_s32 = (s16)scriptID;
    sector_s32 = (s8) sector;


    Log(0,"GroundObject Cancel %3d", scriptID_s32);

    index = 0;
    ptr = &gGroundObjects[0];
    for(; index < NUM_GROUND_OBJECTS; index = (s16)(index + 1), ptr++)
    {
        if((ptr->kind != -1) && (ptr->group == scriptID_s32))
            if(sector_s32 < 0 || ptr->sector == sector_s32)
                GroundObject_Delete(index);
    }
}

void GroundObject_CancelBlank(void)
{
    s32 index;
    GroundObject *ptr;
    PixelPos stack;

    Log(0,"GroundObject CancelBlank");

    index = 0;
    ptr = &gGroundObjects[0];
    for(; index < NUM_GROUND_OBJECTS; index = (s16)(index + 1), ptr++)
    {
        if(ptr->kind != -1)
        {
            stack.x = ptr->unk124.x + ptr->unk14.x;
            stack.y = ptr->unk124.y + ptr->unk14.y;
            if(!IsOnscreen_80A675C(&ptr->unk144, &stack))
                GroundObject_Delete(index);
        }
    }
}

static s32 GroundObject_Find(s32 kind)
{
    s32 index;
    GroundObject *ptr;

    s32 kind_s32 = (s16)kind;

    index = 0;
    ptr = &gGroundObjects[0];
    for(; index < NUM_GROUND_OBJECTS; index = (s16)(index + 1), ptr++)
    {
        if(ptr->kind == kind_s32) return index;
    }

    return -1;
}

s32 GroundObject_Add(s32 id_, const GroundObjectData *objectData, s32 group_, s32 sector_)
{
      s32 sVar3;
      s32 sVar4;

      s32 index;
      s32 kind;
      GroundObject *parent;
      s32 id;
      s32 group;
      s32 sector;
      bool8 bVar12;
      struct GroundObjectTypeData *typeDataPtr;

      id = (s16)id_;
      group = (s16)group_;
      sector = (s8)sector_;



      kind = objectData->kind;
      if (kind == 0x1a) {
        if (GetScriptVarValue(NULL,BASE_LEVEL) < 2) {
          kind = 0x1b;
        }
        else {
          sVar4 = GetScriptVarValue(NULL,FLAG_KIND);
          if (sVar4 == 0) {
#ifdef SKY_STORY
            sVar3 = 0x1c; /* one team base (see GetAdjustedGroundMap) */
#else
            sVar3 = GetScriptVarValue(NULL,BASE_KIND) + 0x1c;
#endif
          }
          else {
            sVar3 = sVar4 + 0x2b;
          }
          kind = (s16)sVar3;
        }
      }

#ifdef SKY_STORY
      if (kind >= SKY_OBJ_TOTEM_POLE_1)
          typeDataPtr = (struct GroundObjectTypeData *)&sSkyGroundObjectTypes[kind - SKY_OBJ_TOTEM_POLE_1];
      else
#endif
      typeDataPtr = &gGroundObjectTypes[kind];

      if (id < 0) {

          switch(kind)
          {
              case 0xD:
              case 0xE:
                   id = GroundObject_Find(kind);
                    break;

          }

        if (id < 0) {
            for(index = 0, parent = gGroundObjects; index < NUM_GROUND_OBJECTS; index = (s16)(index + 1), parent++)
            {
                if(parent->kind == -1)
                {
                  id = index;
                  break;
                }
            }

        }
        if (id < 0) {
                return -1;
        }
      }
      parent = &gGroundObjects[id];
      Log(0,"GroundObject Add id %3d  kind %3d[%3d]  type %3d  group %3d  sector %3d",id,kind,objectData->kind,typeDataPtr->unk0,group,sector);
      bVar12 = (parent->kind == -1);
      parent->id = id;
      parent->kind = kind;
      parent->group = group;
      parent->sector = sector;
      switch(typeDataPtr->unk0) {
          case 1:
          case 0xB:
              parent->flags = 0;
            break;
          case 0xA:
             parent->flags = 0x20000;
            break;
          case 0xC:
             parent->flags = 0x40000;
            break;
          case 0xF:
             parent->flags = 0x20C0000;
            break;
          case 0xE:
             parent->flags = 0x220C0000;
            break;
          case 0xD:
             parent->flags = 0x20010000;
            break;
          case 9:
             parent->flags = 5;
            break;
          case 3:
             parent->flags = 0x22000184;
            break;
          case 4:
          case 5:
             parent->flags = 0x184;
            break;
          case 6:
             parent->flags = 0x44;
            break;
          case 7:
             parent->flags = 0x84;
            break;
          case 0x8:
             parent->flags =  0x180;
            break;
          case 0x2:
             parent->flags = 0x20000C4;
            break;
          default:
             parent->flags = 0x2000185;
          break;
      }

      if (typeDataPtr->unk2  == '\0') {
          parent->unkC.x = objectData->width << 0xb;
          parent->unkC.y = objectData->height << 0xb;
      }
      else {
          parent->unkC.x = typeDataPtr->unk2 << 0xb;
          parent->unkC.y = typeDataPtr->unk3 << 0xb;
      }

      parent->unk14.x = parent->unkC.x / 2;
      parent->unk14.y = parent->unkC.y / 2;
      parent->direction1 = objectData->unk1;

      SetUnkInGroundEvent(&objectData->pos, &parent->unk20);

      if (bVar12) {
        parent->direction = parent->direction1;
        parent->unk124.x = parent->unk20.x - parent->unk14.x;
        parent->unk12C.x = parent->unk20.x + parent->unk14.x;
        parent->unk124.y = parent->unk20.y - parent->unk14.y;
        parent->unk12C.y = parent->unk20.y + parent->unk14.y;
        parent->unk134.x =  parent->unk134.y = 0;
      }
      GetCurrentDungeonBounds(&parent->unk28,&parent->unk30);
      if (bVar12) {
        parent->unk13E = 0x800;
        parent->directionRelated = 1;
        parent->unk140 = 0;
#ifdef SKY_STORY
        /* The Dimensional Hole keeps its sprite slot while the camera is away
         * (as the actors do): a sprite evicted for a newcomer only comes back
         * on a new animation. */
        if (parent->kind == SKY_OBJ_DIMENSION_HOLE)
            parent->flags |= 0x20000000;
        /* The Groudon statue is wide and low: EoS has the team in front of
         * it wherever they stand around it (m09a0605), so it sorts a row of
         * 64 px further back (and its scripts leave out EoS's over-the-front-
         * layer attribute, which would give it a higher OBJ priority). */
        if (parent->kind == SKY_OBJ_RUNE_STONE || parent->kind == SKY_OBJ_RUNE_STONE_STILL)
            parent->flags |= 0x20000;
#endif
        sub_80A75CC(&parent->unk144,id,parent->kind, parent->flags);
      }

      InitActionWithParams(&parent->action,&gGroundObjectCallbacks,parent,group,sector);

       // What an ugly way of coding that...
      SetPredefinedScript(&parent->action,1, (objectData->scripts[1] != NULL) ? objectData->scripts[1]
          : (SpriteHasPokemonSize_80A66A4(&parent->unk144)) ? gUnknown_8118350 : gUnknown_81182F4);
      SetPredefinedScript(&parent->action,2,(objectData->scripts[2] != NULL) ? objectData->scripts[2]
          : gFunctionScriptTable[INCOMPLETE_TALK].script);
      SetPredefinedScript(&parent->action,3,(objectData->scripts[3] != NULL) ? objectData->scripts[3]
          : gFunctionScriptTable[OBJECT_REPLY_NORMAL].script);

      if (objectData->scripts[0] != NULL) {
        SetPredefinedScript(&parent->action,0,objectData->scripts[0]);
        ExecutePredefinedScript(&parent->action,NULL,0,DEBUG_LOC_PTR(gGroundObjectFileName, 0x283, "GroundObject_Add"));
      }
      return id;
}

static void GroundObject_Delete(s32 index_)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];

    Log(0, "GroundObject Delete id %3d", index);
    sub_80A7658(&parent->unk144);
    InitAction2(&parent->action);
    parent->kind = -1;
}

void sub_80AC1B0(s32 index_, s32 flag)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];

    if (parent->kind != -1) {
        parent->flags |= flag;
        sub_80A6688(&parent->unk144, parent->flags);
    }
}

static void sub_80AC1F4(s32 index_, s32 flag)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];

    if (parent->kind != -1) {
        parent->flags &= (0x337fffff ^ flag);
        sub_80A6688(&parent->unk144, parent->flags);
    }
}

Action *GroundObject_GetAction(s32 index_)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];

    if (parent->kind != -1)
        return &parent->action;
    else
        return NULL;
}

bool8 GroundObject_GetScript(s32 index_, ScriptInfoSmall *scriptInfo, s32 a2_)
{
    s32 index = (s16)index_;
    s32 a2 = (s16)a2_;
    GroundObject *parent = &gGroundObjects[index];

    if(parent->kind != -1)
        return GetPredefinedScript(&parent->action, scriptInfo, a2);
    else
        return FALSE;
}

bool8 GroundObject_ExecuteScript(s32 index_, ActionUnkIds *a1, ScriptInfoSmall *script)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];

    Log(0, "GroundObject Execute %3d  ", index);

    if(parent->kind != -1)
    {
        GroundScript_ExecutePP(&parent->action, (ActionUnkIds *)a1, script, DEBUG_LOC_PTR(gGroundObjectFileName, 0x303, "GroundObject_ExecuteScript"));
        parent->directionRelated = 1;
        return 1;
    }
    else {
        return 0;
    }
}

bool8 GroundObjectsNotifyAll(s32 index_)
{
    s32 index = (s16)index_;
    s32 counter;
    GroundObject *parent = &gGroundObjects[0];
    bool8 flag = FALSE;

    for(counter = 0; counter < NUM_GROUND_OBJECTS; counter = (s16)(counter + 1), parent++)
    {
        if(parent->kind != -1)
            flag |= GroundScriptNotify(&parent->action, index);
    }

    return flag;
}

bool8 GroundObjectsCancelAll(void)
{
    s32 counter;
    GroundObject *parent = &gGroundObjects[0];
    bool8 flag = FALSE;

    for(counter = 0; counter < NUM_GROUND_OBJECTS; counter = (s16)(counter + 1), parent++)
    {
        if(parent->kind != -1)
            flag |= GroundScript_Cancel(&parent->action);
    }

    return flag;
}

static UNUSED s16 sub_80AC3C0(s32 index_)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];
    return parent->kind;
}

s16 GroundObject_GetFlags(s32 index_, s32 *flags)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];
    *flags = parent->flags;
    return parent->kind;
}

static UNUSED s16 sub_80AC408(s32 index_, PixelPos *a1)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];
    if(parent->kind == -1)
    {
        a1->x = 0;
        a1->y = 0;
    }
    else
    {
        *a1 = parent->unkC;
    }
    return parent->kind;
}

s16 sub_80AC448(s32 index_, PixelPos *pos)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];

    if(parent->kind == -1)
    {
        pos->x = 0;
        pos->y = 0;
    }
    else {
       pos->x = parent->unk124.x + parent->unk14.x;
       pos->y = parent->unk124.y + parent->unk14.y;
    }

    return parent->kind;
}

s16 sub_80AC49C(s32 index_, PixelPos *pos)
{
    s32 index = (s16)index_;
    GroundObject *parent = &gGroundObjects[index];

    TryMoveObjectRelative_80AC6AC(parent, pos);

    return parent->kind;
}

s32 sub_80AC4C8(s32 index, PixelPos *a0, PixelPos *a1)
{
    GroundObject *parent = &gGroundObjects[0];
    s32 counter;

    for(counter = 0; counter < NUM_GROUND_OBJECTS; counter = (s16)(counter + 1), parent++)
    {
        if(parent->kind != -1)
        {
            if(parent->flags & index)
            {
                if((parent->unk124.x < a1->x) && (parent->unk12C.x > a0->x))
                {
                     if((parent->unk124.y < a1->y) && (parent->unk12C.y > a0->y))
                        return counter;
                }
            }
        }
    }

    return -1;
}

s32 sub_80AC554(s32 flag, PixelPos *param_2,PixelPos *param_3)
{
  s32 i;
  GroundObject *parent;

  parent = &gGroundObjects[0];
  for(i = 0; i < NUM_GROUND_OBJECTS; i = (s16)(i + 1), parent++) {
    if ((parent->kind != -1))
    {
        if((parent->flags & flag)) {
            PixelPos pos = {(parent->unk124).x + (parent->unk14).x, (parent->unk124).y + (parent->unk14).y};
          if ((pos.x < param_3->x) && (((pos.x > param_2->x))))
              if(((pos.y < param_3->y)) && (pos.y > param_2->y)) {
                return i;
          }
        }
    }

  }
    return -1;
}

static s32 GetObjectCollision_80AC5F4(GroundObject *param_1, PixelPos *param_2, PixelPos *param_3)
{
    PixelPos local_28 = { param_2->x / 2048 , param_2->y / 2048 };
    PixelPos iVar1 = { (param_3->x - 1) / 2048, (param_3->y - 1) / 2048 };
    PixelPos local_20 = { (iVar1.x - local_28.x) + 1, (iVar1.y - local_28.y) + 1 };

    if (param_1->flags & 1) {
        if (CheckMapCollision_80A585C(&local_28,&local_20))
            return 1;
    }
    if (param_1->flags & 4) {
        if ((s16) GetLivesCollision_80A92A0(-1,4,param_2,param_3) >= 0)
            return 4;
    }
    return 0;
}

static s32 TryMoveObjectRelative_80AC6AC(GroundObject *param_1, PixelPos *param_2)
{
    PixelPos local_1c;
    PixelPos local_14;

    local_1c.x = param_2->x - (param_1->unk14).x;
    local_1c.y = param_2->y - (param_1->unk14).y;
    local_14.x = param_2->x + (param_1->unk14).x;
    local_14.y = param_2->y + (param_1->unk14).y;
    if ((((local_1c.x < param_1->unk28.x) || (local_14.x >= param_1->unk30.x)) ||
        (local_1c.y < param_1->unk28.y)) || (local_14.y >= param_1->unk30.y)) {
        return 1;
    }
    else {
        s32 ret = GetObjectCollision_80AC5F4(param_1,&local_1c,&local_14);
        if (ret == 0) {
            (param_1->unk124) = local_1c;
            param_1->unk12C = local_14;
            return 0;
        }
        return ret;
    }
}

static s32 TryMoveRelative_80AC720(GroundObject *param_1,PixelPos *param_2)
{
    s32 ret;
    bool8 bVar1;
    PixelPos iVar2;
    PixelPos uVar4;

    iVar2.x = (param_1->unk124).x + param_2->x;
    iVar2.y = (param_1->unk124).y + param_2->y;
    uVar4.x = param_1->unk12C.x + param_2->x;
    uVar4.y = param_1->unk12C.y + param_2->y;

    bVar1 = 0;


    if (iVar2.x < param_1->unk28.x) {
        iVar2.x = param_1->unk28.x;
        uVar4.x = param_1->unk28.x + param_1->unkC.x;
        bVar1 = 1;
    }
    else {
        if (uVar4.x >= param_1->unk30.x) {
            iVar2.x = param_1->unk30.x - param_1->unkC.x;
            uVar4.x = param_1->unk30.x;
            bVar1 = 1;
        }
    }

    if (iVar2.y < param_1->unk28.y) {
        iVar2.y = param_1->unk28.y;
        uVar4.y = param_1->unk28.y + param_1->unkC.y;
        bVar1 = 1;
    }
    else {
        if (uVar4.y >= param_1->unk30.y){
            iVar2.y = param_1->unk30.y - param_1->unkC.y;
            uVar4.y = param_1->unk30.y;
            bVar1 = 1;
        }
    }

    ret = GetObjectCollision_80AC5F4(param_1,&iVar2,&uVar4);
    if (ret == 0) {
        (param_1->unk124) = iVar2;
        param_1->unk12C = uVar4;
        if (!bVar1) {
            return 0;
        }
        else {
            return 1;
        }
    }
    return ret;
}

static s16 CallbackObjectGetIndex(void *ptr)
{
    struct GroundObject *groundObject = ptr;
    return groundObject->id;
}

static void CallbackObjectGetSize(void *objectPtr_, PixelPos *out)
{
    struct GroundObject *objectPtr = objectPtr_;
    *out = objectPtr->unkC;
}

static void CallbackObjectSetHitboxPos(void *objectPtr_, PixelPos *posOrNull)
{
    struct GroundObject *objectPtr = objectPtr_;

    if (posOrNull != NULL) {
        objectPtr->unk124.x = posOrNull->x - objectPtr->unk14.x;
        objectPtr->unk12C.x = posOrNull->x + objectPtr->unk14.x;
        objectPtr->unk124.y = posOrNull->y - objectPtr->unk14.y;
        objectPtr->unk12C.y = posOrNull->y + objectPtr->unk14.y;
    }
    else {
        objectPtr->unk124.x = objectPtr->unk20.x - objectPtr->unk14.x;
        objectPtr->unk12C.x = objectPtr->unk20.x + objectPtr->unk14.x;
        objectPtr->unk124.y = objectPtr->unk20.y - objectPtr->unk14.y;
        objectPtr->unk12C.y = objectPtr->unk20.y + objectPtr->unk14.y;
        objectPtr->unk134.x = objectPtr->unk134.y = 0;
        if (objectPtr->direction != objectPtr->direction1) {
            objectPtr->directionRelated = TRUE;
        }
        objectPtr->direction = objectPtr->direction1;
    }
}

static void CallbackObjectSetPositionBounds(void *objectPtr_, PixelPos *from, PixelPos *to)
{
    struct GroundObject *objectPtr = objectPtr_;

    objectPtr->unk28 = *from;
    objectPtr->unk30 = *to;
}

static void CallbackObjectGetHitboxCenter(void *objectPtr_, PixelPos *out)
{
    struct GroundObject *objectPtr = objectPtr_;

    out->x = objectPtr->unk124.x + objectPtr->unk14.x;
    out->y = objectPtr->unk124.y + objectPtr->unk14.y;
}

static s32 CallbackObjectMoveReal(void *objectPtr_, PixelPos *pos)
{
    struct GroundObject *objectPtr = objectPtr_;
    return TryMoveObjectRelative_80AC6AC(objectPtr, pos);
}

static void CallbackObjectGetPosHeightAndUnk(void *objectPtr_, u32 *height, u32 *unk)
{
    struct GroundObject *objectPtr = objectPtr_;

    *height = objectPtr->unk134.x;
    *unk= objectPtr->unk134.y;
}

static void CallbackObjectSetPosHeight(void *objectPtr_, u32 height)
{
    struct GroundObject *objectPtr = objectPtr_;
    objectPtr->unk134.x = height;

}

static void CallbackObjectGetDirection(void *objectPtr_, s8 *dir)
{
    struct GroundObject *objectPtr = objectPtr_;
    *dir = objectPtr->direction;

}

static void CallbackObjectSetDirection(void *livesPtr_, s32 direction)
{
    struct GroundObject *livesPtr = livesPtr_;
    s32 dir = (s8) direction;

    if (dir != -1) {
        livesPtr->direction = dir;
    }
}

static void CallbackObjectSetEventIndex(void *livesPtr_, u16 a1)
{
    struct GroundObject *livesPtr = livesPtr_;

    u32 r1;
    u16 f1 = a1 & 0xFF;

    if (f1 != 0)
    {
        r1 = gUnknown_81183A0[f1];
    }
    else
    {
         r1 = livesPtr->unk13E;
    }

    if(livesPtr->unk13E != (s16) r1)
    {
        livesPtr->unk13E = r1;
        livesPtr->directionRelated = 1;
    }
    else if((livesPtr->unk13E & 0x1000))
        livesPtr->directionRelated = 1;
}

static void CallbackObjectSetUnk_80AC998(void *objectPtr_, s32 a1_, s32 a2)
{
    struct GroundObject *livesPtr = objectPtr_;

    s32 a1Match = (s16) a1_;
    #ifndef NONMATCHING
    register s16 a1 asm("r2") = a1Match;
    #else
    s32 a1 = a1Match;
    #endif

    if (a1Match == 0) {
        a1 = 448;
    }

    livesPtr->unk140 = a1;
}

static bool8 CallbackObjectSpriteRelatedCheck_80AC9B8(void *objectPtr_)
{
    struct GroundObject *livesPtr = objectPtr_;

    if (livesPtr->directionRelated) {
        return TRUE;
    }
    else {
        return sub_80A66F8(&livesPtr->unk144);
    }
}

static bool8 CallbackObjectSpriteRelated_80AC9DC(void *objectPtr_)
{
    struct GroundObject *livesPtr = objectPtr_;

    if (livesPtr->unk140 != 0) {
        return TRUE;
    }
    else {
        return sub_80A671C(&livesPtr->unk144);
    }
}

static void CallbackObjectGetFlags(void *livesPtr_, u32 *flags)
{
    struct GroundObject *livesPtr = livesPtr_;

    *flags = livesPtr->flags;
}

static void CallbackObjectSetFlags(void *livesPtr_, u32 flags)
{
    struct GroundObject *livesPtr = livesPtr_;

    sub_80AC1B0(livesPtr->id, flags);
}

static void CallbackObjectClearFlags(void *livesPtr_, u32 flags)
{
    struct GroundObject *livesPtr = livesPtr_;

    sub_80AC1F4(livesPtr->id, flags);
}

static s32 CallbackObjectMoveRelative(void *livesPtr_, PixelPos *pos)
{
    struct GroundObject *livesPtr = livesPtr_;

    return TryMoveRelative_80AC720(livesPtr, pos);
}

void GroundObject_Action(void)
{
    GroundObject *objectPtr;
    s32 i;

    for (objectPtr = &gGroundObjects[0], i = 0; i < NUM_GROUND_OBJECTS; i = (s16)(i + 1), objectPtr++) {
        if (objectPtr->kind != -1) {
            s32 ret = HandleAction(&objectPtr->action, DEBUG_LOC_PTR(gGroundObjectFileName, 1549, "GroundObject_Action"));

            switch (ret) {
                case ESC_RET_04: {
                    GroundObject_Delete(i);
                    continue;
                }
                case ESC_RET_00: {
                    ExecutePredefinedScript(&objectPtr->action, NULL, 1, DEBUG_LOC_PTR(gGroundObjectFileName, 1559, "GroundObject_Action"));
                    break;
                }
            }

            if (objectPtr->directionRelated) {
                objectPtr->directionRelated = FALSE;
                sub_80A6EFC(&objectPtr->unk144, objectPtr->unk13E & 0x1F00, (s8)objectPtr->unk13E);
            }
        }
    }
}

void sub_80ACAD4(void)
{
    GroundObject *objectPtr;
    s32 i;
    // s16 memes
    s32 minus1;

    for (objectPtr = &gGroundObjects[0], i = 0, minus1 = -1; i < NUM_GROUND_OBJECTS; i = (s16)(i + 1), objectPtr++) {
        minus1 = (s16) minus1;
        if (objectPtr->kind != (s16) minus1) {
            PixelPos pos = {objectPtr->unk124.x + (objectPtr->unk14).x, objectPtr->unk124.y + (objectPtr->unk14).y};
            s32 num = objectPtr->unk134.x + objectPtr->unk134.y;
            if ((sub_80A66D4(&objectPtr->unk144))) {
                objectPtr->directionRelated = 0;
                sub_80A6EFC(&objectPtr->unk144,objectPtr->unk13E & 0x1F00,(s8)objectPtr->unk13E);
            }
            if (objectPtr->unk140 != 0) {
                sub_80A7040(&objectPtr->unk144,objectPtr->unk140,objectPtr->direction,0);
                objectPtr->unk140 = 0;
            }
            sub_80A7664(&objectPtr->unk144,&pos,num);
        }
    }
}
