#include "global.h"
#include "globaldata.h"
#include "code_809D148.h"
#include "structs/str_position.h"
#include "pixelpos_math.h"
#include "math.h"
#include "memory.h"
#include "other_random.h"
#include "ground_script.h"
#include "ground_lives.h"
#include "ground_effect.h"
#include "ground_object.h"
#include "ground_map.h"

struct unkStruct_20399E8
{
    u32 unk0;
    s32 unk4;
    u32 unk8;
    s32 unkC;
    s32 unk10;
    PixelPos unk14;
    PixelPos unk1C;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    PixelPos unk3C;
    u8 unk44;
};

static EWRAM_DATA struct unkStruct_20399E8 sUnknown_20399E8 = {0};
#ifdef SKY_STORY
/* TRUE after SkyCamera_SetView (EoS camera_SetMyself / SetMyPosition): the
 * scene placed the camera, so a player spawned later in the scene does not
 * take it back (GroundLives_Add). Cleared by the next map's camera reset and by
 * any camera follow command. */
static EWRAM_DATA bool8 sSkyCameraPinned = FALSE;

bool8 SkyCamera_IsPinned(void)
{
    return sSkyCameraPinned;
}
#endif

void sub_809D0AC(void)
{
    sub_809D0BC();
}

void nullsub_119(void)
{
}

static const PixelPos sPixelPosZero = {0, 0};

void sub_809D0BC(void)
{
#ifdef SKY_STORY
    sSkyCameraPinned = FALSE;
#endif
    sUnknown_20399E8.unk3C = sPixelPosZero;
    sUnknown_20399E8.unk44 = 0;
    sub_809D158(0, &sPixelPosZero);
    sUnknown_20399E8.unk8 = 0;
    sUnknown_20399E8.unkC = 0;
    sUnknown_20399E8.unk10 = 0;
    sUnknown_20399E8.unk4 = -1;
    sUnknown_20399E8.unk24 = 0;
    sUnknown_20399E8.unk28 = 0;
    sUnknown_20399E8.unk2C = 0;
    sUnknown_20399E8.unk30 = 0;
    sUnknown_20399E8.unk34 = 0;
    sUnknown_20399E8.unk38 = 0;
}

UNUSED static void sub_809D100(s32 r0)
{
    if (sUnknown_20399E8.unk24 != r0) {
        sUnknown_20399E8.unk24 = r0;
        sUnknown_20399E8.unk28 = 0;
        sUnknown_20399E8.unk2C = 0;
        sUnknown_20399E8.unk30 = 0;
        sUnknown_20399E8.unk34 = 0;
        sUnknown_20399E8.unk38 = 0;
    }
}

void sub_809D124(s32 r0, s32 r1, s32 r2)
{
    if (sUnknown_20399E8.unk24 != r0) {
        sUnknown_20399E8.unk24 = r0;
        sUnknown_20399E8.unk30 = 0;
        sUnknown_20399E8.unk34 = 0;
        sUnknown_20399E8.unk38 = 0;
    }
    sUnknown_20399E8.unk28 = r1;
    sUnknown_20399E8.unk2C = r2;
}

UNUSED static void sub_809D148(s32 r0)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 0;
}

void sub_809D158(s32 r0, const PixelPos *r1)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 0;
    sUnknown_20399E8.unk1C = *r1;
}

void sub_809D170(s32 r0, s32 r1)
{
#ifdef SKY_STORY
    sSkyCameraPinned = FALSE;
#endif
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 0;
    sUnknown_20399E8.unk4 = r1;
}

UNUSED static void sub_809D180(s32 r0, s32 r1)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 1;
    sUnknown_20399E8.unkC = r1;
}

void sub_809D190(s32 r0, PixelPos *r1, s32 r2)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 1;
    sUnknown_20399E8.unkC = r2;
    sUnknown_20399E8.unk14 = *r1;
}

void sub_809D1A8(s32 r0, s32 r1, s32 r2)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 1;
    sUnknown_20399E8.unkC = r2;
    sUnknown_20399E8.unk4 = r1;
}

