// Crash report screen. A fatal error or a hang used to end in a silent reset
// (the softlock watchdog), which says nothing about what went wrong on a
// player's emulator. This draws the reason, where the game was and the return
// addresses on its stack, straight to VRAM, and waits for A.
#include "global.h"
#include "sky_crash_screen.h"
#include "structs/str_dungeon.h"

#define IWRAM_TOP     0x03008000
#define CART_START    0x08000000
#define CART_END      0x0A000000
#define IRQ_SAVED_LR  (*(vu32 *)(IWRAM_TOP - 0x64)) // the BIOS's push of the interrupted pc + 4
#define STACK_TOP     (IWRAM_TOP - 0x100)
#define TEXT_COLOR    0x7FFF
#define BACK_COLOR    0x3000
#define SCALE         2
#define COLUMNS       (DISPLAY_WIDTH / (4 * SCALE))

// 3x5 glyphs, the top row in the highest bits.
static const u16 sDigits[10] = { 0x7B6F, 0x2C97, 0x73E7, 0x73CF, 0x5BC9, 0x79CF, 0x79EF, 0x7249, 0x7BEF, 0x7BCF };
static const u16 sLetters[26] = {
    0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x126A, 0x5BAD, 0x4927, 0x5FED,
    0x6B6D, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7,
};

static u16 Glyph(u8 c)
{
    if (c >= '0' && c <= '9')
        return sDigits[c - '0'];
    if (c >= 'a' && c <= 'z')
        c -= 'a' - 'A';
    if (c >= 'A' && c <= 'Z')
        return sLetters[c - 'A'];
    switch (c) {
    case ':': return 0x0410;
    case '.': return 0x0002;
    case ',': return 0x0014;
    case '_': return 0x0007;
    case '-': return 0x01C0;
    case '/': return 0x12A4;
    case '(': return 0x2922;
    case ')': return 0x224A;
    case '%': return 0x52A5;
    case '=': return 0x0E38;
    case '\'': return 0x2400;
    case ' ': return 0;
    default: return 0x72C2; // ?
    }
}

static EWRAM_DATA u8 sColumn = 0;
static EWRAM_DATA u8 sRow = 0;

static void NewLine(void)
{
    sColumn = 0;
    sRow++;
}

static void Put(u8 c)
{
    vu16 *vram = (vu16 *)VRAM;
    u16 bits;
    s32 x, y, dx, dy;

    if (c == '\n') {
        NewLine();
        return;
    }
    if (c < ' ')
        return;
    if (sColumn >= COLUMNS)
        NewLine();
    if ((sRow + 1) * 6 * SCALE > DISPLAY_HEIGHT)
        return;
    bits = Glyph(c);
    for (y = 0; y < 5; y++) {
        for (x = 0; x < 3; x++) {
            if (!(bits & (1 << (14 - (y * 3 + x)))))
                continue;
            for (dy = 0; dy < SCALE; dy++)
                for (dx = 0; dx < SCALE; dx++)
                    vram[(sRow * 6 * SCALE + 1 + y * SCALE + dy) * DISPLAY_WIDTH + sColumn * 4 * SCALE + 1 + x * SCALE + dx] = TEXT_COLOR;
        }
    }
    sColumn++;
}

static void Print(const u8 *s)
{
    while (*s != '\0')
        Put(*s++);
}

static void PrintHex(u32 value)
{
    s32 shift;

    for (shift = 28; shift >= 0; shift -= 4)
        Put("0123456789ABCDEF"[(value >> shift) & 0xF]);
}

static void PrintNumber(u32 value)
{
    if (value >= 10)
        PrintNumber(value / 10);
    Put('0' + value % 10);
}

// A Thumb return address: the two halfwords before it are a BL. The stack
// also holds stale data in buffers a function has not filled, which is not
// worth a line of the screen.
static bool8 IsReturnAddress(u32 word)
{
    const u16 *code;

    if (!(word & 1) || word < CART_START + 4 || word >= CART_END)
        return FALSE;
    code = (const u16 *)(word - 5);
    return (code[0] & 0xF800) == 0xF000 && (code[1] & 0xF800) == 0xF800;
}

#define FIRST_ADDRESSES 6
#define LAST_ADDRESSES  9

static void NORETURN Show(const u8 *reason, const u8 *file, u32 line, u32 pc)
{
    register u32 *stack asm("sp");
    u32 *p;
    s32 i, found = 0, total = 0, printed = 0;

    REG_IME = 0;
    DmaStop(0);
    DmaStop(1);
    DmaStop(2);
    DmaStop(3);
    REG_SOUNDCNT_X = 0;
    REG_BLDCNT = 0;
    REG_MOSAIC = 0;
    for (i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; i++)
        ((vu16 *)VRAM)[i] = BACK_COLOR;
    REG_DISPCNT = DISPCNT_MODE_3 | DISPCNT_BG2_ON;
    REG_BG2CNT = 0;
    REG_BG2PA = 0x100;
    REG_BG2PB = 0;
    REG_BG2PC = 0;
    REG_BG2PD = 0x100;
    REG_BG2X = 0;
    REG_BG2Y = 0;

    sColumn = sRow = 0;
    Print("THE GAME STOPPED\nPLEASE SEND A PICTURE\n");
    Print(reason);
    NewLine();
    if (file != NULL) {
        Print(file);
        Put(':');
        PrintNumber(line);
        NewLine();
    }
    if (pc != 0) {
        Print("AT ");
        PrintHex(pc);
        NewLine();
    }
    if ((u32)gDungeon >= 0x02000000 && (u32)gDungeon < 0x02040000) {
        Print("DUNGEON ");
        PrintNumber(gDungeon->unk644.dungeonLocation.id);
        Print(" FLOOR ");
        PrintNumber(gDungeon->unk644.dungeonLocation.floor);
        NewLine();
    }
    Print("STACK\n");
    // the innermost addresses, then the outermost: a function with a big frame
    // can fill the middle with stale ones and hide its callers
    for (p = stack; p < (u32 *)STACK_TOP; p++)
        total += IsReturnAddress(*p);
    for (p = stack; p < (u32 *)STACK_TOP; p++) {
        if (!IsReturnAddress(*p))
            continue;
        if (found < FIRST_ADDRESSES || found >= total - LAST_ADDRESSES) {
            PrintHex(*p);
            Put(++printed % 3 ? ' ' : '\n');
        }
        found++;
    }
    Print("A: RESTART");

    while (!(REG_KEYINPUT & A_BUTTON)) {}
    while (REG_KEYINPUT & A_BUTTON) {}
    SoftReset(RESET_ALL);
    while (TRUE) {}
}

void CrashScreen_Softlock(void)
{
    Show("NO RESPONSE FOR 5 SECONDS", NULL, 0, IRQ_SAVED_LR - 4);
}

void CrashScreen_Fatal(const u8 *file, u32 line, const u8 *message)
{
    Show(message, file, line, 0);
}
