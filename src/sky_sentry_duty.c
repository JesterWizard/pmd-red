/*
 * Explorers of Sky demake: sentry duty (EoS QUIZ01 at S08P01A, overlay 14:
 * the guild's footprint mini-game), documentation/Features/SkyChapter4.md,
 * "Sentry duty".
 *
 * EoS plays it over both screens: the grate seen from below with the
 * visitor's footprint, the round, the score, the lives and the timer on the
 * top screen; four answer panels and the message box on the bottom one. The
 * GBA has one screen: the grate band (rows 0-63: the footprint whole in its
 * middle, the round, score, lives and the timer around it), four panels in a
 * row (64-127: EoS's 40x40 faces and the names; EoS's small sprites beside
 * the faces are left out) and a two-line message box (128-159), one 8bpp backdrop built from
 * EoS's levels (tools/make_sky_sentry_duty.py), the rest OBJs and text.
 *
 * The rules are EoS's (measured in melonDS, and overlay 14's state handlers
 * read with pmdsky-debug's symbols):
 *   - 6 visitors; each round "Here comes a Pokémon!", the footprint, the
 *     partner's "Whose footprint is this?", then the timer (about 17 s, 18
 *     segments going red from the right);
 *   - the panels show the four names at once, the faces after 120 frames,
 *     the first hint after 300 and the second after 700 (EoS also shows
 *     the small sprites after 540: left out here);
 *   - a right answer scores what is left of 1500 (one point a frame); a wrong
 *     one costs a life ("You can get only two wrong") and the round goes on;
 *     a third wrong answer, or the time running out, shows the right answer
 *     and the round scores nothing;
 *   - after the last round, all six right adds 2000 (SentryStateFinalizePoints);
 *     the result (SentryStateFinalizeRound) is 3 when every answer was right,
 *     else 2 over 7000 points, 1 over 4000, else 0, plus 4 for a new high score
 *     (c00a1701's other lines). The five best scores are kept and shown before
 *     a session.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "bg_control.h"
#include "bg_palette_buffer.h"
#include "cpu.h"
#include "constants/input.h"
#include "event_flag.h"
#include "fullscreen_art.h"
#include "memory.h"
#include "graphics_memory.h"
#include "input.h"
#include "music_util.h"
#include "palette_fade_util.h"
#include "pokemon.h"
#include "random.h"
#include "sky_scene_skip.h"
#include "sky_story.h"
#include "sprite.h"
#include "string_format.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"
#include "structs/str_text.h"
#include "text_1.h"
#include "text_2.h"
#include "text_3.h"
#include "constants/monster.h"
#include "constants/sky_gen4.h"

struct SentryVisitor
{
    s16 species;
    const u8 *hint0;
    const u8 *hint1;
};

#include "data/sky_sentry_duty_data.h"

static const u8 sBackdropGfx[] = INCBIN_U8("graphics/custom/sky_sentry/backdrop.at4px");
static const u8 sBackdropPal[] = INCBIN_U8("graphics/custom/sky_sentry/backdrop.pal");
/* one LZ77 blob per footprint (tools/lz_chunks.py, graphics.mk) */
static const u32 sFootprints[] = INCBIN_U32("graphics/custom/sky_sentry/footprints.4bpp.lzr");
/* one LZ77 blob per face, unpacked as a round's four are drawn */
static const u32 sFaces[] = INCBIN_U32("graphics/custom/sky_sentry/faces.4bpp.lzr");
static const u16 sFacePals[] = INCBIN_U16("graphics/custom/sky_sentry/faces.gbapal");
static const u8 sUi[] = INCBIN_U8("graphics/custom/sky_sentry/ui.4bpp");
static const u16 sUiPal[] = INCBIN_U16("graphics/custom/sky_sentry/ui.gbapal");

#define ROUNDS 6
#define LIVES 2
#define ROUND_FRAMES 1020
#define SEGMENTS 18
#define POINTS_MAX 1500
#define FACES_AT 120
#define HINT0_AT 300
#define HINT1_AT 700
#define PERFECT_BONUS 2000

