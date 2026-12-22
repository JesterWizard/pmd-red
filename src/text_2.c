#include "global.h"
#include "graphics_memory.h"
#include "cpu.h"
#include "decompress_at.h"
#include "text_1.h"
#include "text_2.h"
#include "custom_graphics.h"
#include "dungeon_vram.h"
#include "pmd2_font.h"
#include "runtime.h"
#include "ui_style.h"

static void AddUnderScoreHighlightInternal(Window *windows, u32 windowId, s32 x, s32 y, s32 width, u32 color);
static void DisplayMonPortrait(Window *windows, u16 dst[32][32], s32 winID, const u8 *compressedData, u32 palNum);
static void DisplayMonPortraitFlipped(Window *windows, s32 winID, const u8 *compressedData, s32 palNum);
static u32 FlipPixelsHorizontally(u32 gfx);
static s32 HexDigitValue(u8 chr);
static void nullsub_129(u32 windowId, s32 x, s32 y, s32 width, u32 color);
static void sub_8007AA4(Window *windows, u32 windowId, s32 x, s32 y, s32 a4, u32 color);
static void sub_8007BA8(Window *windows, u32 windowId, s32 x, s32 y, s32 a4, s32 color);
static void sub_8007D00(Window *windows, u32 windowId, s32 x, s32 y, s32 a4, s32 color);
static void WriteGFXToWindow(Window *windows, u16 dst[32][32], u32 winID, s32 x, s32 y, s32 w, s32 h, u32 *src, u32 palNum);
static void sub_8008030(Window *a0, u16 a1[32][32], u32 a2, s32 a3, s32 a4, s32 a5, s32 a6, u32 *a7, u32 a8);
static void sub_8008334(u32 *r7, u32 *r12);
static void sub_80084A4(Window *a0, u16 a1[32][32], u32 a2, s32 a3, s32 a4, s32 a5, s32 a6, u32 a8);
static void sub_8008818(Window *windows, s32 windowId, s32 a2, s32 a3, s32 a4, s32 a5);
static bool8 xxx_update_bg_vram(Window *windows);

// TODO: Find these funcs in blue. DTCM funcs

// In NDS, this func is copied to 01FF9F34
u32 DrawCharOnWindow(s32 x, s32 y, u32 chr, u32 color, u32 windowId)
{
    return DrawCharOnWindowInternal(gWindows, x, y, chr, color, windowId);
}

UNUSED static bool8 sub_8007464(void)
{
    return FALSE;
}

