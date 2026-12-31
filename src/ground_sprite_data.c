#include "global.h"
#include "globaldata.h"
#include "ground_sprite_data.h"

const char *const gUnknown_81178F4[] = {
    "flag00c",
    "flag01c",
    "flag02c",
    "flag03c",
    "flag04c",
    "flag05c",
    "flag06c",
    "flag07c",
    "flag08c",
    "flag09c",
    "flag10c",
    "flag11c",
    "flag12c",
    "flag13c",
    "flag14c",
    "flag15c",
    "flag16c",
    "flag100c",
    "flag101c",
    "flag102c",
    "flag103c",
    "flag104c",
    "flag105c",
    "flag106c",
    "flag107c",
    "flag108c",
    "flag109c",
    "flag110c",
    "flag111c",
    "flag112c",
    "flag113c",
    "flag114c",
    "titleopc",
    "titlebgc",
    "stoneimc",
    "stairs01c",
    "sign01c",
#ifdef SKY_STORY
    "totempole1c", /* 37: 0x125 */
    "totempole2c", /* 38: 0x126 */
    "dinnerc",     /* 39: 0x127 */
    "pearlc",      /* 40: 0x128 */
    "totempole3c", /* 41: 0x129 */
    "dojowarpc",   /* 42: 0x12A */
    "timegearc",   /* 43: 0x12B */
    "crumblingrockc", /* 44: 0x12C */
    "timegearglowc", /* 45: 0x12D */
    "splashc",     /* 46: 0x12E */
    "leafc",       /* 47: 0x12F */
    "geyserc",     /* 48: 0x130 */
    "appletreec",  /* 49: 0x131 */
    "campsparklec", /* 50: 0x132 */
    "runestonec",  /* 51: 0x133 */
    "sharpedoboulderc", /* 52: 0x134 */
    "lakelight1c", /* 53: 0x135 */
    "lakewaterc", /* 54: 0x136 */
    "skullgasc", /* 55: 0x137 */
    "steam2c", /* 56: 0x138 */
    "steam3c", /* 57: 0x139 */
    "ampsparksc", /* 58: 0x13A */
    "ampgearc", /* 59: 0x13B */
    "guildletterc", /* 60: 0x13C */
    "projp1c", /* 61: 0x13D */
    "cafestairsc", /* 62: 0x13E */
    "bidoofdiaryc", /* 63: 0x13F */
    "sunfloradiaryc", /* 64: 0x140 */
    "primaldialgac", /* 65: 0x141 */
    "stockaderopesc", /* 66: 0x142 */
    "stockadeslashc", /* 67: 0x143 */
    "spiritswirlc", /* 68: 0x144 */
    "oddkeystonec", /* 69: 0x145 */
    "passageoftimec", /* 70: 0x146 */
    "celebilightc", /* 71: 0x147 */
    "dialgashadowc", /* 72: 0x148 */
    "dialgachargec", /* 73: 0x149 */
    "passageglowc", /* 74: 0x14A */
    "springac", /* 75: 0x14B */
    "springdc", /* 76: 0x14C */
    "bluffac", /* 77: 0x14D */
    "bluffviewc", /* 78: 0x14E */
    "lapraswakec", /* 79: 0x14F */
    "voyageac", /* 80: 0x150 */
    "voyagebc", /* 81: 0x151 */
    "moonseaac", /* 82: 0x152 */
    "moonseabc", /* 83: 0x153 */
    "shipac", /* 84: 0x154 */
    "shipbc", /* 85: 0x155 */
    "pitac", /* 86: 0x156 */
    "pitbc", /* 87: 0x157 */
    "v24p01a1c", /* 88: 0x158 */
    "v24p02a1c", /* 89: 0x159 */
    "v24p03a1c", /* 90: 0x15A */
    "v24p04a1c", /* 91: 0x15B */
    "v24p05a1c", /* 92: 0x15C */
    "v24p06a1c", /* 93: 0x15D */
    "d28p32a1c", /* 94: 0x15E */
    "d28p33a4c", /* 95: 0x15F */
    "d30p33a4c", /* 96: 0x160 */
    "d28p33a2c", /* 97: 0x161 */
    "d28p33a3c", /* 98: 0x162 */
    "d28p33a6c", /* 99: 0x163 */
    "d28p33a7c", /* 100: 0x164 */
    "d28p33a8c", /* 101: 0x165 */
    "d28p34a1c", /* 102: 0x166 */
    "d28p34a2c", /* 103: 0x167 */
    "d28p34a3c", /* 104: 0x168 */
    "p12p01a1c", /* 105: 0x169 */
    "v25p03a1c", /* 106: 0x16A */
    "d01p11b2c", /* 107: 0x16B */
    "d01p11b3c", /* 108: 0x16C */
    "d30p33a5c", /* 109: 0x16D */
    "v25p04a1c", /* 110: 0x16E */
    "v25p04a2c", /* 111: 0x16F */
    "v26p04a1c", /* 112: 0x170 */
    "v26p04a2c", /* 113: 0x171 */
    "v26p05a1c", /* 114: 0x172 */
    "v26p07a1c", /* 115: 0x173 */
    "v26p10a1c", /* 116: 0x174 */
    "d31p31a1c", /* 117: 0x175 */
    "p14p01a1c", /* 118: 0x176 */
    "peakprop1c", /* 119: 0x177 */
    "peakfirec", /* 120: 0x178 */
    "iceblockc", /* 121: 0x179 */
    "seaeggc", /* 122: 0x17A */
    "aegisexitc", /* 123: 0x17B */
    "aegismarkicec", /* 124: 0x17C */
    "aegismark2c", /* 125: 0x17D */
    "aegisobj3c", /* 126: 0x17E */
    "aegisobj4c", /* 127: 0x17F */
    "aegisobj5c", /* 128: 0x180 */
    "aegisstairsc", /* 129: 0x181 */
    "statue3c", /* 130: 0x182 */
    "statue5c", /* 131: 0x183 */
#endif
    NULL
};