UNUSED static void sub_809D1BC(s32 r0, s32 r1)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 2;
    sUnknown_20399E8.unk10 = r1;
}

void sub_809D1CC(s32 r0, PixelPos *r1, s32 r2)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 2;
    sUnknown_20399E8.unk10 = r2;
    sUnknown_20399E8.unk14 = *r1;
}

void sub_809D1E4(s32 r0, s32 r1, s32 r2)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 2;
    sUnknown_20399E8.unk10 = r2;
    sUnknown_20399E8.unk4 = r1;
}

UNUSED static void sub_809D1F8(s32 r0, s32 r1)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 3;
    sUnknown_20399E8.unkC = r1;
}

void sub_809D208(s32 r0, PixelPos *r1, s32 r2)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 3;
    sUnknown_20399E8.unkC = r2;
    sUnknown_20399E8.unk14 = *r1;
}

void sub_809D220(s32 r0, s32 r1, s32 r2)
{
    sUnknown_20399E8.unk0 = r0;
    sUnknown_20399E8.unk8 = 3;
    sUnknown_20399E8.unkC = r2;
    sUnknown_20399E8.unk4 = r1;
}

bool8 sub_809D234(void)
{
    return sUnknown_20399E8.unk8 != 0;
}

u8 sub_809D248(PixelPos *r0)
{
    *r0 = sUnknown_20399E8.unk3C;
    return sUnknown_20399E8.unk44;
}

void sub_809D25C(void)
{
    s32 r2, r1, r3;
    PixelPos sp4;
    PixelPos spC;
    PixelPos sp14;
    PixelPos sp1C;
    u16 val;
    // For some reason I have to compare with 0xFFFF instead of -1. Maybe it has to do with return value of the functions?
    switch (sUnknown_20399E8.unk0)
    {
    case 1:
        val = sub_80A8FD8((s16) sUnknown_20399E8.unk4, &sUnknown_20399E8.unk1C);
        if (val == (u16) -1)
            sUnknown_20399E8.unk0 = 0;
        break;
    case 2:
        val = sub_80AC448((s16) sUnknown_20399E8.unk4, &sUnknown_20399E8.unk1C);
        if (val == (u16) -1)
            sUnknown_20399E8.unk0 = 0;
        break;
    case 3:
        val = sub_80AD360((s16) sUnknown_20399E8.unk4, &sUnknown_20399E8.unk1C);
        if (val == (u16) -1)
            sUnknown_20399E8.unk0 = 0;
        break;
    }

    switch (sUnknown_20399E8.unk8)
    {
    case 1:
        sp4.x = sUnknown_20399E8.unk1C.x - sUnknown_20399E8.unk14.x;
        sp4.y = sUnknown_20399E8.unk1C.y - sUnknown_20399E8.unk14.y;
        ClampPixelPos(&sp4, sUnknown_20399E8.unkC);
        if (sp4.x == 0 && sp4.y == 0)
        {
            sUnknown_20399E8.unk8 = 0;
        }
        else
        {
            sUnknown_20399E8.unk14.x += sp4.x;
            sUnknown_20399E8.unk14.y += sp4.y;
        }
        break;
    case 3:
        r2 = (sUnknown_20399E8.unk1C.x - sUnknown_20399E8.unk14.x) / 256;
        r1 = (sUnknown_20399E8.unk1C.y - sUnknown_20399E8.unk14.y) / 256;
        sUnknown_20399E8.unk10 = (F248ToInt(FP24_8_Hypot(IntToF248(r2), IntToF248(r1))) << 8) / sUnknown_20399E8.unkC;
        if (sUnknown_20399E8.unk10 <= 0)
            sUnknown_20399E8.unk10 = 1;
        sUnknown_20399E8.unk8 = 2;
    // Breakthrough
    case 2:
        InterpolatePixelPos(&spC, &sUnknown_20399E8.unk14, &sUnknown_20399E8.unk1C, sUnknown_20399E8.unk10, 1);
        sUnknown_20399E8.unk14 = spC;
        if (--sUnknown_20399E8.unk10 <= 0)
            sUnknown_20399E8.unk8 = 0;
        break;
    default:
        sUnknown_20399E8.unk14 = sUnknown_20399E8.unk1C;
        break;
    }

    switch (sUnknown_20399E8.unk24)
    {
    default:
        sUnknown_20399E8.unk34 = 0;
        sUnknown_20399E8.unk38 = 0;
        break;
    case 1:
        if (--sUnknown_20399E8.unk30 <= 0)
        {
            sUnknown_20399E8.unk30 = 4;
            sUnknown_20399E8.unk34 = OtherRandRange(-2, 2) << 0xA;
            sUnknown_20399E8.unk38 = OtherRandRange(-2, 2) << 0xA;
        }
        break;
    case 2:
        if (--sUnknown_20399E8.unk30 <= 0)
        {
            sUnknown_20399E8.unk30 = sUnknown_20399E8.unk2C;
            sUnknown_20399E8.unk34 = (OtherRandRange(-2, 2) * sUnknown_20399E8.unk28) << 0x8;
            sUnknown_20399E8.unk38 = (OtherRandRange(-2, 2) * sUnknown_20399E8.unk28) << 0x8;
        }
        break;
    }

    if (sub_80A579C(&sp14, &sp1C))
    {
        r2 = sUnknown_20399E8.unk14.x + sUnknown_20399E8.unk34 - 0x80;
        r3 = sUnknown_20399E8.unk14.y + sUnknown_20399E8.unk38 - 2944;

        if (r2 < sp14.x)
            r2 = sp14.x;
        if (r2 >= sp1C.x)
            r2 = sp1C.x - 1;

        if (r3 < sp14.y)
            r3 = sp14.y;
        if (r3 >= sp1C.y)
            r3 = sp1C.y - 1;

        sUnknown_20399E8.unk3C.x = (r2 - 30976) / 256;
        sUnknown_20399E8.unk3C.y = (r3 - 20480) / 256;
        sUnknown_20399E8.unk44 = 1;
    }
}