// In NDS, this func is copied to 01FF994C
u32 DrawCharOnWindowInternal(Window *windows, s32 x, s32 y, u32 chr, u32 color, u32 windowId)
{
    u32 *r3;
    const unkShiftData *shiftData;
    const unkChar *sp0;
    const u16 *local_44;
    const u16 *sp8;
    const u16 *local_3c;
    s32 i;
    s32 xDiv8, yDiv8;
    Window *window = &windows[windowId];
    s32 sp18 = gUnknown_80B853C[color & 0xF];
    u8 var_2C;
    u32 r4;
    u32 r2;

    /* Custom coin: merge into window tiles; empty = BG transparent. */
    if (IsCustomPokeCoinChar(chr)) {
        if (chr == POKE_COIN_CHR_RIGHT)
            return 0;

            /* Dungeon: custom poke_coin.4bpp OBJ (floor ITEM_POKE palette).
             * Town: BG window blit as before. */
            if (gUnknown_203B40C) {
                s32 oyAlign;
                s32 blitX;

                if (window->isWinType0)
                    oyAlign = POKE_COIN_OY_DIALOGUE;
                else
                    oyAlign = POKE_COIN_OY_DUNGEON_ALIGN;

                RegisterPokeCoinObjSprite(windowId, x, y + oyAlign + POKE_COIN_ART_TOP);
                blitX = (x + 7) & ~7;
                return (blitX - x) + POKE_COIN_ART_WIDTH + gCharacterSpacing;
            }

            {
            /* Ceil X to the next tile — the 16×16 write must not cover digits
             * (coin palette bank would glitch them). Art is left-aligned in the
             * .4bpp so the coin starts at blitX. Vertical: per-UI oy align. */
            s32 blitX = (x + 7) & ~7;
            s32 blitY = y & ~7;
            s32 ox = POKE_COIN_OX_TOWN;
            s32 oyAlign;
            s32 oy;
            u32 baseTiles[32];
            const u32 *coinTiles;
            Window *win = window;
            s32 tileX, tileY, ty, tx, row;
            bool8 haveBase = FALSE;
            bool8 preserveBevel;
            bool8 keepBaseText;

            if (win->isWinType0)
                oyAlign = POKE_COIN_OY_DIALOGUE;
            else
                oyAlign = POKE_COIN_OY_MENU;
            oy = (y & 7) + oyAlign;
            /* y on a tile boundary would push the art's top row out of the
             * 16×16 block; sit 1px lower instead of clipping it. */
            if (POKE_COIN_ART_TOP + oy < 0)
                oy = -POKE_COIN_ART_TOP;

            /* Dialogue line-2+: floor-snapped blitY sits in the line above
             * (11px glyphs from y=4 reach into tile row 1). Shift the 16×16
             * down one tile and compensate oy so we never wipe "Persian".
             * Skip the shift when oy-8 would clip most of the coin art. */
            if (win->isWinType0 && blitY > 0 && (y & 7) != 0) {
                s32 newOy = oy - 8;
                s32 visTop = 3 + newOy;
                s32 visBot = 12 + newOy;

                if (visTop < 0)
                    visTop = 0;
                if (visBot > 15)
                    visBot = 15;
                if (visBot - visTop >= 5
#ifdef SKY_STORY
                 /* EoS's 13 px lines: the block where it is holds the whole
                  * coin, and the shift would cut its top off (line 3). */
                 && (oyAlign + (y & 7) + POKE_COIN_ART_TOP + POKE_COIN_ART_HEIGHT > POKE_COIN_SIZE
                     || !UiStyleIsSky())
#endif
                ) {
                    blitY += 8;
                    oy = newOy;
                }
            }

            /* Bevel only on the dialogue's first tile row. keepBaseText only when
             * the blit can still share tiles with speaker-name glyphs (line 1). */
            preserveBevel = (win->isWinType0 && blitY == 0);
            keepBaseText = (win->isWinType0 && blitY == 0);

            tileX = blitX / 8;
            tileY = blitY / 8;
            if (tileX >= 0 && tileY >= 0
                && tileX + 1 < win->width && tileY + 1 < win->totalHeight) {
                u32 *dst = baseTiles;
                for (ty = 0; ty < 2; ty++) {
                    for (tx = 0; tx < 2; tx++) {
                        u32 *gfx = &win->winGFX[(win->width * (tileY + ty) + (tileX + tx)) * 8];
                        for (row = 0; row < 8; row++)
                            *dst++ = gfx[row];
                    }
                }
                haveBase = TRUE;
            }

            coinTiles = BuildPokeCoinBlit(haveBase ? baseTiles : NULL, ox, oy,
                                          preserveBevel, keepBaseText);
            if (coinTiles != NULL) {
                u32 palBank = GetPokeCoinPalBank();

                /* Line-1 may share bevel tiles with yellow text — stay on font
                 * bank so those indices stay valid. */
                if (keepBaseText)
                    palBank = FONT_BANK;

                ApplyPokeCoinPaletteForDraw();
                WriteGFXToBG0Window(windowId, blitX, blitY, POKE_COIN_SIZE, POKE_COIN_SIZE,
                                    (u32 *)coinTiles, palBank);
                gUnknown_20274A5 = TRUE;
                /* Advance by visible art, not the full 16×16 pad on the right. */
                return (blitX - x) + POKE_COIN_ART_WIDTH + gCharacterSpacing;
            }
            }
    }

    if (gCurrentCharmap == 1) {
        if (chr == 0x70 || chr == 0x6A || chr == 0x71 || chr == 0x79 || chr == 0x67)
            y += 2;
        else if (chr == 0x8199)
            y -= 2;
    }
#ifdef SKY_STORY
    /* The PMD2 font has no accented letters, so é ("Pokémon") is Red's
     * glyph, whose letter sits 1 px lower than the PMD2 lowercase: it hung
     * below the line and lost its bottom row in one-line windows. */
    if (gCurrentCharmap == 0 && chr >= 0xE0 && chr <= 0xFF && y > 0 && gRuntimeConfig.pmd2_font)
        y -= 1;
#endif

    sp0 = GetCharacter(chr);
    local_44 = sp0->unk0;
    ASM_MATCH_TRICK(local_3c); // stack doesn't match without it
    local_3c = sp0->unk0;
    sp8 = sp0->unk0 - 3;

    if (gDrawTextShadow != 0) {
        var_2C = (sp0->unkA & 2) != 0;
    }
    else {
        var_2C = 0;
    }

    if (sp0->unkA & 1) {
        r3 = window->winGFX + ((((y / 8) * window->width) + (x / 8)) * 8);
        r3 += y % 8;
        shiftData = &gCharMasksOffsets[x % 8];
        xDiv8 = x / 8;
        yDiv8 = y / 8;

        if (yDiv8 < window->totalHeight) {
            for (i = 0; i < gCharHeight[gCurrentCharmap]; i++) {
                r2 = (local_44[1] << 0x10) | (local_44[0]);
                if (r2 != 0) {
                    if (xDiv8 < window->width) {
                        *r3 |= (shiftData->bytesA & r2) << shiftData->shift_left;
                        if (window->unk3C > r3)
                            window->unk3C = r3;
                        if (window->unk40 < r3)
                            window->unk40 = r3;
                    }
                    if (xDiv8 < window->width - 1) {
                        r3 += 8;
                        r2 &= shiftData->bytesB;
                        *r3 |= (r2) >> shiftData->shift_right;
                        if (window->unk40 < r3)
                            window->unk40 = r3;
                        r3 -= 8;
                    }
                }

                r2 = local_44[2];
                if (r2 != 0) {
                    if (xDiv8 < window->width - 1) {
                        r3 += 8;
                        *r3 |= (r2 & shiftData->bytesA) << shiftData->shift_left;
                        if (window->unk40 < r3)
                            window->unk40 = r3;
                        r3 -= 8;
                    }
                    if (xDiv8 < window->width - 2) {
                        r3 += 16;
                        *r3 |= (r2 & shiftData->bytesB) >> shiftData->shift_right;
                        if (window->unk40 < r3)
                            window->unk40 = r3;
                        r3 -= 16;
                    }
                }

                local_44 += 3;
                r3++;
                y++;
                if (y % 8 == 0) {
                    r3 += window->unk20;
                    yDiv8++;
                    if (yDiv8 >= window->totalHeight)
                        break;
                }
            }
        }
    }
    else {
        bool8 notFirstIteration = FALSE;
        u32 r1;

        r3 = window->winGFX + ((((y / 8) * window->width) + (x / 8)) * 8);
        r3 += y - (y / 8 * 8);
        shiftData = &gCharMasksOffsets[x - ((x / 8) * 8)];
        xDiv8 = x / 8;
        yDiv8 = y / 8;

        if (yDiv8 < window->totalHeight) {
            for (i = 0; i < gCharHeight[gCurrentCharmap]; i++) {
                r4 = (local_44[1] << 0x10) | (local_44[0]);
                r2 = (0x11111111 & r4) + (sp18 & r4);

                if (var_2C != 0) {
                    r1 = ((local_3c[1] << 0x10) | local_3c[0]) << 4;
                    r1 |= r4; // This doesn't really do anything since r4 bits are cleared, but it's needed to match.
                    r1 &= ~(r4);
                    r1 &= gTextShadowMask;
                    r2 |= (r1);
                    if (notFirstIteration) {
                        r1 = (((sp8[1] << 0x10) | sp8[0]) << 4) ^ r4;
                        r1 &= ~(r4);
                        r2 |= (r1 & gTextShadowMask);
                    }
                }

                if (r2 != 0) {
                    if (xDiv8 < window->width) {
                        *r3 |= (r2 & shiftData->bytesA) << shiftData->shift_left;
                        if (window->unk3C > r3)
                            window->unk3C = r3;
                        if (window->unk40 < r3)
                            window->unk40 = r3;
                    }
                    if (xDiv8 < window->width - 1) {
                        r3 += 8;
                        *r3 |= (r2 & shiftData->bytesB) >> shiftData->shift_right;
                        if (window->unk40 < r3)
                            window->unk40 = r3;
                        r3 -= 8;
                    }
                }

                r4 = local_44[2];
                r2 = (0x11111111 & r4) + (sp18 & r4);
                if (var_2C != 0) {
                    r1 = (local_3c[2] << 4) | ((local_3c[1] >> 0xC) & 0xF);
                    r1 |= r4; // This doesn't really do anything since r4 bits are cleared, but it's needed to match.
                    r1 &= ~(r4);
                    r1 &= gTextShadowMask;
                    r2 |= r1;
                    if (notFirstIteration) {
                        r1 = ((sp8[2] << 4) | ((sp8[1] >> 0xC) & 0xF)) ^ r4;
                        r1 &= ~(r4);
                        r1 &= gTextShadowMask;
                        r2 |= (r1);
                    }
                }

                if (r2 != 0) {
                    if (xDiv8 < window->width - 1) {
                        r3 += 8;
                        *r3 |= (r2 & shiftData->bytesA) << shiftData->shift_left;
                        if (window->unk40 < r3)
                            window->unk40 = r3;
                        r3 -= 8;
                    }
                    if (xDiv8 < window->width - 2) {
                        r3 += 16;
                        *r3 |= (r2 & shiftData->bytesB) >> shiftData->shift_right;
                        if (window->unk40 < r3)
                            window->unk40 = r3;
                        r3 -= 16;
                    }
                }

                notFirstIteration = TRUE;
                local_44 += 3;
                sp8 += 3;
                local_3c += 3;
                r3++;
                y++;
                if (y % 8 == 0) {
                    r3 += window->unk20;
                    yDiv8++;
                    if (yDiv8 >= window->totalHeight)
                        break;
                }
            }
        }
    }

    return sp0->width + gCharacterSpacing;
}