const struct GroundObjectKind gGroundObjectKinds[] = {
    { -1, 0x000, NULL }, // many dummy/unused entries
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },

    { 1, 0x100, "flag00p" },
    { 1, 0x100, "flag00p" },
    { 1, 0x101, "flag01p" },
    { 1, 0x102, "flag02p" },
    { 1, 0x103, "flag03p" },
    { 1, 0x104, "flag04p" },
    { 1, 0x105, "flag05p" },
    { 1, 0x106, "flag06p" },
    { 1, 0x107, "flag07p" },
    { 1, 0x108, "flag08p" },
    { 1, 0x109, "flag09p" },
    { 1, 0x10A, "flag10p" },
    { 1, 0x10B, "flag11p" },
    { 1, 0x10C, "flag12p" },
    { 1, 0x10D, "flag13p" },
    { 1, 0x10E, "flag14p" },
    { 1, 0x10F, "flag15p" },
    { 1, 0x110, "flag16p" },
    { 1, 0x111, "flag100p" },
    { 1, 0x112, "flag101p" },
    { 1, 0x113, "flag102p" },
    { 1, 0x114, "flag103p" },
    { 1, 0x115, "flag104p" },
    { 1, 0x116, "flag105p" },
    { 1, 0x117, "flag106p" },
    { 1, 0x118, "flag107p" },
    { 1, 0x119, "flag108p" },
    { 1, 0x11A, "flag109p" },
    { 1, 0x11B, "flag110p" },
    { 1, 0x11C, "flag111p" },
    { 1, 0x11D, "flag112p" },
    { 1, 0x11E, "flag113p" },
    { 1, 0x11F, "flag114p" },
    { 6, 0x120, "titleop1" },
    { 1, 0x120, "titleop2" },
    { 4, 0x121, "titlebg1" },
    { 1, 0x006, "npc01p" },
    { 1, 0x006, "npc02p" },
    { 1, 0x005, "npc03p" },
    { 1, 0x006, "npc04p" },
    { 1, 0x000, "item01p" },
    /* Shared stairs01c palette (0x100|35) — one extend slot for stairs+sign. */
    { 1, 0x123, "stairs01p" },
    { 1, 0x123, "sign01p" },