/* OBJ VRAM tiles and palettes: a face is 40x40 (5x5 tiles) in a 64x64 OBJ */
#define TILE_UI 512
#define TILE_FOOT (TILE_UI + 96)
#define TILE_FACE (TILE_FOOT + 64)
#define FACE_TILES 25
#define PAL_UI 1
#define PAL_FOOT 2
#define PAL_FACE 3

#define WIN_PANELS 0
#define WIN_BOX 1

/* four 60x64 panels in a row (EoS: 2x2 on the bottom screen): the face at
 * its 40x40, the name under it (tools/make_sky_sentry_duty.py draws the
 * panels the same way) */
#define PANEL_Y 64
#define PANEL_W 60
#define PANEL_H 64
#define FACE_X 10
#define FACE_Y 4
#define NAME_Y 46
#define BOX_Y 128
/* the footprint (64x64) in the band's middle; the HUD keeps out of its columns */
#define FOOT_X 88

static const WindowTemplates sSentryWindows = {
    .id = {
        [WIN_PANELS] = {
            .type = WINDOW_TYPE_ONLY_TEXT,
            .pos = { 0, 8 },
            .width = 30,
            .height = 8,
            .totalHeight = 8,
        },
        [WIN_BOX] = {
            .type = WINDOW_TYPE_ONLY_TEXT,
            .pos = { 0, 16 },
            .width = 30,
            .height = 4,
            .totalHeight = 4,
        },
        [2] = WIN_TEMPLATE_DUMMY,
        [3] = WIN_TEMPLATE_DUMMY,
    },
};

struct SentryState
{
    u8 choice[4];      /* visitor indices on the panels */
    u8 answer;         /* the right panel */
    u8 cursor;
    u8 round;
    u8 lives;
    u8 wrong[4];       /* panels already tried this round */
    bool8 allRight;
    bool8 showFoot, showFaces;
    u8 mark;           /* 0 none, 1 check, 2 cross, 3 arrow */
    u8 markPanel;
    bool8 chosen;      /* the blue brackets */
    bool8 hideHud;     /* the rankings are up */
    s32 timer;         /* frames left */
    s32 score;
    u16 used[(SENTRY_VISITORS + 15) / 16];
};

EWRAM_DATA struct SentryState gSkySentry = {0};
#define sSentry gSkySentry

/* ---------------------------------------------------------------- drawing */

static void SetObjPal(s32 pal, const u16 *src)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        u16 c = src[i];
        RGB_Struct rgb = { (c & 0x1F) << 3, ((c >> 5) & 0x1F) << 3, ((c >> 10) & 0x1F) << 3, 0 };

        /* the OBJ half of the palette buffer RunFullscreenArtFrame transfers */
        SetBGPaletteBufferColorRGB(256 + pal * 16 + i, &rgb, 31, NULL);
    }
}

static void Obj(u16 tile, s32 shape, s32 size, s32 x, s32 y, s32 pal, s32 prio)
{
    SpriteOAM sprite;

    sprite.attrib1 = 0;
    sprite.attrib2 = 0;
    sprite.attrib3 = 0;
    sprite.unk6 = 0;
    SpriteSetShape(&sprite, shape);
    SpriteSetSize(&sprite, size);
    SpriteSetPalNum(&sprite, pal);
    SpriteSetPriority(&sprite, prio);
    SpriteSetTileNum(&sprite, tile);
    SpriteSetX(&sprite, x & 0x1FF);
    SpriteSetY(&sprite, y & 0xFF);
    AddSprite(&sprite, 0, NULL, NULL);
}

static void PanelXY(s32 i, s32 *x, s32 *y)
{
    *x = i * PANEL_W;
    *y = PANEL_Y;
}

static void DrawNumber(s32 value, s32 rightX, s32 y)
{
    s32 x = rightX - 8;

    Obj(TILE_UI + SENTRY_UI_DIGIT11, 2, 0, x, y, PAL_UI, 0);   /* 'P' */
    do {
        x -= 8;
        Obj(TILE_UI + SENTRY_UI_DIGIT0 + (value % 10) * 2, 2, 0, x, y, PAL_UI, 0);
        value /= 10;
    } while (value != 0);
}