// Copied to 01ff98f8 in NDS
void AddDoubleUnderScoreHighlight(u32 windowId, s32 x, s32 y, s32 width, u32 color)
{
    AddUnderScoreHighlight(windowId, x, y, width, color);
    AddUnderScoreHighlight(windowId, x, y + 1, width, gTextShadowMask & 0xF);
}

UNUSED static void sub_80078E8(u32 a0, s32 x, s32 y, s32 a3, u32 color)
{
    nullsub_129(a0, x, y, a3, color);
    nullsub_129(a0, x, y + 1, a3, gTextShadowMask & 0xF);
}

void AddUnderScoreHighlight(u32 windowId, s32 x, s32 y, s32 width, u32 color)
{
    AddUnderScoreHighlightInternal(gWindows, windowId, x, y, width, color);
}

static void nullsub_129(u32 windowId, s32 x, s32 y, s32 width, u32 color)
{
}

static void AddUnderScoreHighlightInternal(Window *windows, u32 windowId, s32 x, s32 y, s32 width, u32 color)
{
    u32 uVar4;
    u32 *dest;
    s32 r4;
    const unkShiftData *shiftData;
    Window *window;
    s32 r6;
    u32 r9;

    window = &windows[windowId];
    r9 = gUnknown_80B853C[color & 0xF];

    r4 = y / 8;

    dest = window->winGFX + (((window->width * r4) + (x / 8)) * 8);
    dest += (r4 * -8) + y;
    r6 = x / 8;

    if (y / 8 >= window->totalHeight) {
        return;
    }
    else {
        const u32 unkBits[] = {0, 0xF, 0xFF, 0xFFF, 0xFFFF, 0xFFFFF, 0xFFFFFF, 0xFFFFFFF, 0xFFFFFFFF};

        for (; width > 0; width -= 8) {
            s32 currWidth = width;
            if (currWidth > 7)
                currWidth = 8;

            shiftData = &gCharMasksOffsets[x + (x / 8 * -8)];

            uVar4 = unkBits[currWidth];
            uVar4 = (uVar4 & 0x11111111) + (uVar4 & r9);

            if (uVar4 != 0) {
                if (r6 < window->width) {
                    dest[0] |= (shiftData->bytesA & uVar4) << shiftData->shift_left;

                    if (window->unk3C > dest)
                        window->unk3C = dest;
                    if (window->unk40 < dest)
                        window->unk40 = dest;
                }

                if (r6 < window->width - 1) {
                    dest += 8;
                    dest[0] |= (uVar4 & shiftData->bytesB) >> shiftData->shift_right;

                    if (window->unk40 < dest)
                        window->unk40 = dest;
                    dest -= 8;
                }
            }

            r6++;
            dest += 8;
        }
    }
}

void sub_8007A78(u32 a0, s32 x, s32 y, s32 a3, u32 color)
{
    sub_8007AA4(gWindows, a0, x, y, a3, color);
}

UNUSED static void nullsub_157(void)
{
}

static void sub_8007AA4(Window *windows, u32 windowId, s32 x, s32 y, s32 a4, u32 color)
{
    Window *window = &windows[windowId];
    u32 ip = gUnknown_80B853C[color & 0xF] + 0x11111111;
    const u32 unkBits[] = {0xF, 0xF0, 0xF00, 0xF000, 0xF0000, 0xF00000, 0xF000000, 0xF0000000};
    s32 r3 = y / 8;
    u32 *dest = window->winGFX + ((window->width * r3 + x / 8) * 8);
    s32 r2 = x / 8;

    dest += r3 * -8 + y;
    ip &= unkBits[x & 7];

    if (r2 < window->width) {
        // This goto looks like a fakematch, but I couldn't get it to work otherwise.
        goto LOOP_MIDDLE;
        while (TRUE) {
            y++;
            dest++;
            if ((y % 8) == 0)
                dest += window->unk20;
            a4--;

        LOOP_MIDDLE:
            if (a4 <= 0)
                return;
            if (r3 >= window->totalHeight)
                return;

            dest[0] |= ip;

            if (window->unk3C > dest)
                window->unk3C = dest;
            if (window->unk40 < dest)
                window->unk40 = dest;
        }
    }
}

void sub_8007B7C(u32 a0, s32 x, s32 y, s32 a3, u32 color)
{
    sub_8007BA8(gWindows, a0, x, y, a3, color);
}

UNUSED static void nullsub_158(void)
{
}

static void sub_8007BA8(Window *windows, u32 windowId, s32 x, s32 y, s32 a4, s32 color)
{
    u32 *dst;
    s32 i;
    s32 xDiv8, yDiv8;
    s32 j, k;

    Window *window = &windows[windowId];
    yDiv8 = y / 8;
    if (yDiv8 >= window->totalHeight)
        return;

    dst = window->winGFX + (((yDiv8 * window->width) + x / 8) * 8);
    dst += y - (yDiv8 * 8);

    for (i = 0; i < color; i++) {
        u32 *loopDst = dst;
        xDiv8 = x / 8;

        for (j = 0; j < a4; j += 8) {
            if (xDiv8 < window->width) {
                u32 andBits = 0xF0000000;
                u32 orBits = 0xE0000000;
                u32 bits = 0;
                u32 var = *loopDst;

                for (k = 0; k < 8; k++) {
                    if (!(var & andBits))
                        bits |= orBits;

                    andBits >>= 4;
                    orBits >>= 4;
                }

                *loopDst |= bits;
                if (window->unk3C > loopDst)
                    window->unk3C = loopDst;
                if (window->unk40 < loopDst)
                    window->unk40 = loopDst;

                xDiv8++;
                loopDst += 8;
            }
            else {
                break;
            }
        }

        y++;
        dst++;
        if ((y % 8) == 0) {
            dst += window->unk20;
            yDiv8++;
            if (yDiv8 >= window->totalHeight)
                return;
        }
    }
}