#ifdef SKY_STORY
    /* Explorers of Sky demake: the Relic Fragment (EoS GROUND/g01p01a1.wan), shared palette 5. */
    { 1, 0x005, "relicfragmentp" },
    /* The guild's totem poles (EoS GROUND/t01p01a1.wan, t01p01a3.wan): 32x64,
     * two 16-tile units each, each on its own EoS palette (extend slots). */
    { 2, 0x125, "totempole1p" },
    { 2, 0x126, "totempole2p" },
    /* Chapter 2 (documentation/Features/SkyChapter2.md). The guild's gate
     * (GROUND/g01p01a3.wan, 32x32 + 32x16) shows beside both totem poles, so
     * it shares totem pole 2's palette instead of taking a third extend slot. */
    { 2, 0x126, "guildgatep" },
    /* The Exploration Team Kit (GROUND/g01p05a1.wan): shared palette 4. */
    { 1, 0x004, "teamkitp" },
    /* The mess hall's dinner (GROUND/g01p06b1.wan) and the pearl at the end of
     * Drenched Bluff (GROUND/d02p31a1.wan), each on its own EoS palette. */
    { 1, 0x127, "dinnerp" },
    { 1, 0x128, "pearlp" },
    /* Chapter 3 (documentation/Features/SkyChapter3.md). The Outlaw Notice
     * Board's flipping panel (GROUND/g01p03a1.wan, 20 tiles): shared palette 6. */
    { 2, 0x006, "outlawpanelp" },
    /* Azurill's apple (GROUND/p03p02a1.wan): shared palette 8. */
    { 1, 0x008, "applep" },
    /* Treasure Town's other two totem poles (GROUND/t01p01a2.wan, t01p01a4.wan)
     * show beside totem pole 2 (t01p01a3), so they share one extend palette
     * made for both (convert ... --merge-palette). */
    { 2, 0x129, "totempole3p" },
    { 3, 0x129, "totempole4p" },
    /* Marowak Dojo's warp (GROUND/t01p04a1.wan, 72 tiles), its own EoS palette. */
    { 5, 0x12A, "dojowarpp" },
    /* The visions: the Outlaw Notice Board's panel seen from behind and
     * Dugtrio's hole (GROUND/v03p03a1.wan, v03p03a2.wan: shared palettes 4, 1),
     * the Time Gear and its glow (v03p06a1.wan and v03p06a2.wan, 120 tiles,
     * each on its own palette, which src/sky_time_gear.c cycles through the
     * WANs' four palette rows as EoS does) and the crumbling rock
     * (v03p11a1.wan, its own palette). */
    { 3, 0x004, "boardbackp" },
    { 2, 0x001, "dugtrioholep" },
    { 1, 0x12B, "timegearp" },
    { 8, 0x12D, "timegearglowp" },
    { 2, 0x12C, "crumblingrockp" },
    /* Chapter 5 (documentation/Features/SkyChapter5.md): the splash at the
     * waterfall (GROUND/d04p11a1.wan, 64 tiles), the vision's leaf
     * (v05p02a1.wan) and the Hot Spring's geyser (v05p03a1.wan, 160 tiles),
     * each on its own EoS palette. */
    { 4, 0x12E, "splashp" },
    { 1, 0x12F, "leafp" },
    { 10, 0x130, "geyserp" },
    /* Chapter 6b (documentation/Features/SkyChapter6b.md): the Perfect Apple
     * tree's crown (GROUND/d05p31a1.wan, 224 tiles), on its own EoS palette. */
    { 14, 0x131, "appletreep" },
    /* Chapter 8 (documentation/Features/SkyChapter8.md): the base camp's
     * sparkle (GROUND/d08p11a1.wan) and the rune stone beyond Foggy Forest
     * (p03p01a1.wan, 120 tiles; p03p02a2.wan, the same stone at rest, 104
     * tiles, on its palette): VRAM in 16-tile units, so a smaller size let
     * the next sprite's tiles (Corphish's) overwrite the statue's face. */
    { 1, 0x132, "campsparklep" },
    { 8, 0x133, "runestonep" },
    { 7, 0x133, "runestonestillp" },
    /* Sharpedo Bluff's greenery over the cave (GROUND/h01p99d1.wan), on its own
     * EoS palette (Red's shared ones turn its leaves orange). */
    { 3, 0x134, "sharpedoboulderp" },
    /* Fogbound Lake: a light (m10a1202) (EoS GROUND/v10p01c1.wan) */
    { 1, 0x135, "lakelight1p" },
    /* Fogbound Lake: a light (EoS GROUND/v10p01c2.wan) */
    { 1, 0x135, "lakelight2p" },
    /* Fogbound Lake: a light (EoS GROUND/v10p01c3.wan) */
    { 1, 0x135, "lakelight3p" },
    /* Fogbound Lake: the water over the Time Gear (m10a1209) (EoS GROUND/v10p03c1.wan) */
    { 9, 0x136, "lakewaterp" },
    /* Team Skull's gas (m10a0301) (EoS GROUND/g01p03a2.wan) */
    { 6, 0x137, "skullgasp" },
    /* Steam Cave: a steam vent (EoS GROUND/d09p11a2.wan) */
    { 1, 0x138, "steam2p" },
    /* Steam Cave: a steam vent (EoS GROUND/d09p11a3.wan) */
    { 1, 0x139, "steam3p" },
    /* Amp Clearing: the sparks around the Time Gear (m12a0801) (EoS GROUND/d12p41a1.wan) */
    { 7, 0x13A, "ampsparksp" },
    /* Amp Clearing: the Time Gear (m12a0801) (EoS GROUND/d12p41a2.wan) */
    { 1, 0x13B, "ampgearp" },
    /* the guild's gate: a letter (m12a0102) (EoS GROUND/g01p01a2.wan), shared
     * palette 5 (the totem poles take both extend slots) */
    { 1, 0x005, "guildletterp" },
    /* Crystal Cave: a crystal, blue (EoS GROUND/d16p31a2.wan) */
    { 2, 0x003, "crystalbluep" },
    /* Crystal Cave: a crystal, purple (EoS GROUND/d16p31a3.wan) */
    { 2, 0x007, "crystalpurplep" },
    /* Crystal Cave: a crystal, red (EoS GROUND/d16p31a4.wan) */
    { 2, 0x001, "crystalredp" },
    /* Crystal Cave: a crystal, orange (EoS GROUND/d16p31a5.wan) */
    { 2, 0x006, "crystalorangep" },
    /* Crystal Cave: a crystal, yellow (EoS GROUND/d16p31a6.wan) */
    { 2, 0x004, "crystalyellowp" },
    /* Crystal Cave: a crystal, green (EoS GROUND/d16p31a7.wan) */
    { 2, 0x008, "crystalgreenp" },
    /* Crystal Cave: a crystal's glow as it changes (EoS GROUND/d16p31a8.wan) */
    { 1, 0x001, "crystalglowp" },
    /* Crystal Cave: the middle crystal (m15a0601) (EoS GROUND/d16p31a9.wan) */
    { 10, 0x000, "crystalwayp" },
    /* Crystal Cave, a view: m15a0602 (EoS GROUND/v15p01a1.wan) */
    { 2, 0x005, "crystalview1p" },
    /* Crystal Cave, a view: m15a0602 (EoS GROUND/v15p01a2.wan) */
    { 4, 0x005, "crystalview2p" },
    /* Crystal Cave, a view: m15a0602 (EoS GROUND/v15p01a3.wan) */
    { 3, 0x002, "crystalview3p" },
    /* Crystal Cave, a view: m15a0602 (EoS GROUND/v15p01a4.wan) */
    { 18, 0x00A, "crystalview4p" },
    /* the camps' Kangaskhan Rock (EoS monster.md 554: actors OBJECT001 / OBJECT002) */
    { 1, 0x005, "kangaskhanrockp" },
    /* Spinda's Project P slide show (EoS s30a0303), picture 1 (EoS GROUND/s14p01a1.wan) */
    { 15, 0x13D, "projp1p" },
    /* Spinda's Project P slide show (EoS s30a0303), picture 2 (EoS GROUND/s14p01a2.wan) */
    { 15, 0x13D, "projp2p" },
    /* Spinda's Project P slide show (EoS s30a0303), picture 3 (EoS GROUND/s14p01a3.wan) */
    { 15, 0x13D, "projp3p" },
    /* Spinda's Project P slide show (EoS s30a0303), picture 4 (EoS GROUND/s14p01a4.wan) */
    { 1, 0x13D, "projp4p" },
    /* the crossroads' Assembly Post sign in front of the watering hole
     * (EoS P01P01A layer 7, GROUND/p01p01a1.wan; the "cafestairs" ornament) */
    { 2, 0x13E, "cafestairsp" },
    /* Bidoof's diary, in his room (EoS GROUND/g01p10a1.wan) */
    { 1, 0x13F, "bidoofdiaryp" },
    /* Sunflora's diary, in her room (EoS GROUND/g01p09a1.wan) */
    { 1, 0x140, "sunfloradiaryp" },
    /* Treasure Town: the Dimensional Hole (m16a0701) (EoS GROUND/t01p01a5.wan): shared palette 9
     * (the town square's totem poles hold both extend slots). */
    { 5, 0x009, "dimensionalholep" },
    /* Primal Dialga in the dark (m17a0103) (EoS GROUND/p05p01a1.wan) */
    { 9, 0x141, "primaldialgap" },
    /* the stockade: the ropes round a prisoner (m17a0302) (EoS GROUND/p05p03a1.wan) */
    { 2, 0x142, "stockaderopesp" },
    /* the stockade: the Sableye's Fury Swipes (m17a0302) (EoS GROUND/p05p03a2.wan) */
    { 2, 0x143, "stockadeslashp" },
    /* the spirits swirling round the keystone (m18b1101) (EoS GROUND/d21p41a1.wan) */
    { 1, 0x144, "spiritswirlp" },
    /* the Odd Keystone (m18b0902) (EoS GROUND/d21p41a2.wan) */
    { 1, 0x145, "oddkeystonep" },
    /* the Passage of Time (m19b1001) (EoS GROUND/p09p01a1.wan) */
    { 6, 0x146, "passageoftimep" },
    /* Celebi's light round the team (m19b1007) (EoS GROUND/p09p01a2.wan) */
    { 3, 0x147, "celebilightp" },
    /* Primal Dialga on the cliff, roaring (m19b1001) (EoS GROUND/v19p02a1.wan) */
    { 13, 0x148, "dialgashadowp" },
    /* Primal Dialga's charge (m19b1007) (EoS GROUND/v19p05a1.wan) */
    { 2, 0x149, "dialgachargep" },
    /* the rings pulsing out of the Passage of Time (EoS SetEffect 640) */
    { 6, 0x14A, "passageglowp" },
    /* the beach sparkle (EoS GROUND/p26p01a1.wan) */
    { 1, 0x14B, "springap" },
    /* the beach (m20a0101) (EoS GROUND/p26p01a2.wan) */
    { 1, 0x14B, "springbp" },
    /* the beach (m20a0101) (EoS GROUND/p26p01a3.wan) */
    { 1, 0x14B, "springcp" },
    /* the beach (m20a0101) (EoS GROUND/p20p01a2.wan) */
    { 2, 0x14C, "springdp" },
    /* the bluff at night (EoS GROUND/h02p99c1.wan) */
    { 2, 0x14D, "bluffap" },
    /* the bluff at night (EoS GROUND/h02p99c2.wan) */
    { 2, 0x14D, "bluffbp" },
    /* the view from the bluff (EoS GROUND/v21p02a1.wan) */
    { 2, 0x14E, "bluffviewp" },
    /* Chapter 18: v22p01a1 (the crossing) (EoS GROUND/v22p01a1.wan) */
    { 2, 0x14F, "lapraswakep" },
    /* Chapter 18: v22p02a1 (the crossing) (EoS GROUND/v22p02a1.wan) */
    { 4, 0x150, "voyageap" },
    /* Chapter 18: v22p02a2 (the crossing) (EoS GROUND/v22p02a2.wan) */
    { 2, 0x151, "voyagebp" },
    /* Chapter 18: v22p03a1 (the crossing) (EoS GROUND/v22p03a1.wan) */
    { 12, 0x152, "moonseaap" },
    /* Chapter 18: v22p03a2 (the crossing) (EoS GROUND/v22p03a2.wan) */
    { 2, 0x153, "moonseabp" },
    /* Chapter 18: p11p01a2 (EoS GROUND/p11p01a2.wan) */
    { 2, 0x154, "shipap" },
    /* Chapter 18: p11p01a3 (EoS GROUND/p11p01a3.wan) */
    { 1, 0x155, "shipbp" },
    /* Chapter 18: v23p04a1 (EoS GROUND/v23p04a1.wan) */
    { 4, 0x156, "pitap" },
    /* Chapter 18: v23p04a2 (EoS GROUND/v23p04a2.wan) */
    { 1, 0x157, "pitbp" },
    /* chapter 19: the night sea's clouds (EoS GROUND/v24p01a1.wan) */
    { 4, 0x158, "v24p01a1p" },
    /* chapter 19: the night sea (EoS GROUND/v24p01a2.wan) */
    { 9, 0x158, "v24p01a2p" },
    /* chapter 19: the night sea (EoS GROUND/v24p01a3.wan) */
    { 1, 0x158, "v24p01a3p" },
    /* chapter 19: the day sea (EoS GROUND/v24p02a1.wan) */
    { 4, 0x159, "v24p02a1p" },
    /* chapter 19: the day sea (EoS GROUND/v24p02a2.wan) */
    { 9, 0x159, "v24p02a2p" },
    /* chapter 19: Lapras's side (EoS GROUND/v24p03a1.wan) */
    { 2, 0x15A, "v24p03a1p" },
    /* chapter 19: Lapras's side (EoS GROUND/v24p03a2.wan) */
    { 3, 0x15A, "v24p03a2p" },
    /* chapter 19: Lapras's side (EoS GROUND/v24p03a3.wan) */
    { 5, 0x15A, "v24p03a3p" },
    /* chapter 19: the calm sea (EoS GROUND/v24p04a1.wan) */
    { 3, 0x15B, "v24p04a1p" },
    /* chapter 19: the calm sea (EoS GROUND/v24p04a3.wan) */
    { 2, 0x15B, "v24p04a3p" },
    /* chapter 19: the hidden island far off (EoS GROUND/v24p05a1.wan) */
    { 6, 0x15C, "v24p05a1p" },
    /* chapter 19: the hidden island far off (EoS GROUND/v24p05a2.wan) */
    { 2, 0x15C, "v24p05a2p" },
    /* chapter 19: the hidden island far off (EoS GROUND/v24p05a3.wan) */
    { 1, 0x15C, "v24p05a3p" },
    /* chapter 19: the hidden island far off (EoS GROUND/v24p05a4.wan) */
    { 1, 0x15C, "v24p05a4p" },
    /* chapter 19: the hidden island far off (EoS GROUND/v24p05a5.wan) */
    { 1, 0x15C, "v24p05a5p" },
    /* chapter 19: the island cliff (EoS GROUND/v24p06a1.wan) */
    { 1, 0x15D, "v24p06a1p" },
    /* chapter 19: a Temporal Tower object (EoS GROUND/d28p32a1.wan) */
    { 9, 0x15E, "d28p32a1p" },
    /* chapter 19: a Temporal Tower object (EoS GROUND/d28p33a4.wan) */
    { 1, 0x15F, "d28p33a4p" },
    /* chapter 19: a Temporal Tower object (EoS GROUND/d28p33a5.wan) */
    { 1, 0x15F, "d28p33a5p" },
    /* chapter 20: a Temporal Pinnacle object (EoS GROUND/d30p33a4.wan) */
    { 6, 0x160, "d30p33a4p" },
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/d28p33a2.wan) */
    { 9, 0x15F, "d28p33a2p" },    /* d28p33a4c has the same colours: one of Red's two slots */
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/d28p33a3.wan) */
    { 9, 0x162, "d28p33a3p" },
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/d28p33a6.wan) */
    { 10, 0x15F, "d28p33a6p" },   /* redrawn in d28p33a4c's colours: one of Red's two slots */
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/d28p33a7.wan) */
    { 6, 0x164, "d28p33a7p" },
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/d28p33a8.wan) */
    { 4, 0x164, "d28p33a8p" },    /* d28p33a7c has the same colours */
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/d28p34a1.wan) */
    { 2, 0x166, "d28p34a1p" },
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/d28p34a2.wan) */
    { 1, 0x167, "d28p34a2p" },
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/d28p34a3.wan) */
    { 9, 0x168, "d28p34a3p" },
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/p12p01a1.wan) */
    { 5, 0x169, "p12p01a1p" },
    /* chapter 20: a Temporal Tower/Pinnacle object (EoS GROUND/v25p03a1.wan) */
    { 3, 0x16A, "v25p03a1p" },
    /* chapter 21: an ending object (EoS GROUND/d01p11b2.wan) */
    { 1, 0x16B, "d01p11b2p" },
    /* chapter 21: an ending object (EoS GROUND/d01p11b3.wan) */
    { 1, 0x16C, "d01p11b3p" },
    /* chapter 21: an ending object (EoS GROUND/d30p33a5.wan) */
    { 4, 0x16D, "d30p33a5p" },
    /* chapter 21: an ending object (EoS GROUND/v25p04a1.wan) */
    { 1, 0x16E, "v25p04a1p" },
    /* chapter 21: an ending object (EoS GROUND/v25p04a2.wan) */
    { 1, 0x16F, "v25p04a2p" },
    /* chapter 21: an ending object (EoS GROUND/v26p04a1.wan) */
    { 10, 0x170, "v26p04a1p" },
    /* chapter 21: an ending object (EoS GROUND/v26p04a2.wan) */
    { 4, 0x170, "v26p04a2p" },    /* its colours are all in v26p04a1c (one of Red's two slots) */
    /* chapter 21: an ending object (EoS GROUND/v26p05a1.wan) */
    { 2, 0x172, "v26p05a1p" },
    /* chapter 21: an ending object (EoS GROUND/v26p07a1.wan) */
    { 13, 0x173, "v26p07a1p" },
    /* chapter 21: an ending object (EoS GROUND/v26p10a1.wan) */
    { 1, 0x174, "v26p10a1p" },
    /* graduation exam: the clearing's object (EoS GROUND/d31p31a1.wan) */
    { 5, 0x175, "d31p31a1p" },
    /* graduation exam: Luminous Spring's light (EoS GROUND/p14p01a1.wan) */
    { 4, 0x176, "p14p01a1p" },
    /* Sharpedo Bluff: the team's straw beds (EoS GROUND/h02p99a1.wan) */
    { 2, 0x004, "strawbedp" },
    /* Sky Peak station prop (EoS GROUND/d73p28a1.wan) */
    { 3, 0x177, "peakprop1p" },
    /* Sky Peak station prop (EoS GROUND/d73p28a2.wan) */
    { 5, 0x177, "peakprop2p" },
    /* Sky Peak station prop (EoS GROUND/d73p28a3.wan) */
    { 2, 0x177, "peakprop3p" },
    /* Sky Peak station prop (EoS GROUND/d73p28a6.wan) */
    { 2, 0x177, "peakprop4p" },
    /* Sky Peak station prop (EoS GROUND/d73p28a7.wan) */
    { 2, 0x009, "peakprop5p" },
    /* Sky Peak station prop (EoS GROUND/d73p28a8.wan) */
    { 2, 0x177, "peakprop6p" },
    /* Sky Peak station prop (EoS GROUND/d73p28a9.wan) */
    { 1, 0x177, "peakprop7p" },
    /* Sky Peak 8th station campfire (EoS GROUND/p19p02a1.wan) */
    { 2, 0x178, "peakfirep" },
    /* Crevice Cave Pit: Scizor frozen in an ice block (EoS GROUND/d79p41a1.wan) */
    { 4, 0x179, "iceblockp" },
    /* the Surrounded Sea's Egg (EoS GROUND/d34p41a1.wan) */
    { 5, 0x17A, "seaeggp" },
    /* Aegis Cave: EoS d32p14a1 (EoS GROUND/d32p14a1.wan) */
    { 6, 0x17B, "aegisexitp" },
    /* Aegis Cave: EoS d32p44a1 (EoS GROUND/d32p44a1.wan) */
    { 4, 0x17C, "aegismarkicep" },
    /* Aegis Cave: EoS d32p44a2 (EoS GROUND/d32p44a2.wan) */
    { 4, 0x17D, "aegismark2p" },
    /* Aegis Cave: EoS d32p44a3 (EoS GROUND/d32p44a3.wan) */
    { 2, 0x17E, "aegisobj3p" },
    /* Aegis Cave: EoS d32p44a4 (EoS GROUND/d32p44a4.wan) */
    { 2, 0x17F, "aegisobj4p" },
    /* Aegis Cave: EoS d32p44a5 (EoS GROUND/d32p44a5.wan) */
    { 2, 0x180, "aegisobj5p" },
    /* Aegis Cave: the hidden stairway (EoS d32p11a1) (EoS GROUND/d32p11a1.wan) */
    { 1, 0x181, "aegisstairsp" },
#endif
    { -1, 0x000, NULL }
};

// Dummy trailing list
const struct GroundObjectKind gUnknown_8117E8C[] = {
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
    { -1, 0x000, NULL },
};