static void DrawSprites(void)
{
    struct SentryState *s = &sSentry;
    s32 i, x, y;

    if (s->hideHud)
        return;
    /* the round "n/6" (top left), the score (top right), the lives under it */
    Obj(TILE_UI + SENTRY_UI_DIGIT0 + ((s->round + 1) % 10) * 2, 2, 0, 6, 2, PAL_UI, 0);
    Obj(TILE_UI + SENTRY_UI_DIGIT10, 2, 0, 14, 2, PAL_UI, 0);
    Obj(TILE_UI + SENTRY_UI_DIGIT0 + ROUNDS * 2, 2, 0, 22, 2, PAL_UI, 0);
    DrawNumber(s->score, 236, 2);
    for (i = 0; i < s->lives; i++)
        Obj(TILE_UI + SENTRY_UI_LIFE, 0, 1, 220 - i * 16, 20, PAL_UI, 0);
    /* the timer: the clock, then the segments, going red from the right; EoS's
     * bar under the footprint, here at the band's foot on either side of it
     * (nine segments each side), so the footprint is never covered */
    Obj(TILE_UI + SENTRY_UI_CLOCK, 0, 1, 0, 49, PAL_UI, 0);
    for (i = 0; i < SEGMENTS; i++) {
        bool8 red = i >= (s->timer * SEGMENTS + ROUND_FRAMES - 1) / ROUND_FRAMES;
        s32 sx = i < SEGMENTS / 2 ? 16 + i * 8 : FOOT_X + 64 + (i - SEGMENTS / 2) * 8;

        Obj(TILE_UI + (red ? SENTRY_UI_SEG_RED : SENTRY_UI_SEG_YELLOW), 0, 1, sx, 49, PAL_UI, 1);
    }
    if (s->showFoot)
        Obj(TILE_FOOT, 0, 3, FOOT_X, 0, PAL_FOOT, 2);
    for (i = 0; i < 4; i++) {
        PanelXY(i, &x, &y);
        if (s->showFaces)
            Obj(TILE_FACE + i * 64, 0, 3, x + FACE_X, y + FACE_Y, PAL_FACE + i, 2);
    }
    /* the cursor: EoS's brackets at the panel's corners (yellow, blue once chosen) */
    PanelXY(s->cursor, &x, &y);
    if (s->timer > 0 || s->chosen) {
        u16 tl = s->chosen ? SENTRY_UI_BLUE_TL : SENTRY_UI_YELLOW_TL;
        u16 br = s->chosen ? SENTRY_UI_BLUE_BR : SENTRY_UI_YELLOW_BR;

        Obj(TILE_UI + tl, 0, 1, x, y, PAL_UI, 0);
        Obj(TILE_UI + br, 0, 1, x + PANEL_W - 16, y + PANEL_H - 16, PAL_UI, 0);
    }
    if (s->mark != 0) {
        PanelXY(s->markPanel, &x, &y);
        /* over the face, as EoS's */
        if (s->mark == 1)
            Obj(TILE_UI + SENTRY_UI_CHECK, 0, 2, x + FACE_X + 4, y + FACE_Y + 4, PAL_UI, 0);
        else if (s->mark == 2)
            Obj(TILE_UI + SENTRY_UI_CROSS, 0, 2, x + FACE_X + 4, y + FACE_Y + 4, PAL_UI, 0);
        else
            Obj(TILE_UI + SENTRY_UI_ARROW, 0, 1, x + FACE_X + 12, y + FACE_Y + 12, PAL_UI, 0);
    }
}

static void Frame(void)
{
    DrawSprites();
    RunFullscreenArtFrame();
}

static void Frames(s32 n)
{
    while (n-- > 0)
        Frame();
}

/* EoS's lines are broken for its 256 px screen: a line wider than the GBA's
 * box breaks at its last space that fits (the words after go on the next
 * line). */