UNUSED static void sub_8007CD4(u32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    sub_8007D00(gWindows, a0, a1, a2, a3, a4);
}

UNUSED static void nullsub_159(void)
{
}

// Very similar to sub_8007BA8. It clears bits instead of setting them.
static void sub_8007D00(Window *windows, u32 windowId, s32 x, s32 y, s32 a4, s32 color)
{
    u32 *dst;
    s32 i;
    s32 xDiv8, yDiv8;
    s32 j, k;

    Window *window = &windows[windowId];
    yDiv8 = y / 8;
    if (yDiv8 >= window->totalHeight)
        return;

    dst = window->winGFX + (((yDiv8 * window->width) + x / 8) * 8);
    dst += y - (yDiv8 * 8);

    for (i = 0; i < color; i++) {
        u32 *loopDst = dst;
        xDiv8 = x / 8;

        for (j = 0; j < a4; j += 8) {
            if (xDiv8 < window->width) {
                u32 andBits = 0xF0000000;
                u32 equalBits = 0xE0000000;
                u32 bits = 0;
                u32 var = *loopDst;

                for (k = 0; k < 8; k++) {
                    if ((var & andBits) == equalBits)
                        bits |= andBits;

                    andBits >>= 4;
                    equalBits >>= 4;
                }

                *loopDst &= ~(bits);
                if (window->unk3C > loopDst)
                    window->unk3C = loopDst;
                if (window->unk40 < loopDst)
                    window->unk40 = loopDst;

                xDiv8++;
                loopDst += 8;
            }
            else {
                break;
            }
        }

        y++;
        dst++;
        if ((y % 8) == 0) {
            dst += window->unk20;
            yDiv8++;
            if (yDiv8 >= window->totalHeight)
                return;
        }
    }
}

void WriteGFXToBG0Window(u32 winID, u32 x, u32 y, u32 w, u32 h, u32* srcGFX, u32 palNum)
{
    WriteGFXToWindow(gWindows, gBgTilemaps[0], winID, x, y, w, h, srcGFX, palNum);
}

UNUSED static void nullsub_160(void)
{
}

// srcGFX: Each u32 is 8 packed pixels, 4 bits per pixel.
static void WriteGFXToWindow(Window *windows, u16 dst[32][32], u32 winID, s32 x, s32 y, s32 w, s32 h, u32* srcGFX, u32 palNum)
{
    s32 iterY;
    s32 iterX;
    s32 baseNum;
    u32 *dstGFX;
    s32 curX;
    u32 *curDstGFX;

    Window *win = &windows[winID];

    x /= 8; // pixelX to tileX
    y /= 8; // pixelY to tileY
    w /= 8; // pixelW to tileW
    h /= 8; // pixelH to tileH
    palNum <<= 12; // Pal shift

    if (y >= win->totalHeight)
        return;

    baseNum = (win->width * y) + x;
    dstGFX = &win->winGFX[baseNum * 8];

    for (iterY = 0; iterY < h; iterY++) {
        curX = x;
        curDstGFX = dstGFX;

        for (iterX = 0; iterX < w; iterX++) {
            if (curX < win->width) {
                if (win->unk3C > curDstGFX)
                    win->unk3C = curDstGFX;

                *(curDstGFX++) = *(srcGFX++);
                *(curDstGFX++) = *(srcGFX++);
                *(curDstGFX++) = *(srcGFX++);
                *(curDstGFX++) = *(srcGFX++);
                *(curDstGFX++) = *(srcGFX++);
                *(curDstGFX++) = *(srcGFX++);
                *(curDstGFX++) = *(srcGFX++);
                *(curDstGFX++) = *srcGFX;

                if (win->unk40 < curDstGFX)
                    win->unk40 = curDstGFX;

                srcGFX++;
                dst[win->y + y][win->x + curX] &= 0xFFF;
                dst[win->y + y][win->x + curX] |= palNum;
            }
            else {
                curDstGFX += 8;
                srcGFX += 8;
            }

            curX++;
        }

        y++;
        dstGFX += win->unk20;
        dstGFX += 8;

        if (y >= win->totalHeight)
            break;
    }
}

// Flips all 8 pixels (4bpp)
static u32 FlipPixelsHorizontally(u32 gfx)
{
    u32 ret;

    ret =  (gfx >> 28) & 0x0000000F;
    ret |= (gfx >> 20) & 0x000000F0;
    ret |= (gfx >> 12) & 0x00000F00;
    ret |= (gfx >> 04) & 0x0000F000;
    ret |= (gfx << 04) & 0x000F0000;
    ret |= (gfx << 12) & 0x00F00000;
    ret |= (gfx << 20) & 0x0F000000;
    ret |= (gfx << 28) & 0xF0000000;

    return ret;
}

UNUSED static void sub_8007FEC(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 *a5, u32 a6)
{
    sub_8008030(gWindows, gBgTilemaps[0], a0, a1, a2, a3, a4, a5, a6);
}

UNUSED static void nullsub_161(void)
{
}

