#ifndef GUARD_CUSTOM_GRAPHICS_H
#define GUARD_CUSTOM_GRAPHICS_H

#include "structs/str_text.h"
#include "palette_owners.h"

#define POKE_COIN_CHR_LEFT 0x83BF
#define POKE_COIN_CHR_RIGHT 0x83C4
#define POKE_COIN_SIZE 16
/* Opaque art width after convert_poke_coin.py left-align (10×10 in 16×16). */
#define POKE_COIN_ART_WIDTH 12
/* First opaque row: convert_poke_coin.py centers the 10px art vertically. */
#define POKE_COIN_ART_TOP 3
#define POKE_COIN_ART_HEIGHT 10

/* Horizontal: keep ox at 0 — blitX is ceiled so the 16×16 never overlaps
 * digits; left-aligned art means the coin sits at the left of that block.
 * Large ox clips the coin (art is ~10px; ox+10 must be ≤ 16).
 *
 * Vertical: blitY is tile-snapped (y & ~7); oy = (y & 7) + context align.
 * Text caps span rows y..y+7, so menu rows use art top = y - 1: the 10px coin
 * then overhangs the caps by 1px above and below (centered), the same in the
 * town B menu (BG blit) and the dungeon field menu (OBJ). */
#define POKE_COIN_OX_TOWN 0
#define POKE_COIN_OX_DUNGEON 0
#define POKE_COIN_OY_DIALOGUE (-3) /* WINDOW_TYPE_0 speaker boxes */
#define POKE_COIN_OY_MENU (-1 - POKE_COIN_ART_TOP)     /* rank / shop money rows */
#define POKE_COIN_OY_DUNGEON_ALIGN (-1 - POKE_COIN_ART_TOP) /* field-menu money */

/* Half {STAR_BULLET} for move Power rows (full stars use vanilla STAR_BULLET). */
#define POWER_STAR_HALF_CHR 0x8754
#define MOVE_POWER_STAR_MAX 60 /* PMD2 Giga Impact base power */

#ifdef SKY_STORY
/* src/custom_graphics.c: the sky build's icon glyphs: the crossroads' Destination
 * marks (charmap ICON_STORY_DUNGEON, JOB_MARK_*) and EoS's list buttons (SKY_ICON_*) */
#define SKY_MARK_STORY_CHR 0x8755
#define SKY_MARK_JOB_CHR 0x8756     /* + Red's dungeon id (DUNGEON_TINY_WOODS 0 ... DUNGEON_MT_STEEL 2) */
#define SKY_MARK_JOB_COUNT 3
/* The dungeons the story opens later: Waterfall Cave, Apple Woods, Amp Plains,
 * Northern Desert, Quicksand Cave, Crystal Cave (src/custom_graphics.c) */
#define SKY_MARK_LATE_JOB_CHR 0x8760
#define SKY_MARK_LATE_JOB_COUNT 14
/* EoS's buttons under a list (charmap SKY_ICON_*): list, close, page left, page right */
#define SKY_ICON_LIST_CHR 0x8759
#define SKY_ICON_CLOSE_CHR 0x875A
#define SKY_ICON_LEFT_CHR 0x875B
#define SKY_ICON_RIGHT_CHR 0x875C
/* a blank of the marks' width (charmap ICON_BLANK_MARK): the crossroads' other names */
#define SKY_MARK_BLANK_CHR 0x875D
const unkChar *GetSkyIconChar(s32 chr);
#endif

/* Returns a replacement glyph for {POKE} when custom_graphics is on, else NULL. */
#ifdef SKY_STORY
extern bool8 gSkyMapUsesCoinBank; /* the ground map's palettes reach the coin's portrait bank */
#endif
const unkChar *GetCustomPokeCoinChar(s32 chr);

/* Half-star glyph matching IQ STAR_BULLET palette (not gated on custom_graphics). */
const unkChar *GetPowerStarChar(s32 chr);

/*
 * Build a 16×16 blit. baseTiles: existing window GFX to merge into; NULL = empty.
 * ox/oy: coin stamp offset (may be negative).
 * preserveTopBevel: keep WINDOW_TYPE_0 outline rows 0–2 (dialogue blitY 0 only).
 * keepBaseText: town dialogue — retain non-zero base pixels so an 11px line-1
 * glyph that straddles into the coin's tile row is not wiped (e.g. "Persian").
 */
const u32 *BuildPokeCoinBlit(const u32 *baseTiles, s32 ox, s32 oy,
                             bool8 preserveTopBevel, bool8 keepBaseText);

/* Remap button/icon glyphs off shared gray slots; NULL if not applicable. */
const unkChar *GetRemappedIconChar(s32 chr, const unkChar *src);

/* Dungeon: item-pink @ font 11. Town coin golds load on draw. */
void ApplyCustomPokeCoinPalette(void);
#ifdef SKY_STORY
void SetSkyExclusiveNameColor(bool32 on);
#endif

/* Ensure coin colors before a town {POKE} glyph blit (bank 14, or 13 with portrait). */
void ApplyPokeCoinPaletteForDraw(void);

/* Portrait owns BG bank 14; coin draws on bank 13 with full golds while set. */
void SetPokeCoinTownPortraitBankInUse(bool8 inUse);

/* Active coin palette bank for town WriteGFXToBG0Window. */
u32 GetPokeCoinPalBank(void);

/* True when chr is one half of the custom Poké icon. */
bool8 IsCustomPokeCoinChar(s32 chr);

/*
 * Dungeon {POKE}: custom poke_coin.4bpp OBJ overlay with its own palette in
 * OBJ bank 13 slots 8–12 (no BG bank stomping). Coins are registered in window
 * gfx coordinates while printing and placed on screen at Emit (every frame),
 * so they must be dropped / moved whenever their window's text is:
 *   ClearPokeCoinObjSprites        window layout rebuilt (ShowWindows)
 *   ClearPokeCoinObjSpritesInWindow textbox cleared (PrepareTextbox)
 *   ClearPokeCoinObjSpritesInRect   part of a window cleared (sub_80087EC)
 *   ScrollPokeCoinObjSprites        window gfx scrolled by dy rows; coins whose
 *                                   art goes above clipTop are erased
 */
void ClearPokeCoinObjSprites(void);
void ClearPokeCoinObjSpritesInWindow(u32 windowId);
void ClearPokeCoinObjSpritesInRect(u32 windowId, s32 x, s32 y, s32 width, s32 height);
void ScrollPokeCoinObjSprites(u32 windowId, s32 dy, s32 clipTop);
void RegisterPokeCoinObjSprite(u32 windowId, s32 x, s32 artTop);
void EmitPokeCoinObjSprites(void);

#endif /* GUARD_CUSTOM_GRAPHICS_H */