#define BOX_TEXT_X 6
#define BOX_TEXT_WIDTH (240 - 2 * BOX_TEXT_X)
#define BOX_LINES 2

static EWRAM_DATA u8 sWrapped[400] = {0};

static const u8 *WrapText(const u8 *src)
{
    s32 n = 0, lineStart = 0, lastSpace = -1;

    while (*src != '\0' && n < (s32)sizeof(sWrapped) - 2) {
        u8 c = *src++;

        sWrapped[n++] = c;
        sWrapped[n] = '\0';
        if (c == '\n') {
            lineStart = n;
            lastSpace = -1;
            continue;
        }
        if (GetStringLineWidth(sWrapped + lineStart) > BOX_TEXT_WIDTH && lastSpace >= lineStart) {
            sWrapped[lastSpace] = '\n';
            lineStart = lastSpace + 1;
            lastSpace = -1;
        }
        if (c == ' ')
            lastSpace = n - 1;
    }
    sWrapped[n] = '\0';
    return sWrapped;
}

/* The start of line `line` in s (or its end). */
static const u8 *LineAt(const u8 *s, s32 line)
{
    while (line > 0 && *s != '\0') {
        if (*s++ == '\n')
            line--;
    }
    return s;
}

static void BoxTextRaw(const u8 *str)
{
    CallPrepareTextbox_8008C54(WIN_BOX);
    sub_80073B8(WIN_BOX);
    if (str != NULL)
        PrintFormattedStringOnWindow(BOX_TEXT_X, 4, str, WIN_BOX, 0);
    sub_80073E0(WIN_BOX);
}

/* The box shows two lines: the first two of str, wrapped. */
static void BoxText(const u8 *str)
{
    u8 two[400];
    const u8 *w, *end;
    s32 k;

    if (str == NULL) {
        BoxTextRaw(NULL);
        return;
    }
    w = WrapText(str);
    end = LineAt(w, BOX_LINES);
    for (k = 0; w + k < end && k < (s32)sizeof(two) - 1; k++)
        two[k] = w[k];
    if (k > 0 && two[k - 1] == '\n')
        k--;
    two[k] = '\0';
    BoxTextRaw(two);
}

/* A line in the message box: `wait` frames (A skips after 20), or until A.
 * A line wrapped to more than two shows them two at a time. */
static void SayOne(const u8 *str, s32 wait)
{
    u8 rest[400];
    s32 f, k;
    const u8 *more;

    for (;;) {
        BoxText(str);
        more = LineAt(sWrapped, BOX_LINES);
        for (f = 0; wait == 0 || f < wait; f++) {
            Frame();
            if (f >= 20 && (gRealInputs.pressed & A_BUTTON))
                break;
        }
        if (*more == '\0')
            break;
        for (k = 0; more[k] != '\0' && k < (s32)sizeof(rest) - 1; k++)
            rest[k] = more[k];
        rest[k] = '\0';
        str = rest;
    }
}

/* EoS's lines: their pages, one after the other */
static void Say(const u8 *const *pages, s32 wait)
{
    for (; *pages != NULL; pages++)
        SayOne(*pages, wait);
}

static void SpeciesName(u8 *dst, s32 visitor)
{
    CopyMonsterNameToBuffer(dst, sSentryVisitors[visitor].species);
}

static void PrintPanels(void)
{
    s32 i, x, y;
    u8 name[64];

    CallPrepareTextbox_8008C54(WIN_PANELS);
    sub_80073B8(WIN_PANELS);
    for (i = 0; i < 4; i++) {
        s32 w;

        PanelXY(i, &x, &y);
        SpeciesName(name, sSentry.choice[i]);
        w = GetStringLineWidth(name);
        PrintStringOnWindow(x + (w < PANEL_W ? (PANEL_W - w) / 2 : 0), y - PANEL_Y + NAME_Y, name, WIN_PANELS, 0);
    }
    sub_80073E0(WIN_PANELS);
}

/* ---------------------------------------------------------------- the rounds */

static bool8 IsGrovyle(s32 v)
{
    return sSentryVisitors[v].species == MONSTER_GROVYLE;
}