// Similar to WriteGFXToWindow
static void sub_8008030(Window *a0, u16 a1[32][32], u32 a2, s32 a3, s32 a4, s32 a5, s32 a6, u32 *a7, u32 a8)
{
    s32 i, j;
    Window *window = &a0[a2];

    a3 /= 8;
    a4 /= 8;
    a5 /= 8;
    a6 /= 8;
    a8 <<= 12; // Pal shift

    if (a4 < window->totalHeight) {
        u32 *unk18Ptr = &window->winGFX[((window->width * a4) + (a3 + a5)) * 8];
        for (i = 0; i < a6; i++) {
            s32 xMaybe = a3 + a5;
            u32 *loopUnk18Ptr = unk18Ptr;
            for (j = 0; j < a5; j++) {
                xMaybe--;
                loopUnk18Ptr -= 8;
                if (xMaybe < window->width) {
                    if (window->unk3C > loopUnk18Ptr) {
                        window->unk3C = loopUnk18Ptr;
                    }
                    loopUnk18Ptr[0] = FlipPixelsHorizontally(*(a7++));
                    loopUnk18Ptr[1] = FlipPixelsHorizontally(*(a7++));
                    loopUnk18Ptr[2] = FlipPixelsHorizontally(*(a7++));
                    loopUnk18Ptr[3] = FlipPixelsHorizontally(*(a7++));
                    loopUnk18Ptr[4] = FlipPixelsHorizontally(*(a7++));
                    loopUnk18Ptr[5] = FlipPixelsHorizontally(*(a7++));
                    loopUnk18Ptr[6] = FlipPixelsHorizontally(*(a7++));
                    loopUnk18Ptr[7] = FlipPixelsHorizontally(*(a7++));
                    if (window->unk40 < loopUnk18Ptr + 8) {
                        window->unk40 = loopUnk18Ptr + 8;
                    }
                    a1[window->y + a4][window->x + xMaybe] &= 0xFFF;
                    a1[window->y + a4][window->x + xMaybe] |= a8;
                }
                else {
                    a7 += 8;
                }
            }
            a4++;
            unk18Ptr += window->unk20;
            unk18Ptr += 8;
            if (a4 >= window->totalHeight)
                break;
        }
    }
}

// Similar to WriteGFXToWindow
UNUSED static void sub_80081A4(s32 a0, s32 a3, s32 a4, s32 a7Id)
{
    s32 i, j, a5, a6;
    Window *window = &gWindows[a0];
    const u32 *a7 = gUnknown_80B86B4[a7Id];

    a3 /= 8;
    a4 /= 8;
    a5 = 2;
    a6 = 2;

    if (a4 < window->totalHeight) {
        s32 id = (window->width * a4) + a3;
        u32 *unk18Ptr = &window->unk28[id * 8];

        for (i = 0; i < a6; i++) {
            s32 xMaybe = a3;
            u32 *loopUnk18Ptr = unk18Ptr;
            for (j = 0; j < a5; j++) {
                if (xMaybe < window->width) {
                    *(loopUnk18Ptr++) = *(a7++);
                    *(loopUnk18Ptr++) = *(a7++);
                    *(loopUnk18Ptr++) = *(a7++);
                    *(loopUnk18Ptr++) = *(a7++);
                    *(loopUnk18Ptr++) = *(a7++);
                    *(loopUnk18Ptr++) = *(a7++);
                    *(loopUnk18Ptr++) = *(a7++);
                    *(loopUnk18Ptr++) = *a7;
                    a7++;
                }
                else {
                    loopUnk18Ptr += 8;
                    a7 += 8;
                }
                xMaybe++;
            }
            a4++;
            unk18Ptr += window->unk20;
            unk18Ptr += 8;

            if (a4 >= window->totalHeight)
                break;
        }
    }
}

void DisplayMonPortraitSprite(s32 winID, const u8 *compressedData, s32 palNum)
{
    DisplayMonPortrait(gWindows, gBgTilemaps[0], winID, compressedData, palNum);
}

UNUSED static void nullsub_162(void)
{
}

static void DisplayMonPortrait(Window *windows, u16 dst[32][32], s32 winID, const u8 *compressedData, u32 palNum)
{
    s32 iterY;
    s32 iterX;
    Window *window = &windows[winID];

    palNum <<= 12; // Pal shift

    DecompressAT((u8 *)window->winGFX, (window->width * 32) * window->totalHeight, compressedData);

    for (iterY = 0; iterY < window->totalHeight; iterY++) {
        for (iterX = 0; iterX < window->width; iterX++) {
            dst[window->y + iterY][window->x + iterX] &= 0xFFF;
            dst[window->y + iterY][window->x + iterX] |= palNum;
        }
    }

    window->unk30 = window->unk28;
    window->unk34 = window->unk1C;
    window->unk38 = window->unk2C;
    window->unk44 = TRUE;
}

static void sub_8008334(u32 *r7, u32 *r12)
{
    s32 i;
    u32 r2, r3;
    u32 r4, r1;

    r4 = *r7;
    r1 = *r12;

    r3 = 0;
    r2 = 0;

    for (i = 0; i < 32; i += 4) {
        r2 <<= 4;
        r3 <<= 4;
        r2 |= r4 & 0xF;
        r3 |= r1 & 0xF;
        r4 >>= 4;
        r1 >>= 4;
    }
    *r7 = r3;
    *r12 = r2;
}

void DisplayMonPortraitSpriteFlipped(s32 winID, const u8 *compressedData, s32 palNum)
{
    DisplayMonPortraitFlipped(gWindows, winID, compressedData, palNum);
}

UNUSED static void nullsub_163(void)
{
}

static void DisplayMonPortraitFlipped(Window *windows, s32 winID, const u8 *compressedData, s32 palNum)
{
    s32 iterY;
    s32 iterX;
    Window *window = &windows[winID];

    DisplayMonPortraitSprite(winID, compressedData, palNum);

    for (iterY = 0; iterY < window->totalHeight; iterY++) {
        s32 r8 = window->width / 2;

        if (window->width & 1)
            r8++;

        for (iterX = 0; iterX < r8; iterX++) {
            u32 *r4;
            u32 *r5;
            s32 baseVal = window->width * iterY;

            r4 = &window->winGFX[(baseVal + iterX) * 8];
            baseVal--;
            r5 = &window->winGFX[(baseVal + (window->width - iterX)) * 8];

            sub_8008334(r4++, r5++);
            sub_8008334(r4++, r5++);
            sub_8008334(r4++, r5++);
            sub_8008334(r4++, r5++);
            sub_8008334(r4++, r5++);
            sub_8008334(r4++, r5++);
            sub_8008334(r4++, r5++);
            sub_8008334(r4++, r5++);
        }
    }
}

UNUSED static void sub_8008468(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a6)
{
    sub_80084A4(gWindows, gBgTilemaps[0], a0, a1, a2, a3, a4, a6);
}

UNUSED static void nullsub_164(void)
{
}

// Effectively unused
static void sub_80084A4(Window *a0, u16 a1[32][32], u32 a2, s32 a3, s32 a4, s32 a5, s32 a6, u32 a8)
{
    s32 i, j;
    Window *window = &a0[a2];

    a3 /= 8;
    a4 /= 8;
    a5 /= 8;
    a6 /= 8;
    a8 <<= 12; // Pal shift

    if (a4 < window->totalHeight) {
        for (i = 0; i < a6; i++) {
            s32 xMaybe = a3;
            for (j = 0; j < a5; j++) {
                if (xMaybe < window->width) {
                    a1[window->y + a4][window->x + xMaybe] &= 0xFFF;
                    a1[window->y + a4][window->x + xMaybe] |= a8;
                }
                xMaybe++;
            }
            a4++;

            if (a4 >= window->totalHeight)
                break;
        }
    }
}