void nullsub_120(void)
{}

#ifdef SKY_STORY
/* Explorers of Sky demake: move the (fixed) camera by (dx, dy) pixels at
 * speed/256 pixels a frame, without waiting (EoS MovePositionOffset on the
 * camera performer). */
void SkyCamera_MoveBy(s32 dx, s32 dy, s32 speed)
{
    /* A move given while one is under way adds to it (a diagonal move is a
     * SKY_CAMERA_MOVE and a SKY_CAMERA_MOVE_X in a row). */
    PixelPos from = sUnknown_20399E8.unk8 == 1 ? sUnknown_20399E8.unk1C : sUnknown_20399E8.unk14;

    sUnknown_20399E8.unk0 = 0;
    sUnknown_20399E8.unk1C.x = from.x + dx * 256;
    sUnknown_20399E8.unk1C.y = from.y + dy * 256;
    sUnknown_20399E8.unkC = speed;
    sUnknown_20399E8.unk8 = 1;
}

/* Put the (fixed) camera's view top-left at map pixel (x, y) at once
 * (sub_809D25C turns the camera position into the view's top-left). */
void SkyCamera_SetView(s32 x, s32 y)
{
    PixelPos pos;

    pos.x = x * 256 + 30976 + 0x80;
    pos.y = y * 256 + 20480 + 2944;
    sub_809D158(0, &pos);
    sUnknown_20399E8.unk14 = pos;
    sSkyCameraPinned = TRUE;
}

/* As SkyCamera_SetView, but get there at speed/256 pixels a frame. */
void SkyCamera_PanTo(s32 x, s32 y, s32 speed)
{
    sUnknown_20399E8.unk0 = 0;
    sUnknown_20399E8.unk1C.x = x * 256 + 30976 + 0x80;
    sUnknown_20399E8.unk1C.y = y * 256 + 20480 + 2944;
    sUnknown_20399E8.unkC = speed;
    sUnknown_20399E8.unk8 = 1;
    sSkyCameraPinned = TRUE;
}
#endif