static s32 PickVisitor(bool8 fresh)
{
    s32 v;

    do {
        v = RandInt(SENTRY_VISITORS);
    } while (IsGrovyle(v) || (fresh && (sSentry.used[v >> 4] & (1 << (v & 15)))));
    return v;
}

static void LoadRound(void)
{
    struct SentryState *s = &sSentry;
    s32 i, j, v = PickVisitor(TRUE);

    s->used[v >> 4] |= 1 << (v & 15);
    s->answer = RandInt(4);
    for (i = 0; i < 4; i++) {
        if (i == s->answer) {
            s->choice[i] = v;
            continue;
        }
        while (TRUE) {
            s32 d = PickVisitor(FALSE);
            bool8 dup = (d == v);

            for (j = 0; j < i; j++)
                if (s->choice[j] == d)
                    dup = TRUE;
            if (!dup) {
                s->choice[i] = d;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        /* the face's 5x5 tiles into the top left of its 64x64 OBJ (8 tiles a
         * row): unpacked as one run, then spread out, from the last tile back */
        u8 *dst = (u8 *)(OBJ_VRAM0 + (TILE_FACE + i * 64) * 32);

        CpuClear(dst, 64 * 32);
        LZ77UnCompVram((const u8 *)sFaces + sFaces[1 + s->choice[i]], dst);
        for (j = FACE_TILES - 1; j >= 5; j--)
            CpuCopy(dst + (j / 5 * 8 + j % 5) * 32, dst + j * 32, 32);
        for (j = 0; j < 5; j++)
            CpuClear(dst + (j * 8 + 5) * 32, 3 * 32);
        SetObjPal(PAL_FACE + i, sFacePals + s->choice[i] * 16);
        s->wrong[i] = FALSE;
    }
    LZ77UnCompVram((const u8 *)sFootprints + sFootprints[1 + v], OBJ_VRAM0 + TILE_FOOT * 32);
    s->cursor = 0;
    s->chosen = FALSE;
    s->mark = 0;
    s->showFoot = s->showFaces = FALSE;
    s->timer = ROUND_FRAMES;
}

/* EoS's [kind:]: the visitor's name in place of each %s */
/* fmts[0] with each %s as the visitor's name */
static const u8 *FormatName(const u8 *const *fmts, s32 visitor)
{
    static EWRAM_DATA u8 sFmt[300] = {0};
    u8 name[64];
    const u8 *src = fmts[0];
    s32 n = 0, k;

    SpeciesName(name, visitor);
    while (*src != '\0' && n < (s32)sizeof(sFmt) - 64) {
        if (src[0] == '%' && src[1] == 's') {
            for (k = 0; name[k] != '\0'; k++)
                sFmt[n++] = name[k];
            src += 2;
        }
        else {
            sFmt[n++] = *src++;
        }
    }
    sFmt[n] = '\0';
    return sFmt;
}

static void Format1(const u8 *const *fmts, s32 visitor)
{
    SayOne(FormatName(fmts, visitor), 60);
}

#ifdef SKY_SENTRY_TEXT_TEST
/* A test build (not shipped): every message the mini-game can show, in the
 * box in turn, 3 frames each; gSkySentryTextTest counts them (-1: done) for
 * a host to check that none runs past the box. */
EWRAM_DATA s32 gSkySentryTextTest = 0;

static void TextTestShow(const u8 *str)
{
    gSkySentryTextTest++;
    BoxText(str);
    Frames(3);
}

static void TextTestPages(const u8 *const *pages)
{
    for (; *pages != NULL; pages++)
        TextTestShow(*pages);
}

static void TextTest(void)
{
    static const u8 *const *const sFixed[] = { sInstructions, sHereComes, sWhose, sOutOfTime, sTryAgain,
                                               sComeIn, sRight, sKeepWaiting, sThatllDo };
    s32 i;

    for (i = 0; i < (s32)ARRAY_COUNT(sFixed); i++)
        TextTestPages(sFixed[i]);
    for (i = 0; i < SENTRY_VISITORS; i++) {
        TextTestShow(sSentryVisitors[i].hint0);
        TextTestShow(sSentryVisitors[i].hint1);
        TextTestShow(FormatName(sFootprintIs, i));
        TextTestShow(FormatName(sCorrectIs, i));
    }
    gSkySentryTextTest = -1;
    while (TRUE)
        Frame();
}
#endif

static void PlayRound(void)
{
    struct SentryState *s = &sSentry;
    s32 elapsed;
    bool8 done = FALSE;

    LoadRound();
    PrintPanels();
    Say(sHereComes, 0);
    s->showFoot = TRUE;
    Say(sWhose, 60);
    BoxText(NULL);
    for (elapsed = 0; !done; elapsed++) {
        u16 pressed = gRealInputs.pressed;

        if (elapsed == FACES_AT)
            s->showFaces = TRUE;
        if (elapsed == HINT0_AT)
            BoxText(sSentryVisitors[s->choice[s->answer]].hint0);
        if (elapsed == HINT1_AT)
            BoxText(sSentryVisitors[s->choice[s->answer]].hint1);
        /* the panels are in a row: left and right move the cursor */
        if ((pressed & DPAD_LEFT) && s->cursor > 0) {
            s->cursor--;
            PlayMenuSoundEffect(MENU_SFX_NAVIGATE);
        }
        if ((pressed & DPAD_RIGHT) && s->cursor < 3) {
            s->cursor++;
            PlayMenuSoundEffect(MENU_SFX_NAVIGATE);
        }
        if ((pressed & A_BUTTON) && !s->wrong[s->cursor]) {
            s32 pick = s->cursor;

            PlayMenuSoundEffect(MENU_SFX_ACCEPT);
            s->chosen = TRUE;
            Format1(sFootprintIs, s->choice[pick]);
            if (pick == s->answer) {
                Say(sComeIn, 30);
                s->mark = 1;
                s->markPanel = pick;
                PlaySound(SE_SKY_MINIGAME_OK);   /* EoS: the check and [se_play:0] */
                Say(sRight, 75);
                s->score += POINTS_MAX - elapsed > 0 ? POINTS_MAX - elapsed : 0;
                done = TRUE;
            }
            else {
                s->mark = 2;
                s->markPanel = pick;
                PlaySound(SE_SKY_MINIGAME_NG);   /* EoS: the cross */
                s->wrong[pick] = TRUE;
                s->allRight = FALSE;
                if (s->lives == 0) {
                    /* EoS: "Huh?! Looks wrong to me!", the right answer */
                    Say(sLooksWrong, 50);
                    s->mark = 3;
                    s->markPanel = s->answer;
                    Format1(sCorrectIs, s->choice[s->answer]);
                    done = TRUE;
                }
                else {
                    s->lives--;
                    Say(sTryAgain, 0);
                    s->mark = 0;
                    s->chosen = FALSE;
                    BoxText(NULL);
                }
            }
            continue;
        }
        if (--s->timer <= 0) {
            s->timer = 0;
            s->allRight = FALSE;
            PlaySound(SE_SKY_MINIGAME_NG);   /* EoS: "[se_play:0]Out of time!" */
            Say(sOutOfTime, 75);
            s->mark = 3;
            s->markPanel = s->answer;
            Format1(sCorrectIs, s->choice[s->answer]);
            done = TRUE;
            continue;
        }
        Frame();
    }
    s->showFoot = FALSE;
    s->mark = 0;
    s->chosen = FALSE;
    s->showFaces = FALSE;
    s->timer = ROUND_FRAMES;
    Frames(20);
}

/* EoS's mini-game text is white with a black shadow (measured in melonDS):
 * the text palette's shadow colour (BG 15, slot 8; Red's grey) is black
 * while the game runs. */
#define TEXT_SHADOW_SLOT (15 * 16 + 8)

static void TextShadow(bool8 black)
{
    static const RGB_Struct sBlack = { 0, 0, 0, 0x80 };
    const RGB_Struct *bank = sub_80063B0() == 1 ? &gFontPalette[0] : &gFontPalette[16];

    SetBGPaletteBufferColorArray(TEXT_SHADOW_SLOT, black ? &sBlack : &bank[8]);
}

/* The game's sprites go over the ground's OBJ tiles 512-1023 (the emotes'
 * among them: they showed as black squares in m04a0201) and OBJ palettes
 * 1-3; the ground's are put back when it ends. */
#define SAVED_TILES_START 512
#define SAVED_TILES_SIZE ((1024 - SAVED_TILES_START) * 32)
#define SAVED_PALS 3

static EWRAM_DATA u8 *sSavedTiles = NULL;
static EWRAM_DATA RGB_Array sSavedObjPals[SAVED_PALS * 16] = {0};

static void SaveGround(void)
{
    s32 i;

    sSavedTiles = MemoryAlloc(SAVED_TILES_SIZE, MEMALLOC_GROUP_8);
    if (sSavedTiles != NULL)
        CpuCopy(sSavedTiles, (void *)(OBJ_VRAM0 + SAVED_TILES_START * 32), SAVED_TILES_SIZE);
    for (i = 0; i < SAVED_PALS * 16; i++)
        sSavedObjPals[i] = SkyPaletteFade_GetColor(256 + 16 + i);
}

static void RestoreGround(void)
{
    s32 i;

    if (sSavedTiles != NULL) {
        CpuCopy((void *)(OBJ_VRAM0 + SAVED_TILES_START * 32), sSavedTiles, SAVED_TILES_SIZE);
        MemoryFree(sSavedTiles);
        sSavedTiles = NULL;
    }
    for (i = 0; i < SAVED_PALS * 16; i++)
        sub_8003810(256 + 16 + i, sSavedObjPals[i]);
}

static void Fade(bool8 in)
{
    s32 b, f;

    for (b = 0; b <= 32; b += 2) {
        SetFullscreenArtBrightness((const RGB_Struct *)sBackdropPal, in ? b : 32 - b);
        for (f = 0; f < 2; f++) {
            if (in ? b == 32 : FALSE)
                Frame();
            else
                RunFullscreenArtFrame();
        }
    }
}

/* EoS's rankings of the best sentry sessions (MESSAGE 1752 "Here are the
 * rankings for the top sentry sessions.", 1757 "High Score"), shown before a
 * session. Kept in SKY_SENTRY_SCORES, zero (no session) on a save from
 * before. */
#define RANKS 5

static const u8 sRankTitle[] = _("{CENTER_ALIGN}High Score");
static const u8 sRankPlace[] = _("%d.");
static const u8 sRankScore[] = _("%d");
static const u8 sRankNone[] = _("- - -");
static const u8 sRankIntroText[] = _(" Here are the rankings for the\ntop sentry sessions.");
static const u8 *const sRankIntro[] = { sRankIntroText, NULL };

static const WindowTemplates sRankWindows = {
    .id = {
        [0] = {
            .type = WINDOW_TYPE_NORMAL,
            .pos = { 8, 1 },
            .width = 14,
            .height = 12,
            .totalHeight = 12,
        },
        [WIN_BOX] = {
            .type = WINDOW_TYPE_ONLY_TEXT,
            .pos = { 0, 16 },
            .width = 30,
            .height = 4,
            .totalHeight = 4,
        },
        [2] = WIN_TEMPLATE_DUMMY,
        [3] = WIN_TEMPLATE_DUMMY,
    },
};

static void ShowRankings(void)
{
    u8 text[16];
    s32 i;

    sSentry.hideHud = TRUE;
    ShowWindows(&sRankWindows, TRUE, TRUE);
    CallPrepareTextbox_8008C54(0);
    sub_80073B8(0);
    PrintStringOnWindow(32, 4, sRankTitle, 0, 0);
    for (i = 0; i < RANKS; i++) {
        s32 score = GetScriptVarArrayValue(NULL, SKY_SENTRY_SCORES, i);
        s32 y = 22 + 14 * i;

        sprintfStatic(text, sRankPlace, i + 1);
        PrintStringOnWindow(16, y, text, 0, 0);
        if (score != 0)
            sprintfStatic(text, sRankScore, score);
        PrintStringOnWindow(60, y, score != 0 ? text : sRankNone, 0, 0);
    }
    sub_80073E0(0);
    Say(sRankIntro, 0);
    ShowWindows(&sSentryWindows, TRUE, TRUE);
    sSentry.hideHud = FALSE;
}

/* TRUE when the session beat the best so far (EoS's +4 to the result) */
static bool8 RecordScore(s32 score)
{
    s32 i, j;
    s32 top = GetScriptVarArrayValue(NULL, SKY_SENTRY_SCORES, 0);

    for (i = 0; i < RANKS; i++) {
        if (score > GetScriptVarArrayValue(NULL, SKY_SENTRY_SCORES, i)) {
            for (j = RANKS - 1; j > i; j--)
                SetScriptVarArrayValue(NULL, SKY_SENTRY_SCORES, j,
                                       GetScriptVarArrayValue(NULL, SKY_SENTRY_SCORES, j - 1));
            SetScriptVarArrayValue(NULL, SKY_SENTRY_SCORES, i, score);
            break;
        }
    }
    return top != 0 && score > top;
}

s32 SkySentryDuty_Play_Async(s32 mode)
{
    struct SentryState *s = &sSentry;
    u32 savedLayers = (REG_DISPCNT >> 8) & 0x1F;
    s32 result, i;
    bool8 record;

    (void)mode;
    SkySceneSkip_Stop();
    for (i = 0; i < (s32)ARRAY_COUNT(s->used); i++)
        s->used[i] = 0;
    s->round = 0;
    s->lives = LIVES;
    s->score = 0;
    s->allRight = TRUE;
    s->hideHud = FALSE;
    s->timer = ROUND_FRAMES;
    s->cursor = 0;
    s->chosen = FALSE;
    s->mark = 0;
    s->showFoot = s->showFaces = FALSE;

    SaveGround();
    LoadFullscreenArt(sBackdropGfx);
    SetFullscreenArtBrightness((const RGB_Struct *)sBackdropPal, 0);
    ShowWindows(&sSentryWindows, TRUE, TRUE);
    TextShadow(TRUE);
    CpuCopy(OBJ_VRAM0 + TILE_UI * 32, sUi, sizeof(sUi) < 96 * 32 ? sizeof(sUi) : 96 * 32);
    SetObjPal(PAL_UI, sUiPal);
    {
        static const u16 sFootPal[16] = { 0, 0 };   /* EoS's footprints are black */
        SetObjPal(PAL_FOOT, sFootPal);
    }
    REG_DISPCNT |= DISPCNT_OBJ_ON;
    FadeInNewBGM_(MUS_SKY_THE_GATEKEEPERS, 30);
    Fade(TRUE);
#ifdef SKY_SENTRY_TEXT_TEST
    TextTest();
#endif
    ShowRankings();
    Say(sInstructions, 0);
    for (s->round = 0; s->round < ROUNDS; s->round++)
        PlayRound();
    if (s->allRight)
        s->score += PERFECT_BONUS;
    record = RecordScore(s->score);
    s->round = ROUNDS - 1;
    PlaySound(SE_SKY_DIGLETT_POP);   /* EoS: "[se_play:0]Sorry to keep you waiting." */
    Say(sKeepWaiting, 0);
    Say(sThatllDo, 0);
    FadeOutBGM_(30);
    BoxText(NULL);
    Fade(FALSE);

    if (s->allRight)
        result = 3;
    else if (s->score > 7000)
        result = 2;
    else if (s->score > 4000)
        result = 1;
    else
        result = 0;
    if (record)
        result += 4;   /* Chatot: "You've beaten the previous high score!" */

    TextShadow(FALSE);
    UnloadFullscreenArt();
    RestoreGround();
    SetBGOBJEnableFlags(~savedLayers & 0x1F);
    return result;
}

#endif /* SKY_STORY */