// Oddly similar to sub_803DEC8
// In NDS, this func is copied to 01FF8E40
const unkChar *GetCharacter(s32 chr)
{
    s32 r2, r4;
    const unkChar *ret;
    const unkChar *strPtr = gCharmaps[gCurrentCharmap]->unk4;
    const unkChar *    custom = GetCustomPokeCoinChar(chr);

    if (custom != NULL)
        return custom;
#ifdef SKY_STORY
    custom = GetSkyIconChar(chr);
    if (custom != NULL)
        return custom;
#endif

    custom = GetPowerStarChar(chr);
    if (custom != NULL)
        return custom;

    custom = GetPmd2FontChar(chr);
    if (custom != NULL)
        return custom;

    // TODO: create labels for these
    if (chr > 63487 && chr < 65535)
    {
        s32 r2 = chr & 0xFF;
        s32 r1 = (chr & 0xFF00) >> 8;
        r2 -= 32;
        r1 -= 248;
        ret = &strPtr[r1 * 224 + r2];
    }
    else
    {
        r4 = 0;
        r2 = gCharmaps[gCurrentCharmap]->unk0 - 1;
        while (r4 < r2) {
            s32 r1 = (r4 + r2) / 2;
            if (strPtr[r1].unk4 == chr) {
                r4 = r1;
                break;
            }
            else if (strPtr[r1].unk4 < chr) {
                r4 = r1 + 1;
            }
            else {
                r2 = r1;
            }
        }

        ret = &strPtr[r4];
        if (ret->unk4 != chr)
            ret = &gUnknown_80B86A4;

    }

    custom = GetRemappedIconChar(chr, ret);
    if (custom != NULL)
        return custom;

    return ret;
}

static s32 HexDigitValue(u8 chr)
{
    if (chr >= '0' && chr <= '9')
        return chr - '0';
    else if (chr >= 'a' && chr <= 'f')
        return (chr - 'a') + 10;
    else
        return 1;
}

// In NDS, this func is copied to 01FF8D80
const u8 *GetNextCharFromStr(const u8 *str, u32 *dstChr)
{
    s32 currChr = *str;
    if (currChr == '~') {
        s32 hexDigit;

        str++;
        hexDigit = (HexDigitValue(str[0]) << 4) + HexDigitValue(str[1]);
        if (*str != '\0') {
            str++;
            if (*str != '\0') {
                str++;
            }
        }
        *dstChr = hexDigit;
        return str;
    }
    else if ((currChr >= 0x81 && currChr <= 0x84) || currChr == 0x87) {
        *dstChr = str[1] | (str[0] << 8);
        return str + 2;
    }
    else {
        *dstChr = currChr;
        return str + 1;
    }
}

UNUSED static void nullsub_165(void)
{
}

UNUSED static void nullsub_166(void)
{
}

UNUSED static void nullsub_167(void)
{
}

UNUSED static void nullsub_168(void)
{
}

static const u32 sUnknown_80B8868[] =
{
    0, 0xF, 0xFF, 0xFFF, 0xFFFF, 0xFFFFF, 0xFFFFFF, 0xFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFF0, 0xFFFFFF00, 0xFFFFF000, 0xFFFF0000,
    0xFFF00000, 0xFF000000, 0xF0000000
};

UNUSED static void sub_80086C8(Window *windows, s32 windowId, s32 a2, s32 a3, s32 a4, s32 a5)
{
    u32 *r5;
    s32 r2, r0, r1;
    Window *window = &windows[windowId];

    if (a2 < 0) {
        a4 += a2;
        a2 = 0;
    }
    if (a3 < 0) {
        a5 += a3;
        a3 = 0;
    }

    if (a4 + a2 > window->width * 8) {
        a4 = (window->width * 8) - a2;
    }
    if (a3 + a5 > window->totalHeight * 8) {
        a5 = (window->totalHeight * 8) - a3;
    }

    r2 = window->width * (a3 / 8);
    r0 = 8 * (r2 + (a2 / 8));
    r1 = a3 - ((a3 / 8) * 8);
    r5 = &window->winGFX[r0 + r1];
    while (a5 > 0) {
        u32 *loopPtr;
        s32 r4, r6;

        loopPtr = r5;
        r4 = a4;
        r6 = a2;
        if (window->unk3C > r5) {
            window->unk3C = r5;
        }

        while (r4 > 0) {
            s32 r3;
            if (r4 < 8) {
                r3 = r4;
                *loopPtr &= sUnknown_80B8868[(r4 & 7) + 8];
            }
            else if ((r6 & 7) != 0) {
                r3 = 8 - (r6 & 7);
                *loopPtr &= sUnknown_80B8868[r6 & 7];
            }
            else {
                r3 = 8;
                *loopPtr = r6 & 7;
            }

            loopPtr += 8;
            r4 -= r3;
            r6 += r3;
        }
        a5--;
        a3++;
        if (window->unk40 < r5) {
            window->unk40 = r5;
        }
        r5++;
        if (!(a3 & 7)) {
            r5 = &r5[window->unk20];
        }
    }
}

void sub_80087EC(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    ClearPokeCoinObjSpritesInRect(a0, a1, a2, a3, a4);
    sub_8008818(gWindows, a0, a1, a2, a3, a4);
}

UNUSED static void nullsub_176(void)
{
}

static void sub_8008818(Window *windows, s32 windowId, s32 a2, s32 a3, s32 a4, s32 a5)
{
    s32 i, j;
    Window *window = &windows[windowId];
    s32 a2Div = a2 / 8;
    s32 a3Div = a3 / 8;

    for (i = 0; i < a5; i += 8) {
        u32 *ptr = &window->winGFX[((window->width * a3Div) + a2Div) * 8];
        for (j = 0; j < a4; j += 8) {
            if (window->unk3C > ptr) {
                window->unk3C = ptr;
            }
            *(ptr++) = 0;
            *(ptr++) = 0;
            *(ptr++) = 0;
            *(ptr++) = 0;
            *(ptr++) = 0;
            *(ptr++) = 0;
            *(ptr++) = 0;
            *ptr = 0;
            if (window->unk40 < ptr) {
                window->unk40 = ptr;
            }
            ptr++;
        }
        a3Div++;
    }
}

// Might be copied to 01FF86B8 in NDS
bool8 xxx_call_update_bg_vram(void)
{
    bool8 ret = FALSE;
    if (gUnknown_20274A5 != 0) {
        gUnknown_20274A5 = FALSE;
        CopyBgTilemaps0And1();
    }
    ret = xxx_update_bg_vram(gWindows);
    return ret;
}

static bool8 xxx_update_bg_vram(Window *windows)
{
    s32 i, j;
    u32 r5;
    bool8 ret = FALSE;

    for (i = 0; i < MAX_WINDOWS; i++) {
        Window *window = &windows[i];
        if (window->width == 0)
            continue;
        r5 = window->unk38;
        if (r5 == 0)
            continue;

        if (window->isWinType0) {
            u32 *r2, *r1;
            u32 bottomRows[3];

            /* First 4 tile rows as-is (vanilla hardcoded 0xD00 for a 26-wide box;
             * the café's 8bpp dialogue is 25 wide), then the 5th row gets the
             * bottom frame rows. */
#ifdef SKY_STORY
            /* The Sky dialogue box is 6 tiles tall: frame the last one. */
            s32 topBytes = window->width * (window->height - 1) * 32;
#else
            s32 topBytes = window->width * 4 * 32;
#endif

            CpuCopy(window->unk28, window->winGFX, topBytes);
            // The reason for the casts is because we want to add topBytes directly to pointers. Because pointers are u32, without the casts, it would multiply the value by 4.
            r2 = (u32 *)(((u8 *)window->winGFX) + topBytes);
            r1 = (u32 *)(((u8 *)window->unk28) + topBytes);
            GetUiStyleDialogueBottomRows(bottomRows);
#ifdef SKY_STORY
            if (UiStyleIsSky()) {
                u32 skyRows[6];

                GetSkyDialogueBottomTileRows(skyRows);
                for (j = 0; j < window->width; j++) {
                    s32 r;
                    *(r1++) = *(r2++);
                    for (r = 0; r < 6; r++)
                        *(r1++) = skyRows[r];
                    *(r1++) = 0;
                    r2 += 7;
                }
            }
            else
#endif
            for (j = 0; j < window->width; j++) {
                *(r1++) = *(r2++);
                *(r1++) = *(r2++);
                *(r1++) = *(r2++);
                *(r1++) = *(r2++);
                *(r1++) = *(r2++);
                *(r1++) = bottomRows[0];
                *(r1++) = bottomRows[1];
                *(r1++) = bottomRows[2];
                r2 += 3;
            }
            window->unk38 = 0;
        }
        else {
            CpuCopy(window->unk30, window->unk34, r5);
            window->unk34 += (r5 / sizeof(u32));
            window->unk30 = (u32 *)(((u8 *)window->unk30) + r5); // Same as `window->unk30 += (r5 / sizeof(u32));`
            window->unk38 -= r5;
        }

        if (window->unk38 == 0)
            window->unk44 = FALSE;

        ret = TRUE;
    }

    return ret;
}

void ResetWindowBgData(void)
{
    s32 i;

    for (i = 0; i < ARRAY_COUNT_INT(gWindowBg); i++) {
        gWindowBg[i] = 0xF0F0;
    }
}

void DrawWindowBg(const WindowTemplate *window, DungeonPos *pos)
{
    const u8 WINH_DEFAULT = 0xF0;
    const s32 Y_MAX = 160;
    u8 *windowArr;

    if (window->flags & WINTEMPLATE_FLAG_x40)
        return;

    windowArr = (u8*) gWindowBg;
    if (window->type == WINDOW_TYPE_WITHOUT_BORDER) {
        s32 xStart = (window->pos.x + pos->x) * 8;
        s32 yStart = (window->pos.y + pos->y) * 8;
        s32 xEnd = (window->pos.x + pos->x + window->width) * 8;
        s32 yEnd = (window->pos.y + pos->y + window->height) * 8;
        if (window->height != 0) {
            if (yStart < 0)
                yStart = 0;
            if (yEnd < 0)
                yEnd = 0;
            if (yStart > Y_MAX)
                yStart = Y_MAX;
            if (yEnd > Y_MAX)
                yEnd = Y_MAX;

            // Draw window background
            while (yStart < yEnd) {
                s32 idx = yStart * 2;
                if (windowArr[idx] == WINH_DEFAULT && windowArr[idx + 1] == WINH_DEFAULT) {
                    windowArr[idx++] = xEnd;    // Right side of window
                    windowArr[idx] = xStart;    // Left side of window
                }
                else {
                    // Only allow window to expand in size?
                    // Right side of window
                    if (windowArr[idx] < xEnd) {
                        windowArr[idx] = xEnd;
                    }
                    idx++;
                    // Left side of window
                    if (windowArr[idx] > xStart) {
                        windowArr[idx] = xStart;
                    }
                }
                yStart++;
            }
        }
    }
    /* Sky header windows are one plain box: use the normal window rectangle. */
    else if (window->type == WINDOW_TYPE_WITH_HEADER && !UiStyleIsSky()) {
        s32 i;
        s32 xStart = ((window->pos.x + pos->x) * 8) - 5;
        s32 yStart = ((window->pos.y + pos->y) * 8) - 4;
        s32 xEnd = ((window->pos.x + pos->x + window->width) * 8) + 5;
        s32 yEnd = ((window->pos.y + pos->y + window->height) * 8) + 5;
        s32 allHeadersStart = ((window->pos.x + pos->x) * 8) + 3;
        const WindowHeader *header = window->header;
        s32 tmp = header->width - 1;
        s32 allHeadersEnd = (((tmp + header->count + 2) * 8) + allHeadersStart) - 4;
        s32 currHeaderStart = xStart + ((header->currId + 1) * 8);
        s32 currHeaderEnd = (currHeaderStart + ((header->width + 2) * 8)) - 4;

        if (yStart < 0)
            yStart = 0;
        if (yEnd < 0)
            yEnd = 0;
        if (yStart > Y_MAX)
            yStart = Y_MAX;
        if (yEnd > Y_MAX)
            yEnd = Y_MAX;

        // BUG: The background array is 161 entries long, but this function will potentially write
        // up to index 160 + 12 = 172, overflowing the array.
#ifdef UBFIX
        if (yStart > Y_MAX - 12) {
            yStart = Y_MAX - 12;
        }
#endif

        // Draw extra header background for current tab
        // For multi-tabbed windows, the current tab is taller, so need to draw an extra 4 pixels of BG
        for (i = 0; i < 4; i++) {
            s32 idx = yStart * 2;
            if (windowArr[idx] == WINH_DEFAULT && windowArr[idx + 1] == WINH_DEFAULT) {
                windowArr[idx++] = currHeaderEnd;  // Right side of window
                windowArr[idx] = currHeaderStart;    // Left side of window
            }
            else {
                // Only allow window to expand in size?
                // Right side of window
                if (windowArr[idx] < currHeaderEnd) {
                    windowArr[idx] = currHeaderEnd;
                }
                idx++;
                // Left side of window
                if (windowArr[idx] > currHeaderStart) {
                    windowArr[idx] = currHeaderStart;
                }
            }
            yStart++;
        }

        // Draw header background for all tabs
        for (i = 0; i < 8; i++) {
            s32 id = yStart * 2;
            if (windowArr[id] == WINH_DEFAULT && windowArr[id + 1] == WINH_DEFAULT) {
                windowArr[id++] = allHeadersEnd;  // Right side of window
                windowArr[id] = allHeadersStart;    // Left side of window
            }
            else {
                if (windowArr[id] < allHeadersEnd) {
                    windowArr[id] = allHeadersEnd;
                }
                id++;
                if (windowArr[id] > allHeadersStart) {
                    windowArr[id] = allHeadersStart;
                }
            }
            yStart++;
        }

        // Draw main window background
        while (yStart < yEnd) {
            s32 idx = yStart * 2;
            if (windowArr[idx] == WINH_DEFAULT && windowArr[idx + 1] == WINH_DEFAULT) {
                windowArr[idx++] = xEnd;    // Right side of window
                windowArr[idx] = xStart;    // Left side of window
            }
            else {
                if (windowArr[idx] < xEnd) {
                    windowArr[idx] = xEnd;
                }
                idx++;
                if (windowArr[idx] > xStart) {
                    windowArr[idx] = xStart;
                }
            }
            yStart++;
        }
    }
    else {
        s32 xStart = ((window->pos.x + pos->x) * 8) - 5;
        s32 yStart = ((window->pos.y + pos->y) * 8) - 5;
        s32 xEnd = ((window->pos.x + pos->x + window->width) * 8) + 5;
        s32 yEnd = ((window->pos.y + pos->y + window->height) * 8) + 5;
        if (window->height != 0) {
            if (window->type == WINDOW_TYPE_0) {
                yStart += 8;
                yEnd = ((window->pos.y + pos->y + window->height) * 8) - 3;
#ifdef SKY_STORY
                /* The fill starts 3 px inside the box, as Red's does. */
                if (UiStyleIsSky()) {
                    yStart += SKY_DIALOGUE_INSET;
                    yEnd -= SKY_DIALOGUE_INSET;
                }
#endif
            }
            if (yStart < 0)
                yStart = 0;
            if (yEnd < 0)
                yEnd = 0;
            if (yStart > Y_MAX)
                yStart = Y_MAX;
            if (yEnd > Y_MAX)
                yEnd = Y_MAX;
            while (yStart < yEnd) {
                s32 idx = yStart * 2;
                if (windowArr[idx] == WINH_DEFAULT && windowArr[idx + 1] == WINH_DEFAULT) {
                    windowArr[idx++] = xEnd;    // Right side of window
                    windowArr[idx] = xStart;    // Left side of window
                }
                else {
                    if (windowArr[idx] < xEnd) {
                        windowArr[idx] = xEnd;
                    }
                    idx++;
                    if (windowArr[idx] > xStart) {
                        windowArr[idx] = xStart;
                    }
                }
                yStart++;
            }
        }
    }
}

// Copied to 01FF818C in NDS
void CallPrepareTextbox_8008C54(u32 windowId)
{
    PrepareTextbox_8008C6C(gWindows, windowId);
}

UNUSED static void nullsub_169(void)
{
}

// Copied to 01ff8000 in NDS
void PrepareTextbox_8008C6C(Window *windows, u32 windowId)
{
    s32 i;
    Window *window = &windows[windowId];

    ClearPokeCoinObjSpritesInWindow(windowId);

    if (!window->isWinType0) {
        s32 count = (window->width * window->totalHeight) * 32;
        for (i = 0; i < count; i += 32) {
            CpuClear(&window->winGFX[i / 4u], 32);
        }
    }
    else {
        s32 count = (window->width * (window->totalHeight - 1)) * 32;
        u32 *ptr = window->winGFX;
        u32 topRows[4];

        GetUiStyleDialogueTopRows(topRows);
#ifdef SKY_STORY
        if (UiStyleIsSky()) {
            u32 skyRows[8];

            GetSkyDialogueTopTileRows(skyRows);
            for (i = 0; i < window->width; i++) {
                s32 r;
                for (r = 0; r < 8; r++)
                    *(ptr++) = skyRows[r];
            }
        }
        else
#endif
        for (i = 0; i < window->width; i++) {
            *(ptr++) = topRows[0];
            *(ptr++) = topRows[1];
            *(ptr++) = topRows[2];
            *(ptr++) = topRows[3];
            *(ptr++) = 0;
            *(ptr++) = 0;
            *(ptr++) = 0;
            *(ptr++) = 0;
        }
        for (i = 0; i < count; i += 32) {
            CpuClear(ptr, 32);
            ptr += 8;
        }
    }

    if (window->type == WINDOW_TYPE_WITH_HEADER) {
        u8 lineTop, lineShadow;

        GetUiStyleHeaderLineColors(&lineTop, &lineShadow);
        window->unk46 = TRUE;
#ifdef SKY_STORY
        if (UiStyleIsSky()) {
            /* EoS's title separator (SKY_MENU_SEPARATOR_*). */
            s32 w = window->width * 8 - 2 * SKY_MENU_SEPARATOR_INSET;

            AddUnderScoreHighlightInternal(windows, windowId, SKY_MENU_SEPARATOR_INSET, SKY_MENU_SEPARATOR_Y, w, lineTop);
            AddUnderScoreHighlightInternal(windows, windowId, SKY_MENU_SEPARATOR_INSET, SKY_MENU_SEPARATOR_Y + 1, w, lineShadow);
        }
        else
#endif
        {
            AddUnderScoreHighlightInternal(windows, windowId, 0, 10, window->width * 8, lineTop);
            AddUnderScoreHighlightInternal(windows, windowId, 0, 11, window->width * 8, lineShadow);
        }
        window->unk46 = FALSE;
    }

    window->unk30 = window->unk28;
    window->unk34 = window->unk1C;
    window->unk38 = window->unk2C;
    window->unk44 = TRUE;
}
