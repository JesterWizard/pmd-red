#ifndef GUARD_SKY_STORY_H
#define GUARD_SKY_STORY_H

/*
 * Explorers of Sky demake (opening chapter).
 * Built when the Makefile selects STORY=sky (default for the modern build),
 * which also defines SKY_STORY. See documentation/Features/SkyDemake.md.
 */

/* Extra ground-script NPC kinds (GroundLivesData.kind), appended after the
 * 147 vanilla entries of gGroundLivesTypeData_811E63C. */
#define SKY_LIVES_KIND_FIRST 147
/* Ground object kind of the Relic Fragment (src/ground_sprite_data.c). */
#define SKY_OBJ_RELIC_FRAGMENT 69
/* The guild's totem poles (EoS GROUND/t01p01a1.wan, t01p01a3.wan): kinds past
 * the end of the vanilla gGroundObjectTypes table (see ground_object.c). */
#define SKY_OBJ_TOTEM_POLE_1   70
#define SKY_OBJ_TOTEM_POLE_2   71
/* Chapter 2's objects (documentation/Features/SkyChapter2.md), also past the
 * vanilla table. Their states are directions of group 0, as in EoS's WANs
 * (SELECT_ANIMATION on an object: 1 = 0x800 loops direction 0, 4 = 0x1001
 * plays direction 1 once and holds it, 7-14 = 0x800-0x807 loop direction
 * 0-7): the gate and the Exploration Team Kit rest closed (0) and open (1);
 * the dinner has EoS's five table settings (0-4); the pearl sparkles. */
#define SKY_OBJ_GUILD_GATE      72 /* EoS GROUND/g01p01a3.wan: g01p01b's portcullis */
#define SKY_OBJ_EXPLORATION_KIT 73 /* EoS GROUND/g01p05a1.wan */
#define SKY_OBJ_DINNER          74 /* EoS GROUND/g01p06b1.wan: the mess hall's food */
#define SKY_OBJ_PEARL           75 /* EoS GROUND/d02p31a1.wan: Spoink's pearl */
/* Chapter 3's objects (documentation/Features/SkyChapter3.md, "Sprites"), the
 * same way. The panel: 0 job side, 1 flips to the outlaw side, 2 outlaw side,
 * 3 flips back. The apple: 0-3 EoS's four bounces. The panel seen from behind:
 * 0 at rest, 1 and 2 its two spins. The rest have one state. */
#define SKY_OBJ_OUTLAW_BOARD_PANEL 76 /* EoS GROUND/g01p03a1.wan: g01p03a's flipping panel */
#define SKY_OBJ_APPLE           77 /* EoS GROUND/p03p02a1.wan: Azurill's apple */
#define SKY_OBJ_TOTEM_POLE_3    78 /* EoS GROUND/t01p01a2.wan: Treasure Town's poles */
#define SKY_OBJ_TOTEM_POLE_4    79 /* EoS GROUND/t01p01a4.wan */
#define SKY_OBJ_DOJO_WARP       80 /* EoS GROUND/t01p04a1.wan: Marowak Dojo's warp */
#define SKY_OBJ_BOARD_PANEL_BACK 81 /* EoS GROUND/v03p03a1.wan: the panel from behind */
#define SKY_OBJ_DUGTRIO_HOLE    82 /* EoS GROUND/v03p03a2.wan */
#define SKY_OBJ_TIME_GEAR       83 /* EoS GROUND/v03p06a1.wan */
#define SKY_OBJ_TIME_GEAR_GLOW  84 /* EoS GROUND/v03p06a2.wan */
#define SKY_OBJ_CRUMBLING_ROCK  85 /* EoS GROUND/v03p11a1.wan */
/* chapter 5 (documentation/Features/SkyChapter5.md) */
#define SKY_OBJ_SPLASH          86 /* EoS GROUND/d04p11a1.wan: the splash at the waterfall */
#define SKY_OBJ_LEAF            87 /* EoS GROUND/v05p02a1.wan: the vision's leaf */
#define SKY_OBJ_GEYSER          88 /* EoS GROUND/v05p03a1.wan: the geyser under the Hot Spring */
/* chapter 6b (documentation/Features/SkyChapter6b.md) */
#define SKY_OBJ_APPLE_TREE      89 /* EoS GROUND/d05p31a1.wan: the Perfect Apple tree's crown */
/* chapter 8 (documentation/Features/SkyChapter8.md). The rune stone: 0 at rest,
 * 1 its flash (EoS 18, played once), 2 open (EoS 19). */
#define SKY_OBJ_CAMP_SPARKLE    90 /* EoS GROUND/d08p11a1.wan: a sparkle at the base camp */
#define SKY_OBJ_RUNE_STONE      91 /* EoS GROUND/p03p01a1.wan: the stone with the runes */
#define SKY_OBJ_RUNE_STONE_STILL 92 /* EoS GROUND/p03p02a2.wan: the same, at rest */
/* Sharpedo Bluff (EoS H01P99A): the greenery over the cave's mouth (enter.sse
 * layer 10), there until the team moves in (EoS's chapter 21, after the demo). */
#define SKY_OBJ_SHARPEDO_BOULDER 93 /* EoS GROUND/h01p99d1.wan */
#define SKY_OBJ_LAKE_LIGHT_1     94 /* EoS GROUND/v10p01c1.wan: Fogbound Lake: a light (m10a1202) */
#define SKY_OBJ_LAKE_LIGHT_2     95 /* EoS GROUND/v10p01c2.wan: Fogbound Lake: a light */
#define SKY_OBJ_LAKE_LIGHT_3     96 /* EoS GROUND/v10p01c3.wan: Fogbound Lake: a light */
#define SKY_OBJ_LAKE_WATER       97 /* EoS GROUND/v10p03c1.wan: Fogbound Lake: the water over the Time Gear (m10a1209) */
#define SKY_OBJ_SKULL_GAS        98 /* EoS GROUND/g01p03a2.wan: Team Skull's gas (m10a0301) */
#define SKY_OBJ_STEAM_2          99 /* EoS GROUND/d09p11a2.wan: Steam Cave: a steam vent */
#define SKY_OBJ_STEAM_3          100 /* EoS GROUND/d09p11a3.wan: Steam Cave: a steam vent */
#define SKY_OBJ_AMP_SPARKS       101 /* EoS GROUND/d12p41a1.wan: Amp Clearing: the sparks around the Time Gear (m12a0801) */
#define SKY_OBJ_AMP_TIME_GEAR    102 /* EoS GROUND/d12p41a2.wan: Amp Clearing: the Time Gear (m12a0801) */
#define SKY_OBJ_LETTER           103 /* EoS GROUND/g01p01a2.wan: the guild's gate: a letter (m12a0102) */
#define SKY_OBJ_CRYSTAL_BLUE     104 /* EoS GROUND/d16p31a2.wan: Crystal Cave: a crystal, blue */
#define SKY_OBJ_CRYSTAL_PURPLE   105 /* EoS GROUND/d16p31a3.wan: Crystal Cave: a crystal, purple */
#define SKY_OBJ_CRYSTAL_RED      106 /* EoS GROUND/d16p31a4.wan: Crystal Cave: a crystal, red */
#define SKY_OBJ_CRYSTAL_ORANGE   107 /* EoS GROUND/d16p31a5.wan: Crystal Cave: a crystal, orange */
#define SKY_OBJ_CRYSTAL_YELLOW   108 /* EoS GROUND/d16p31a6.wan: Crystal Cave: a crystal, yellow */
#define SKY_OBJ_CRYSTAL_GREEN    109 /* EoS GROUND/d16p31a7.wan: Crystal Cave: a crystal, green */
#define SKY_OBJ_CRYSTAL_GLOW     110 /* EoS GROUND/d16p31a8.wan: Crystal Cave: a crystal's glow as it changes */
#define SKY_OBJ_CRYSTAL_WAY      111 /* EoS GROUND/d16p31a9.wan: Crystal Cave: the middle crystal (m15a0601) */
#define SKY_OBJ_CRYSTAL_VIEW_1   112 /* EoS GROUND/v15p01a1.wan: Crystal Cave, a view: m15a0602 */
#define SKY_OBJ_CRYSTAL_VIEW_2   113 /* EoS GROUND/v15p01a2.wan: Crystal Cave, a view: m15a0602 */
#define SKY_OBJ_CRYSTAL_VIEW_3   114 /* EoS GROUND/v15p01a3.wan: Crystal Cave, a view: m15a0602 */
#define SKY_OBJ_CRYSTAL_VIEW_4   115 /* EoS GROUND/v15p01a4.wan: Crystal Cave, a view: m15a0602 */
#define SKY_OBJ_KANGASKHAN_ROCK  116 /* EoS monster.md 554 (actors OBJECT001 / OBJECT002): the camps' Kangaskhan Rock */
#define SKY_OBJ_S14P01A1         117 /* EoS GROUND/s14p01a1.wan: Spinda's Project P slide show (EoS s30a0303), picture 1 */
#define SKY_OBJ_S14P01A2         118 /* EoS GROUND/s14p01a2.wan: Spinda's Project P slide show (EoS s30a0303), picture 2 */
#define SKY_OBJ_S14P01A3         119 /* EoS GROUND/s14p01a3.wan: Spinda's Project P slide show (EoS s30a0303), picture 3 */
#define SKY_OBJ_S14P01A4         120 /* EoS GROUND/s14p01a4.wan: Spinda's Project P slide show (EoS s30a0303), picture 4 */
/* EoS P01P01A enter.sse layer 7 (GROUND/p01p01a1.wan): the Assembly Post's
 * sign in front of the crossroads' watering hole, shown from scenario (6, 3)
 * (documentation/Features/SkyChapter3.md). Its asset was generated as the
 * "cafestairs" ornament before it was known what the object was. */
#define SKY_OBJ_ASSEMBLY_SIGN    121
#define SKY_OBJ_BIDOOF_DIARY     122 /* EoS GROUND/g01p10a1.wan: Bidoof's diary, in his room */
#define SKY_OBJ_SUNFLORA_DIARY   123 /* EoS GROUND/g01p09a1.wan: Sunflora's diary, in her room */
#define SKY_OBJ_DIMENSION_HOLE   124 /* EoS GROUND/t01p01a5.wan: Treasure Town: the Dimensional Hole (m16a0701) */
#define SKY_OBJ_PRIMAL_DIALGA    125 /* EoS GROUND/p05p01a1.wan: Primal Dialga in the dark (m17a0103) */
#define SKY_OBJ_STOCKADE_ROPES   126 /* EoS GROUND/p05p03a1.wan: the stockade: the ropes round a prisoner (m17a0302) */
#define SKY_OBJ_STOCKADE_SLASH   127 /* EoS GROUND/p05p03a2.wan: the stockade: the Sableye's Fury Swipes (m17a0302) */
#define SKY_OBJ_SPIRIT_SWIRL     128 /* EoS GROUND/d21p41a1.wan: the spirits round the keystone (m18b1101) */
#define SKY_OBJ_ODD_KEYSTONE     129 /* EoS GROUND/d21p41a2.wan: the Odd Keystone (m18b0902) */
#define SKY_OBJ_PASSAGE_OF_TIME  130 /* EoS GROUND/p09p01a1.wan: the Passage of Time (m19b1001) */
#define SKY_OBJ_CELEBI_LIGHT     131 /* EoS GROUND/p09p01a2.wan: Celebi's light round the team (m19b1007) */
#define SKY_OBJ_DIALGA_SHADOW    132 /* EoS GROUND/v19p02a1.wan: Primal Dialga on the cliff, roaring (m19b1001) */
#define SKY_OBJ_DIALGA_CHARGE    133 /* EoS GROUND/v19p05a1.wan: Primal Dialga's charge (m19b1007) */
#define SKY_OBJ_PASSAGE_GLOW     134 /* the rings pulsing out of the Passage of Time (tools/make_sky_passage_glow.py) */
#define SKY_OBJ_P26P01A1         135 /* EoS GROUND/p26p01a1.wan: the beach sparkle */
#define SKY_OBJ_P26P01A2         136 /* EoS GROUND/p26p01a2.wan: the beach (m20a0101) */
#define SKY_OBJ_P26P01A3         137 /* EoS GROUND/p26p01a3.wan: the beach (m20a0101) */
#define SKY_OBJ_P20P01A2         138 /* EoS GROUND/p20p01a2.wan: the beach (m20a0101) */
#define SKY_OBJ_H02P99C1         139 /* EoS GROUND/h02p99c1.wan: the bluff at night */
#define SKY_OBJ_H02P99C2         140 /* EoS GROUND/h02p99c2.wan: the bluff at night */
#define SKY_OBJ_V21P02A1         141 /* EoS GROUND/v21p02a1.wan: the view from the bluff */
#define SKY_OBJ_V22P01A1         142 /* EoS GROUND/v22p01a1.wan: Chapter 18: v22p01a1 (the crossing) */
#define SKY_OBJ_V22P02A1         143 /* EoS GROUND/v22p02a1.wan: Chapter 18: v22p02a1 (the crossing) */
#define SKY_OBJ_V22P02A2         144 /* EoS GROUND/v22p02a2.wan: Chapter 18: v22p02a2 (the crossing) */
#define SKY_OBJ_V22P03A1         145 /* EoS GROUND/v22p03a1.wan: Chapter 18: v22p03a1 (the crossing) */
#define SKY_OBJ_V22P03A2         146 /* EoS GROUND/v22p03a2.wan: Chapter 18: v22p03a2 (the crossing) */
#define SKY_OBJ_P11P01A2         147 /* EoS GROUND/p11p01a2.wan: Chapter 18: p11p01a2 */
#define SKY_OBJ_P11P01A3         148 /* EoS GROUND/p11p01a3.wan: Chapter 18: p11p01a3 */
#define SKY_OBJ_V23P04A1         149 /* EoS GROUND/v23p04a1.wan: Chapter 18: v23p04a1 */
#define SKY_OBJ_V23P04A2         150 /* EoS GROUND/v23p04a2.wan: Chapter 18: v23p04a2 */
#define SKY_OBJ_V24P01A1         151 /* EoS GROUND/v24p01a1.wan: chapter 19: the night sea's clouds */
#define SKY_OBJ_V24P01A2         152 /* EoS GROUND/v24p01a2.wan: chapter 19: the night sea */
#define SKY_OBJ_V24P01A3         153 /* EoS GROUND/v24p01a3.wan: chapter 19: the night sea */
#define SKY_OBJ_V24P02A1         154 /* EoS GROUND/v24p02a1.wan: chapter 19: the day sea */
#define SKY_OBJ_V24P02A2         155 /* EoS GROUND/v24p02a2.wan: chapter 19: the day sea */
#define SKY_OBJ_V24P03A1         156 /* EoS GROUND/v24p03a1.wan: chapter 19: Lapras's side */
#define SKY_OBJ_V24P03A2         157 /* EoS GROUND/v24p03a2.wan: chapter 19: Lapras's side */
#define SKY_OBJ_V24P03A3         158 /* EoS GROUND/v24p03a3.wan: chapter 19: Lapras's side */
#define SKY_OBJ_V24P04A1         159 /* EoS GROUND/v24p04a1.wan: chapter 19: the calm sea */
#define SKY_OBJ_V24P04A3         160 /* EoS GROUND/v24p04a3.wan: chapter 19: the calm sea */
#define SKY_OBJ_V24P05A1         161 /* EoS GROUND/v24p05a1.wan: chapter 19: the hidden island far off */
#define SKY_OBJ_V24P05A2         162 /* EoS GROUND/v24p05a2.wan: chapter 19: the hidden island far off */
#define SKY_OBJ_V24P05A3         163 /* EoS GROUND/v24p05a3.wan: chapter 19: the hidden island far off */
#define SKY_OBJ_V24P05A4         164 /* EoS GROUND/v24p05a4.wan: chapter 19: the hidden island far off */
#define SKY_OBJ_V24P05A5         165 /* EoS GROUND/v24p05a5.wan: chapter 19: the hidden island far off */
#define SKY_OBJ_V24P06A1         166 /* EoS GROUND/v24p06a1.wan: chapter 19: the island cliff */
#define SKY_OBJ_D28P32A1         167 /* EoS GROUND/d28p32a1.wan: chapter 19: a Temporal Tower object */
#define SKY_OBJ_D28P33A4         168 /* EoS GROUND/d28p33a4.wan: chapter 19: a Temporal Tower object */
#define SKY_OBJ_D28P33A5         169 /* EoS GROUND/d28p33a5.wan: chapter 19: a Temporal Tower object */
#define SKY_OBJ_D30P33A4         170 /* EoS GROUND/d30p33a4.wan: chapter 20: a Temporal Pinnacle object */
#define SKY_OBJ_D28P33A2         171 /* EoS GROUND/d28p33a2.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_D28P33A3         172 /* EoS GROUND/d28p33a3.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_D28P33A6         173 /* EoS GROUND/d28p33a6.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_D28P33A7         174 /* EoS GROUND/d28p33a7.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_D28P33A8         175 /* EoS GROUND/d28p33a8.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_D28P34A1         176 /* EoS GROUND/d28p34a1.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_D28P34A2         177 /* EoS GROUND/d28p34a2.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_D28P34A3         178 /* EoS GROUND/d28p34a3.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_P12P01A1         179 /* EoS GROUND/p12p01a1.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_V25P03A1         180 /* EoS GROUND/v25p03a1.wan: chapter 20: a Temporal Tower/Pinnacle object */
#define SKY_OBJ_D01P11B2         181 /* EoS GROUND/d01p11b2.wan: chapter 21: an ending object */
#define SKY_OBJ_D01P11B3         182 /* EoS GROUND/d01p11b3.wan: chapter 21: an ending object */
#define SKY_OBJ_D30P33A5         183 /* EoS GROUND/d30p33a5.wan: chapter 21: an ending object */
#define SKY_OBJ_V25P04A1         184 /* EoS GROUND/v25p04a1.wan: chapter 21: an ending object */
#define SKY_OBJ_V25P04A2         185 /* EoS GROUND/v25p04a2.wan: chapter 21: an ending object */
#define SKY_OBJ_V26P04A1         186 /* EoS GROUND/v26p04a1.wan: chapter 21: an ending object */
#define SKY_OBJ_V26P04A2         187 /* EoS GROUND/v26p04a2.wan: chapter 21: an ending object */
#define SKY_OBJ_V26P05A1         188 /* EoS GROUND/v26p05a1.wan: chapter 21: an ending object */
#define SKY_OBJ_V26P07A1         189 /* EoS GROUND/v26p07a1.wan: chapter 21: an ending object */
#define SKY_OBJ_V26P10A1         190 /* EoS GROUND/v26p10a1.wan: chapter 21: an ending object */
#define SKY_OBJ_D31P31A1         191 /* EoS GROUND/d31p31a1.wan: graduation exam: the clearing's object */
#define SKY_OBJ_P14P01A1         192 /* EoS GROUND/p14p01a1.wan: graduation exam: Luminous Spring's light */
#define SKY_OBJ_H02P99A1         193 /* EoS GROUND/h02p99a1.wan: Sharpedo Bluff: the team's straw beds */
#define SKY_OBJ_PEAK_PROP_1      194 /* EoS GROUND/d73p28a1.wan: Sky Peak station prop */
#define SKY_OBJ_PEAK_PROP_2      195 /* EoS GROUND/d73p28a2.wan: Sky Peak station prop */
#define SKY_OBJ_PEAK_PROP_3      196 /* EoS GROUND/d73p28a3.wan: Sky Peak station prop */
#define SKY_OBJ_PEAK_PROP_4      197 /* EoS GROUND/d73p28a6.wan: Sky Peak station prop */
#define SKY_OBJ_PEAK_PROP_5      198 /* EoS GROUND/d73p28a7.wan: Sky Peak station prop */
#define SKY_OBJ_PEAK_PROP_6      199 /* EoS GROUND/d73p28a8.wan: Sky Peak station prop */
#define SKY_OBJ_PEAK_PROP_7      200 /* EoS GROUND/d73p28a9.wan: Sky Peak station prop */
#define SKY_OBJ_PEAK_CAMPFIRE    201 /* EoS GROUND/p19p02a1.wan: Sky Peak 8th station campfire */
#define SKY_OBJ_ICE_BLOCK        202 /* EoS GROUND/d79p41a1.wan: Crevice Cave Pit: Scizor frozen in an ice block */
#define SKY_OBJ_SEA_EGG          203 /* EoS GROUND/d34p41a1.wan: the Surrounded Sea's Egg */
#define SKY_OBJ_AEGIS_EXIT       204 /* EoS GROUND/d32p14a1.wan: Aegis Cave: EoS d32p14a1 */
#define SKY_OBJ_AEGIS_MARK_1     205 /* EoS GROUND/d32p44a1.wan: Aegis Cave: EoS d32p44a1 */
#define SKY_OBJ_AEGIS_MARK_2     206 /* EoS GROUND/d32p44a2.wan: Aegis Cave: EoS d32p44a2 */
#define SKY_OBJ_AEGIS_MARK_3     207 /* EoS GROUND/d32p44a3.wan: Aegis Cave: EoS d32p44a3 */
#define SKY_OBJ_AEGIS_MARK_4     208 /* EoS GROUND/d32p44a4.wan: Aegis Cave: EoS d32p44a4 */
#define SKY_OBJ_AEGIS_MARK_5     209 /* EoS GROUND/d32p44a5.wan: Aegis Cave: EoS d32p44a5 */
#define SKY_OBJ_AEGIS_STAIRS     210 /* EoS GROUND/d32p11a1.wan: Aegis Cave: the hidden stairway (EoS d32p11a1) */

#define SKY_LIVES_ZUBAT      147
#define SKY_LIVES_KOFFING    148
#define SKY_LIVES_WIGGLYTUFF 149
#define SKY_LIVES_URSARING2      150 /* NPC_RINGUMA2: the evolved Ursaring (graduation exam) */
#define SKY_LIVES_DIGLETT    151
/* Chapter 2 (documentation/Features/SkyChapter2.md): the guild crew and the
 * Treasure Town folk, on EoS sprites with EoS's ground groups. */
#define SKY_LIVES_CHATOT     152
#define SKY_LIVES_LOUDRED    153
#define SKY_LIVES_DUGTRIO    154
#define SKY_LIVES_SUNFLORA   155
#define SKY_LIVES_BIDOOF     156
#define SKY_LIVES_CHIMECHO   157
#define SKY_LIVES_CORPHISH   158
#define SKY_LIVES_CROAGUNK   159
#define SKY_LIVES_SPOINK     160
#define SKY_LIVES_WURMPLE    161
#define SKY_LIVES_SWELLOW    162
#define SKY_LIVES_PIDGEY     163
#define SKY_LIVES_LEDYBA     164
#define SKY_LIVES_SEEDOT     165
/* Chapter 3 (documentation/Features/SkyChapter3.md): the story's actors, then the
 * Treasure Town, guild and crossroads folk of its free roam. Bidoof's brother and
 * sister (NPC_BIPPA_BRO / _SIS) are SKY_LIVES_BIDOOF. The purple Kecleon brother is
 * Kecleon's sprite on Red's purple-Kecleon palette (10), as Red's kind 71 is. */
#define SKY_LIVES_MARILL         166 /* NPC_MARIRU */
#define SKY_LIVES_AZURILL        167 /* NPC_RURIRI */
#define SKY_LIVES_DROWZEE        168 /* NPC_SURIIPU */
#define SKY_LIVES_KECLEON        169 /* NPC_KAKUREON1 (green) */
#define SKY_LIVES_KECLEON_PURPLE 170 /* NPC_KAKUREON2 */
#define SKY_LIVES_BIBAREL        171 /* NPC_BIIDARU */
#define SKY_LIVES_MAGNEZONE      172 /* NPC_JIBAKOIRU */
#define SKY_LIVES_MAGNEMITE      173 /* NPC_KOIRU */
#define SKY_LIVES_GROVYLE        174 /* NPC_JUPUTORU */
#define SKY_LIVES_DUSKULL        175 /* NPC_YOMAWARU */
#define SKY_LIVES_KANGASKHAN     176 /* NPC_GARUURA */
#define SKY_LIVES_MAROWAK        177 /* NPC_GARAGARA */
#define SKY_LIVES_URSARING       256 /* NPC_RINGUMA */
#define SKY_LIVES_TEDDIURSA      179 /* NPC_HIMEGUMA */
#define SKY_LIVES_VIGOROTH       180 /* NPC_YARUKIMONO */
#define SKY_LIVES_SHUPPET        181 /* NPC_KAGEBOUZU */
#define SKY_LIVES_MURKROW        182 /* NPC_YAMIKARASU */
#define SKY_LIVES_TOGEPI         183 /* NPC_TOGEPII */
#define SKY_LIVES_POLITOED       184 /* NPC_NYOROTONO */
#define SKY_LIVES_POOCHYENA      185 /* NPC_POCHIENA_A, _B, _C */
#define SKY_LIVES_SPINDA         186 /* NPC_PATCHIIRU */
/* a second kind: Red keeps one ground actor a kind (a second one takes the
 * first one's place), and m03a1002 has both Magnemite on screen */
#define SKY_LIVES_MAGNEMITE2     187 /* NPC_KOIRU2 */
/* Chapter 4's free roam (EoS um04 stations): Team AWD in Treasure Town
 * (T01P02A), Wynaut and Wobbuffet at the crossroads (P01P01A). Arbok and Drapion
 * take a body-size-2 ground slot (sub_80A7428, ground_sprite_monster.c). */
#define SKY_LIVES_WEAVILE        188 /* NPC_MANYUURA */
#define SKY_LIVES_ARBOK          189 /* NPC_AABOKKU */
#define SKY_LIVES_DRAPION        190 /* NPC_DORAPION */
#define SKY_LIVES_WYNAUT         191 /* NPC_SOONANO */
#define SKY_LIVES_WOBBUFFET      192 /* NPC_SOONANSU */
/* Chapter 5 (documentation/Features/SkyChapter5.md): the Waterfall Cave's and the
 * Hot Spring's folk, the guild's night; the angry Wigglytuff (NPC_DARK_PUKURIN)
 * is Wigglytuff on his own sprite file, axw40 (ground_sprite_monster.c). */
#define SKY_LIVES_BELLSPROUT       193 /* NPC_MADATSUBOMI */
#define SKY_LIVES_MANKEY           194 /* NPC_MANKII */
#define SKY_LIVES_PRIMEAPE         195 /* NPC_OKORIZARU */
#define SKY_LIVES_PONYTA           196 /* NPC_PONIITA */
#define SKY_LIVES_SANDSLASH        197 /* NPC_SANDOPAN */
#define SKY_LIVES_SCYTHER          198 /* NPC_SUTORAIKU */
#define SKY_LIVES_SLOWPOKE         199 /* NPC_YADON */
#define SKY_LIVES_SLAKOTH          200 /* NPC_NAMAKERO */
#define SKY_LIVES_TORKOAL          201 /* NPC_KOOTASU */
#define SKY_LIVES_ZANGOOSE         202 /* NPC_ZANGUUSU */
#define SKY_LIVES_CAMERUPT         203 /* NPC_BAKUUDA */
#define SKY_LIVES_ELECTIVIRE       204 /* NPC_EREKIBURU */
#define SKY_LIVES_GALLADE          205 /* NPC_ERUREIDO */
#define SKY_LIVES_WIGGLYTUFF_ANGRY 206 /* NPC_DARK_PUKURIN */
#define SKY_LIVES_SKUNTANK         207 /* NPC_SUKATANKU (chapter 6) */
#define SKY_LIVES_MR_MIME         208 /* NPC_BARIYAADO (Spinda's Café) */
#define SKY_LIVES_OCTILLERY       209 /* NPC_OKUTAN (Spinda's Café) */
#define SKY_LIVES_PACHIRISU       210 /* NPC_PACHIRISU (Spinda's Café) */
#define SKY_LIVES_HERACROSS       211 /* NPC_HERAKUROSU (Spinda's Café) */
#define SKY_LIVES_ZIGZAGOON       212 /* NPC_JIGUZAGUMA (Spinda's Café) */
/* Chapter 9 (documentation/Features/SkyChapter9.md): Groudon, Uxie, and
 * Fogbound Lake's Volbeat and Illumise (four of each on screen: a kind each,
 * as SKY_LIVES_MAGNEMITE2) */
#define SKY_LIVES_GROUDON         213 /* NPC_GURAADON */
#define SKY_LIVES_UXIE            214 /* NPC_YUKUSHII */
#define SKY_LIVES_VOLBEAT1        215 /* NPC_BARUBIITO1 */
#define SKY_LIVES_VOLBEAT2        216 /* NPC_BARUBIITO2 */
#define SKY_LIVES_VOLBEAT3        217 /* NPC_BARUBIITO3 */
#define SKY_LIVES_VOLBEAT4        218 /* NPC_BARUBIITO4 */
#define SKY_LIVES_ILLUMISE1       219 /* NPC_IRUMIIZE1 */
#define SKY_LIVES_ILLUMISE2       220 /* NPC_IRUMIIZE2 */
#define SKY_LIVES_ILLUMISE3       221 /* NPC_IRUMIIZE3 */
#define SKY_LIVES_ILLUMISE4       222 /* NPC_IRUMIIZE4 */
/* Chapter 10 (documentation/Features/SkyChapter10.md) */
#define SKY_LIVES_DUSKNOIR        223 /* NPC_YONOWAARU */
#define SKY_LIVES_SNEASEL         224 /* NPC_NYUURA (the Hot Spring, chapter 10) */
/* Chapter 10b (documentation/Features/SkyChapter10b.md): Manectric and its eight
 * Electrike (a kind each, as SKY_LIVES_MAGNEMITE2) */
#define SKY_LIVES_MANECTRIC       225 /* NPC_RAIBORUTO */
#define SKY_LIVES_ELECTRIKE1      226 /* NPC_RAKURAI */
#define SKY_LIVES_ELECTRIKE2      227 /* NPC_RAKURAI2 */
#define SKY_LIVES_ELECTRIKE3      228 /* NPC_RAKURAI3 */
#define SKY_LIVES_ELECTRIKE4      229 /* NPC_RAKURAI4 */
#define SKY_LIVES_ELECTRIKE5      230 /* NPC_RAKURAI5 */
#define SKY_LIVES_ELECTRIKE6      231 /* NPC_RAKURAI6 */
#define SKY_LIVES_ELECTRIKE7      232 /* NPC_RAKURAI7 */
#define SKY_LIVES_ELECTRIKE8      233 /* NPC_RAKURAI8 */
/* Chapter 11's M14 part (documentation/Features/SkyChapter11.md): Mesprit */
#define SKY_LIVES_MESPRIT         234 /* NPC_EMURITTO */
/* Chapter 12 (documentation/Features/SkyChapter12.md): Azelf */
#define SKY_LIVES_AZELF           235 /* NPC_AGUNOMU */
/* Treasure Town's shopkeepers that EoS places from (12, 0) (enter00's layer 99:
 * Chansey Day Care in the square, Xatu Appraisal on the west side) */
#define SKY_LIVES_CHANSEY         236 /* NPC_RAKKII */
#define SKY_LIVES_XATU            237 /* NPC_NEITYIO */
/* The Recycle Shop's big-win dancers (a kind each: one live per kind) */
#define SKY_LIVES_LUDICOLO       238
#define SKY_LIVES_BELLOSSOM      239
#define SKY_LIVES_BELLOSSOM2     240
#define SKY_LIVES_BELLOSSOM3     241
#define SKY_LIVES_BELLOSSOM4     242
/* Chapter 13 (documentation/Features/SkyChapter13.md): Dusknoir's Sableye */
#define SKY_LIVES_SABLEYE1        243 /* NPC_YAMIRAMI1 */
#define SKY_LIVES_SABLEYE2        244 /* NPC_YAMIRAMI2 */
#define SKY_LIVES_SABLEYE3        245 /* NPC_YAMIRAMI3 */
/* Chapter 14 (documentation/Features/SkyChapter14.md): the stockade's six Sableye */
#define SKY_LIVES_SABLEYE4        246 /* NPC_YAMIRAMI4 */
#define SKY_LIVES_SABLEYE5        247 /* NPC_YAMIRAMI5 */
#define SKY_LIVES_SABLEYE6        248 /* NPC_YAMIRAMI6 */
#define SKY_LIVES_SPIRITOMB       249 /* NPC_MIKARUGE: the Sealed Ruin's Spiritomb */
/* Chapter 15 (documentation/Features/SkyChapter15.md) */
#define SKY_LIVES_CELEBI          250 /* NPC_SEREBII: the pink Celebi of the future */
#define SKY_LIVES_LAPRAS          251 /* NPC_RAPURASU: the Lapras that carries the team to the Hidden Land */
/* Chapter 18's Brine Cave: Kabutops and its two Omastar */
#define SKY_LIVES_KABUTOPS        252 /* NPC_KABUTOPUSU */
#define SKY_LIVES_OMASTAR1        253 /* NPC_OMUSUTAA */
#define SKY_LIVES_OMASTAR2        254 /* NPC_OMUSUTAA2 */
/* Chapter 20 (documentation/Features/SkyChapter20.md): Primal Dialga */
#define SKY_LIVES_DARK_DIARUGA    255 /* NPC_DARK_DIARUGA (also NPC_DIARUGA: one kind byte) */
/* Sky Peak (documentation/Features/SkyPeak.md) */
#define SKY_LIVES_SHEIMI           257
#define SKY_LIVES_SHEIMI_FC        258
#define SKY_LIVES_KINOGASSA        259
#define SKY_LIVES_GOORIKII         260
#define SKY_LIVES_KUCHIITO         261
#define SKY_LIVES_DENRYUU          262
#define SKY_LIVES_MASUKIPPA        263
#define SKY_LIVES_MASUKIPPA2       264
#define SKY_LIVES_MASUKIPPA3       265
#define SKY_LIVES_MASUKIPPA4       266
#define SKY_LIVES_MASUKIPPA5       267
#define SKY_LIVES_BETOBETAA        268
#define SKY_LIVES_BETOBETAA2       269
#define SKY_LIVES_BETOBETAA3       270
#define SKY_LIVES_BETOBETAA4       271
#define SKY_LIVES_BETOBETAA5       272
#define SKY_LIVES_BETOBETON        273
#define SKY_LIVES_BETOBETON2       274
#define SKY_LIVES_BETOBETON3       275
#define SKY_LIVES_HAPPINY           276 /* NPC_PINPUKU (Sky Peak's stations) */
#define SKY_LIVES_JUMPLUFF          277 /* NPC_WATAKKO (Sky Peak's stations) */
#define SKY_LIVES_NUMEL             278 /* NPC_DONMERU (Sky Peak's stations) */
#define SKY_LIVES_DELIBIRD          279 /* NPC_DERIBAADO (Sky Peak's stations) */
#define SKY_LIVES_DRIFBLIM          280 /* NPC_FUWARAIDO (Sky Peak's stations) */
#define SKY_LIVES_EXEGGCUTE         281 /* NPC_TAMATAMA (Sky Peak's stations) */
#define SKY_LIVES_PELIPPER          282 /* NPC_PERIPPAA1 (Sky Peak's stations) */
#define SKY_LIVES_YUKIMENOKO        283 /* NPC_YUKIMENOKO (the ice arc) */
#define SKY_LIVES_HASSAMU           284 /* NPC_HASSAMU (the ice arc) */
#define SKY_LIVES_MANAFI            285 /* NPC_MANAFI (the Miracle Sea arc) */
#define SKY_LIVES_PHIONE            286 /* NPC_FIONE1..8 */
#define SKY_LIVES_GYARADOSU         287 /* NPC_GYARADOSU */
#define SKY_LIVES_TODOZERUGA        288 /* NPC_TODOZERUGA (Walrein) */
#define SKY_LIVES_PHIONE2           289 /* NPC_FIONE2: a kind each, one actor per kind */
#define SKY_LIVES_PHIONE3           290 /* NPC_FIONE3: a kind each, one actor per kind */
#define SKY_LIVES_PHIONE4           291 /* NPC_FIONE4: a kind each, one actor per kind */
#define SKY_LIVES_PHIONE5           292 /* NPC_FIONE5: a kind each, one actor per kind */
#define SKY_LIVES_PHIONE6           293 /* NPC_FIONE6: a kind each, one actor per kind */
#define SKY_LIVES_PHIONE7           294 /* NPC_FIONE7: a kind each, one actor per kind */
#define SKY_LIVES_PHIONE8           295 /* NPC_FIONE8: a kind each, one actor per kind */
#define SKY_LIVES_GARDEVOIR           296 /* the Aegis Cave arc */
#define SKY_LIVES_LOPUNNY             297 /* the Aegis Cave arc */
#define SKY_LIVES_MEDICHAM            298 /* the Aegis Cave arc */
#define SKY_LIVES_REGICE              299 /* the Aegis Cave arc */
#define SKY_LIVES_REGIROCK            300 /* the Aegis Cave arc */
#define SKY_LIVES_REGISTEEL           301 /* the Aegis Cave arc */
#define SKY_LIVES_REGIGIGAS           302 /* the Aegis Cave arc */
#define SKY_LIVES_BRONZONG            303 /* the Aegis Cave arc */
#define SKY_LIVES_BRONZONG2           304 /* the Aegis Cave arc */
#define SKY_LIVES_BRONZONG3           305 /* the Aegis Cave arc */
#define SKY_LIVES_BRONZONG4           306 /* the Aegis Cave arc */
#define SKY_LIVES_HITMONLEE           307 /* the Aegis Cave arc */
#define SKY_LIVES_HITMONLEE2          308 /* the Aegis Cave arc */
#define SKY_LIVES_HITMONLEE3          309 /* the Aegis Cave arc */
#define SKY_LIVES_HITMONLEE4          310 /* the Aegis Cave arc */
/* the hall's statues (EoS OBJ_IMAGE_*): the same, drawn in stone grey */
#define SKY_LIVES_REGIGIGAS_STATUE       311
#define SKY_LIVES_BRONZONG_STATUE        312
#define SKY_LIVES_BRONZONG2_STATUE       313
#define SKY_LIVES_BRONZONG3_STATUE       314
#define SKY_LIVES_BRONZONG4_STATUE       315
#define SKY_LIVES_HITMONLEE_STATUE       316
#define SKY_LIVES_HITMONLEE2_STATUE      317
#define SKY_LIVES_HITMONLEE3_STATUE      318
#define SKY_LIVES_HITMONLEE4_STATUE      319
/* Kinds from 256 on: GroundLivesData.kind is a u16 in the sky build, so the
 * next actor takes the next number (SKY_LIVES_KIND_COUNT with it). 178 is free. */
#define SKY_LIVES_KIND_COUNT 173

#ifndef __ASSEMBLER__
#include "global.h"

/* TRUE while Tiny Woods is playing the part of Beach Cave. */
bool8 SkyStory_IsBeachCave(u8 dungeonId);
/* TRUE on the story run, when Beach Cave Pit hosts the Zubat & Koffing fight. */
bool8 SkyStory_IsBeachCaveStoryRun(void);
/* The dungeons the boards' jobs are in now, into out (at most 9); how many. */
s32 SkyStory_JobDungeons(u8 *out);
/* Called after floor data is loaded (SetFloorItemMonsterSpawns). */
void SkyStory_ApplyFloorOverrides(void);
s32 SkyStory_GetBeachCaveFloorCount(void);
u8 SkyStory_RemapDataFloor(u8 dungeonId, u8 floor);
/* Chapter 2: Thunderwave Cave plays the part of Drenched Bluff (EoS dungeon
 * 3): EoS's six floors, wild Pokémon, traps and floor items from mappa_s.bin
 * (src/data/sky_drenched_bluff_floors.h), EoS's tileset and music. */
bool8 SkyStory_IsDrenchedBluff(u8 dungeonId);
/* Chapter 3: Mt. Steel plays Mt. Bristle (EoS dungeon 4, nine floors) on the
 * run entered through SCRIPT_DUNGEON_MT_STEEL, and Mt. Bristle Peak (EoS
 * dungeon 5, Drowzee's fixed floor) on the run entered through
 * SCRIPT_DUNGEON_3 (documentation/Features/SkyChapter3.md, "Mt. Bristle"). */
bool8 SkyStory_IsMtBristle(u8 dungeonId);
bool8 SkyStory_IsMtBristlePeakRun(void);
/* Chapter 5: Sinister Woods plays Waterfall Cave (EoS dungeon 6, eight
 * floors; documentation/Features/SkyChapter5.md, "The dungeon"). */
bool8 SkyStory_IsWaterfallCave(u8 dungeonId);
/* Chapter 6b: Silent Chasm plays Apple Woods (EoS dungeon 7, twelve floors;
 * documentation/Features/SkyChapter6b.md, "The dungeon"). */
bool8 SkyStory_IsAppleWoods(u8 dungeonId);
/* Chapter 7: Mt. Thunder plays Craggy Coast, Mt. Thunder Peak Side Path,
 * Great Canyon Mt. Horn, Lapis Cave Rock Path (EoS dungeons 8-11). */
bool8 SkyStory_IsChapter7Dungeon(u8 dungeonId);
/* Chapter 8's: Mt. Blaze Foggy Forest, Mt. Blaze Peak Forest Path (EoS 12, 13). */
bool8 SkyStory_IsChapter8Dungeon(u8 dungeonId);
bool8 SkyStory_IsChapter9Dungeon(u8 dungeonId);
bool8 SkyStory_IsSteamCavePeak(u8 dungeonId);
/* Chapter 10b's (documentation/Features/SkyChapter10b.md): Mt. Freeze Amp
 * Plains, Mt. Freeze Peak Far Amp Plains, Sky Tower Amp Clearing (EoS 17-19). */
bool8 SkyStory_IsChapter10bDungeon(u8 dungeonId);
bool8 SkyStory_IsAmpClearing(u8 dungeonId);
/* Chapter 11's: Magma Cavern plays Northern Desert (EoS 20). */
bool8 SkyStory_IsChapter11Dungeon(u8 dungeonId);
/* and its M14 part's: Sky Tower Summit plays Quicksand Cave, Uproar Forest
 * Quicksand Pit, Howling Forest Underground Lake (Mesprit; EoS 21-23). */
bool8 SkyStory_IsUndergroundLake(u8 dungeonId);
/* Chapter 12's (documentation/Features/SkyChapter12.md): Stormy Sea plays
 * Crystal Cave, Silver Trench Crystal Crossing, Pitfall Valley Crystal Lake
 * (Grovyle; EoS 24-26). */
bool8 SkyStory_IsChapter12Dungeon(u8 dungeonId);
bool8 SkyStory_IsCrystalLake(u8 dungeonId);
/* Chapter 14's (SkyChapter14.md): Fiery Field plays Chasm Cave, Northwind Field
 * Dark Hill, Solar Cave the Sealed Ruin, Lightning Field its pit, Darknight
 * Relic Spiritomb's floor (EoS 27-31). */
bool8 SkyStory_IsChapter14Dungeon(u8 dungeonId);
bool8 SkyStory_IsSpiritombRoom(u8 dungeonId);
bool8 SkyStory_IsBrinePit(u8 dungeonId);
bool8 SkyStory_IsArcPit(u8 dungeonId);
bool8 SkyStory_IsChapter18Dungeon(u8 dungeonId);
/* Chapter 15's (documentation/Features/SkyChapter15.md): Southern Cavern plays
 * Dusk Forest, Wyvern Hill Deep Dusk Forest (EoS 32, 33). */
bool8 SkyStory_IsChapter15Dungeon(u8 dungeonId);
bool8 SkyStory_IsChapter16Dungeon(u8 dungeonId);
bool8 SkyStory_GoesUp(u8 dungeonId);
/* The sprite slots (16 OBJ tiles each) a species' sprite takes: its body size,
 * or more for an EoS sprite converted uncropped whose poses outgrow it
 * (Dusknoir 3, Mesprit 2). Used where the ground and the dungeon reserve
 * sprite VRAM; the species' body size (team room) stays EoS's. */
s32 SkyStory_SpriteUnits(s32 species, s32 bodySize);
/* GetDungeonFloorCount for a dungeon that plays an EoS dungeon (floors + 1),
 * 0 for any other. */
s32 SkyStory_GetEosFloorCount(u8 dungeonId);
void SkyStory_AddGuestMember(u8 dungeonId);
bool8 SkyStory_IsPeakFight(u8 dungeonId);
/* The ice arc (EoS's S02, documentation/Features/SkyIceArc.md): Red's slots
 * under EoS dungeons 46..49. */
#define SKY_BLIZZARD_ISLAND_DUNGEON DUNGEON_ROCK_PATH
#define SKY_CREVICE_CAVE_DUNGEON    DUNGEON_SNOW_PATH
#define SKY_LOWER_CREVICE_DUNGEON   DUNGEON_MT_FARAWAY
#define SKY_CREVICE_PIT_DUNGEON     DUNGEON_MT_FREEZE_PEAK_2
/* the Miracle Sea arc's (documentation/Features/SkyManaphyArc.md) */
#define SKY_SURROUNDED_SEA_DUNGEON   DUNGEON_PURITY_FOREST
#define SKY_MIRACLE_SEA_DUNGEON      DUNGEON_WISH_CAVE
/* two Red slots hold the four: the Surrounded Sea's is the seabed's from
 * (29, 49), the Miracle Sea's is the deep one with SKY_SEA_FLAG_DEEP
 * ($SCENARIO_MAIN_BIT_FLAG, free after the story) */
#define SKY_DEEP_MIRACLE_SEA_DUNGEON SKY_MIRACLE_SEA_DUNGEON
#define SKY_MIRACLE_SEABED_DUNGEON   SKY_SURROUNDED_SEA_DUNGEON
#define SKY_SEA_FLAG_DEEP            3   /* past the rest stop */
#define SKY_SEA_FLAG_EGG             5   /* the Surrounded Sea crossed */
/* The Aegis Cave arc (EoS's S04, documentation/Features/SkyAegisCave.md): its
 * eight dungeons (EoS 54..61) share Red's Wondrous Sea slot; one bit of
 * SKY_AEGIS_FLAG (a sky script var) picks which.
 * The low bits are EoS's $SCENARIO_MAIN_BIT_FLAG[43..45]: the three doors. */
#define SKY_AEGIS_DUNGEON            DUNGEON_WONDROUS_SEA
#define SCRIPT_DUNGEON_SKY_AEGIS     SCRIPT_DUNGEON_MT_FREEZE_2
#define SKY_AEGIS_FLAG               SKY_AEGIS_VARS
#define SKY_AEGIS_FLAG_DOOR_ICE      0   /* and _ROCK 1, _STEEL 2 */
#define SKY_AEGIS_FLAG_SELECT        8   /* + the SKY_AEGIS_* below */
#define SKY_AEGIS_ICE                0
#define SKY_AEGIS_REGICE             1
#define SKY_AEGIS_ROCK               2
#define SKY_AEGIS_REGIROCK           3
#define SKY_AEGIS_STEEL              4
#define SKY_AEGIS_REGISTEEL          5
#define SKY_AEGIS_PIT                6
#define SKY_AEGIS_REGIGIGAS          7
#define MUS_SKY_AEGIS_CAVE           MUS_FRIEND_AREA_ENCLOSED_ISLAND /* sky_bgm_0056 */
/* The arc's script commands (include/data_script.h, SKY_AEGIS_*). */
bool8 SkyAegis_SubmitStones(s32 door);
void SkyAegis_Select(s32 dungeon);
bool8 SkyAegis_Have(s32 who);
void SkyAegis_Recruit(s32 who);
bool8 SkyStory_IsIceArcDungeon(u8 dungeonId);
/* Sky Peak's climbs (EoS 111..120): one Red dungeon slot, the climb picked by
 * a bit of Red's EVENT_T01P02 (Pokémon Square's flags, unused in the sky
 * build; no save-layout change). */
#define SKY_PEAK_CLIMB_DUNGEON        DUNGEON_UNOWN_RELIC
#define SKY_PEAK_CLIMB_FLAG           EVENT_T01P02
const u8 *SkyStory_GetDungeonName(u8 dungeonId);
ItemId SkyStory_GetExtraFloorItem(s32 category, s32 rand);
/* Called after the floor's item lists are loaded (SetFloorItemMonsterSpawns). */
void SkyStory_ApplyFloorItemOverrides(void);
/* Floor item placement: EoS's guaranteed items take the first normal spots. */
ItemId SkyStory_TakeGuaranteedItem(ItemId itemId);
struct OpenedFile;
void SkyStory_PatchFixedMap(struct OpenedFile *file);
/* EoS Beach Cave dungeon tileset (src/sky_dungeon_tileset.c). Beach Cave's
 * floors keep Lapis Cave's tileset id for game logic (water terrain); the Pit
 * floor borrows Red tileset 64 (a pre-drawn background tileset, no water) and
 * shows the EoS Beach Cave Pit background. The sky ROM has no Red dungeon
 * tilesets: every tileset id draws Beach Cave (0x40+: the Pit background). */
#define SKY_BEACH_CAVE_TILESET 0x2D
#define SKY_BEACH_CAVE_PIT_TILESET 64
/* Drenched Bluff draws EoS tileset 2; its floors use Red tileset 0x2A for game
 * logic (water terrain, Rock camouflage, Nature Power: Rock Slide, as EoS's
 * tileset 2). */
#define SKY_DRENCHED_BLUFF_TILESET 0x2A
/* Mt. Bristle draws EoS tileset 3 on Red's Mt. Steel tileset id 0x27 (Rock
 * camouflage, Nature Power: Rock Slide, no water, as EoS's tileset 3); the
 * peak draws EoS's fixed-floor background 1 (tileset 171) on Red's
 * pre-drawn-background id 0x42 (Rock, Rock Slide, as EoS's 171). */
#define SKY_MT_BRISTLE_TILESET 0x27
#define SKY_MT_BRISTLE_PEAK_TILESET 0x42
/* Waterfall Cave draws EoS tileset 4 on Red's tileset id 0x09 (Rock
 * camouflage, Nature Power: Rock Slide, water terrain, as EoS's tileset 4). */
#define SKY_WATERFALL_CAVE_TILESET 0x09
/* Apple Woods draws EoS tileset 5 on Red's tileset id 0x1D (Grass
 * camouflage, Nature Power: Razor Leaf, no water). */
#define SKY_APPLE_WOODS_TILESET 0x1D
/* Chapter 7's dungeons (documentation/Features/SkyChapter7.md) draw EoS
 * tilesets 6-9 on Red ids picked for their game logic: Craggy Coast 0x23
 * (water terrain), Side Path 0x22, Mt. Horn 0x26, Rock Path 0x28 (Rock
 * camouflage, Nature Power: Rock Slide, no water). */
#define SKY_CRAGGY_COAST_TILESET 0x23
#define SKY_SIDE_PATH_TILESET 0x22
#define SKY_MT_HORN_TILESET 0x26
#define SKY_ROCK_PATH_TILESET 0x28
/* Chapter 8's (documentation/Features/SkyChapter8.md) draw EoS tilesets 10 and
 * 11 on Red ids with Grass camouflage: Foggy Forest 0x0A, Forest Path 0x0E. */
#define SKY_FOGGY_FOREST_TILESET 0x0A
#define SKY_FOREST_PATH_TILESET 0x0E
/* Chapter 9's (documentation/Features/SkyChapter9.md): Steam Cave and Upper
 * Steam Cave draw EoS tileset 12 on Red's Magma Cavern id 0x2E (lava, Rock
 * camouflage); the peak EoS's fixed-floor background 2 (tileset 172) on the
 * pre-drawn background id 0x43. */
#define SKY_STEAM_CAVE_TILESET 0x2E
#define SKY_STEAM_CAVE_PEAK_TILESET 0x43
/* Chapter 10b's (documentation/Features/SkyChapter10b.md): Amp Plains draws EoS
 * tileset 14 on Red id 0x19, Far Amp Plains EoS tileset 15 on 0x1A (Grass
 * camouflage, no water); Amp Clearing EoS's fixed-floor background 3
 * (tileset 173) on the pre-drawn background id 0x44. */
#define SKY_AMP_PLAINS_TILESET 0x19
#define SKY_FAR_AMP_PLAINS_TILESET 0x1A
#define SKY_AMP_CLEARING_TILESET 0x44
/* Chapter 11's (documentation/Features/SkyChapter11.md): Northern Desert draws
 * EoS tileset 17 (1F-7F) on Red id 0x0B and 18 (8F-15F) on 0x15 (Ground
 * camouflage, no water). */
#define SKY_NORTHERN_DESERT_TILESET 0x0B
#define SKY_NORTHERN_DESERT_DEEP_TILESET 0x15
/* and its M14 part's: Quicksand Cave draws EoS tileset 19 on Red id 0x2C,
 * Quicksand Pit 20 on 0x34 (Ground camouflage, no water); Underground Lake EoS's
 * fixed-floor background 4 (tileset 174) on the pre-drawn id 0x45. */
#define SKY_QUICKSAND_CAVE_TILESET 0x2C
#define SKY_QUICKSAND_PIT_TILESET 0x34
#define SKY_UNDERGROUND_LAKE_TILESET 0x45
/* Chapter 12's (documentation/Features/SkyChapter12.md): Crystal Cave draws EoS
 * tileset 22 (B1F-B5F) on Red id 0x2F and 23 (B6F-B11F) on 0x32, Crystal
 * Crossing 24 on 0x31 (water: gDungeonWaterType's sky entry); Crystal Lake EoS's
 * fixed-floor background 5 (tileset 175) on the pre-drawn id 0x47. */
#define SKY_CRYSTAL_CAVE_TILESET 0x2F
#define SKY_CRYSTAL_CAVE_DEEP_TILESET 0x32
#define SKY_CRYSTAL_CROSSING_TILESET 0x31
#define SKY_CRYSTAL_LAKE_TILESET 0x47
/* Chapter 14's (SkyChapter14.md): Chasm Cave, Dark Hill, the Sealed Ruin and
 * its pit, which Spiritomb's floor also draws (EoS tilesets 26-31; EoS shows a
 * painted background, dungeon_bg6, on that floor). */
#define SKY_CHASM_CAVE_TILESET 0x24
#define SKY_CHASM_CAVE_DEEP_TILESET 0x25
#define SKY_DARK_HILL_TILESET 0x29
#define SKY_DARK_HILL_DEEP_TILESET 0x2B
#define SKY_SEALED_RUIN_TILESET 0x33
#define SKY_SEALED_RUIN_PIT_TILESET 0x35
/* Chapter 15's (documentation/Features/SkyChapter15.md): Dusk Forest draws EoS
 * tileset 33 (1F-4F) on Red id 0x1B and 34 (5F-8F) on 0x1C, Deep Dusk Forest 35
 * (1F-6F) on 0x1E and 36 (7F-12F) on 0x1F (all water: gDungeonWaterType's sky
 * entries). */
#define SKY_DUSK_FOREST_TILESET 0x1B
#define SKY_DUSK_FOREST_DEEP_TILESET 0x1C
#define SKY_DEEP_DUSK_FOREST_TILESET 0x1E
#define SKY_DEEP_DUSK_FOREST_DEEP_TILESET 0x1F
/* Chapter 16's (documentation/Features/SkyChapter16.md): Brine Cave draws EoS
 * tileset 37 (B1F-B8F) on Red id 0x20 and 38 (from B9F) on 0x21. */
#define SKY_BRINE_CAVE_TILESET 0x20
/* Chapter 18's Brine Cave, Lower Brine Cave and Brine Cave Pit (a pre-drawn id) */
#define SKY_BRINE_SEA_CAVE_TILESET 0x36
#define SKY_LOWER_BRINE_TILESET 0x37
#define SKY_BRINE_PIT_TILESET 0x46
/* EoS back_SetWeather(11) on the fouled summit: the weather kind
 * src/ground_weather.c draws the cloud-bank layer for, and its BLDALPHA. */
#define SKY_WEATHER_HAZE 17
#define SKY_HAZE_ALPHA 0x0709
#define SKY_PEAK_SUMMIT_TILESET 0x4C   /* EoS 122's fixed-floor background dungeon_bg25 */
/* the climbs' dungeon.bin tilesets are EoS's own numbers (11, 105 ..) */
#define SKY_EOS_PEAK_STATION_TILESET 142   /* EoS 121's dungeon.bin tileset */
/* Chapter 19's (documentation/Features/SkyChapter19.md): the Hidden Land draws
 * EoS tileset 42 on Red id 0x38, the Temporal Tower (Hidden Highland) EoS
 * tileset 43 on 0x39. */
#define SKY_HIDDEN_LAND_TILESET 0x38   /* below 64: ids from 64 up are pre-drawn boss floors */
#define SKY_TEMPORAL_TOWER_TILESET 0x39
#define SKY_TEMPORAL_SUMMIT_TILESET 0x4A   /* EoS 40's fixed-floor background dungeon_bg8 */
/* Chapter 20's (documentation/Features/SkyChapter20.md): EoS tileset 45 on
 * Red id 0x3A, EoS tileset 46 on 0x3C (below 64: ids from 64 up are
 * pre-drawn), EoS 43's fixed-floor background
 * dungeon_bg9 on 0x4B. */
#define SKY_TEMPORAL_MAIN_TILESET 0x3A
#define SKY_TEMPORAL_SPIRE_TILESET 0x3C
#define SKY_TEMPORAL_PINNACLE_TILESET 0x4B
#define SKY_BRINE_CAVE_DEEP_TILESET 0x21
/* The graduation exam (documentation/Features/SkyGraduation.md). */
#define SKY_MYSTIFYING_FOREST_TILESET 0x3B
#define SKY_LUMINOUS_SPRING_TILESET 0x48   /* EoS 45's fixed-floor background dungeon_bg10 */
/* Marowak Dojo: EoS's own dungeon.bin tilesets (the type mazes, Explorer and
 * Final Maze; src/sky_dungeon_tileset.c draws them, the Red id only keeps the
 * terrain/camouflage logic). */
#define SKY_EOS_DOJO_NORMAL_FLY_TILESET 69
#define SKY_EOS_DOJO_DARK_FIRE_TILESET 123
#define SKY_EOS_DOJO_ROCK_WATER_TILESET 109
#define SKY_EOS_DOJO_GRASS_TILESET 74
#define SKY_EOS_DOJO_ELEC_STEEL_TILESET 101
#define SKY_EOS_DOJO_ICE_GROUND_TILESET 88
#define SKY_EOS_DOJO_FIGHT_PSYCH_TILESET 81
#define SKY_EOS_DOJO_POISON_BUG_TILESET 85
#define SKY_EOS_DOJO_DRAGON_TILESET 104
#define SKY_EOS_DOJO_GHOST_TILESET 68
#define SKY_EOS_DOJO_EXPLORER_TILESET 87
#define SKY_EOS_DOJO_FINAL_TILESET 79
/* The EoS dojo tileset drawn for a dungeon, or 0 (non-dojo). */
u8 SkyStory_GetDungeonEosTileset(u8 dungeonId);
void SkyStory_LoadDungeonTileset(struct OpenedFile **paletteFile, struct OpenedFile **animFile, u16 (*cel)[9], u8 *cex);
void SkyStory_LoadGroundDungeonTileset(struct OpenedFile **paletteFile, struct OpenedFile **animFile, void *tiles, void *cel, u8 *cex);
bool8 SkyStory_IsSkyTilesetFile(const struct OpenedFile *file);
void SkyStory_RelocateGridTiles(s32 firstFree);
/* The pre-drawn background chunk of tile (x, y) (sub_80498A8). */
u8 SkyStory_BackgroundChunk(const u8 *emap, s32 x, s32 y);
/* Fixed-room spawn remap: Gengar/Ekans -> Zubat/Koffing; Medicham dropped. */
s16 SkyStory_RemapFixedRoomSpecies(s16 species, u32 code);
struct Entity;
void SkyStory_ApplyFixedRoomBossStats(struct Entity *entity);
/* Dungeon talk with EoS's lines (src/sky_dungeon_talk.c); types as EoS's
 * MESSAGE/tbl_talk.tlk. */
#define SKY_TALK_HEALTHY    0
#define SKY_TALK_HALF_HP    1
#define SKY_TALK_PINCH      2
#define SKY_TALK_LEVEL_UP   3
#define SKY_TALK_TYPE_COUNT 4
struct EntityInfo;
s32 SkyStory_TalkType(struct EntityInfo *info);
u8 SkyStory_TalkEmotion(struct EntityInfo *info);
void SkyStory_TalkLine(u8 *dst, struct Entity *speaker, s32 type);
bool8 SkyStory_HasLevelUpLine(struct EntityInfo *info);
/* Runtime toggle (debug menu "Boss EXP"): FALSE = bosses grant no EXP, as
 * in Explorers of Sky; TRUE = Red's EXP. Default in src/sky_story.c. */
extern u8 gSkyBossExp;

/* EoS music converted to Red voices (sound/songs/seq_061..068,
 * tools/eos_music/convert_eos_bgm.py). Song slots were empty in Red. */
#define MUS_SKY_ON_THE_BEACH_AT_DUSK        61
#define MUS_SKY_BEACH_CAVE                  62
#define MUS_SKY_BOSS_BATTLE                 63
#define MUS_SKY_IN_THE_DEPTHS_OF_THE_PIT    64
#define MUS_SKY_TITLE_THEME                 65
#define MUS_SKY_TOP_MENU_THEME              66
#define MUS_SKY_EXPLORATION_TEAM_THEME      67
#define MUS_SKY_WELCOME_TO_THE_WORLD        68
#define MUS_SKY_STORM                       69 /* EoS BGM_STORM (bgm0101) */
#define MUS_SKY_OCEAN                       70 /* EoS BGM_OCEAN1 (bgm0100): the waves */
#define MUS_SKY_FIRE_CRACKLING              71 /* EoS BGM_FIRE_CRACKLING_LOUDER (bgm0116): the guild's torches */
#define MUS_SKY_EATING                      72 /* EoS BGM_EATING (bgm0126): dinner in the mess hall (c00a0601), a clip */
#define MUS_SKY_STORM_INSIDE                73 /* EoS BGM_STORM_INSIDE (bgm0102): the storm heard from the crew room (chapter 3) */
#define MUS_SKY_EARTHQUAKE1                 74 /* EoS BGM_EARTHQUAKE1 (bgm0103): the rumble at the outlaw board (chapter 3) */
/* chapter 4 (documentation/Features/SkyChapter4.md): the sentry-duty results, by Chatot's verdict (m04a0201) */
#define MUS_SKY_PERFECT_SENTRY_DUTY         75 /* EoS BGM_PERFECT_SENTRY_DUTY (bgm0065) */
#define MUS_SKY_GOOD_SENTRY_DUTY            76 /* EoS BGM_GOOD_SENTRY_DUTY (bgm0066) */
#define MUS_SKY_DECENT_SENTRY_DUTY          77 /* EoS BGM_DECENT_SENTRY_DUTY (bgm0067) */
#define MUS_SKY_FAILED_SENTRY_DUTY          78 /* EoS BGM_FAILED_SENTRY_DUTY (bgm0068) */
#define MUS_SKY_THE_GATEKEEPERS             952 /* EoS BGM_THE_GATEKEEPERS (bgm 4): sentry duty (the Sky Jukebox's) */
/* chapter 5 (documentation/Features/SkyChapter5.md) */
#define MUS_SKY_THAT_SHAPE                  79 /* EoS BGM_THAT_SHAPE (bgm0192) */
#define MUS_SKY_RAIN2                       80 /* EoS BGM_RAIN2 (bgm0125): the night's rain */
#define MUS_SKY_STORMY_OCEAN1               81 /* EoS BGM_STORMY_OCEAN1 (bgm0128) */
#define MUS_SKY_TEAM_SKULL                  957 /* EoS BGM_TEAM_SKULL (bgm 134; the Sky Jukebox's): chapter 6 */
#define MUS_SKY_EARTHQUAKE2                 82 /* EoS BGM_EARTHQUAKE2 (bgm0104): Wigglytuff's YOOM (m06a0501) */
#define MUS_SKY_EARTHQUAKE3                 83 /* EoS BGM_EARTHQUAKE3 (bgm0105) */
#define MUS_SKY_I_SAW_SOMETHING_AGAIN       954 /* EoS BGM_I_SAW_SOMETHING_AGAIN (the Sky Jukebox's) */
#define MUS_SKY_WATERFALL_CAVE              955 /* EoS BGM_WATERFALL_CAVE (bgm 24; the Sky Jukebox's) */
#define MUS_SKY_APPLE_WOODS                 960 /* EoS BGM_APPLE_WOODS (dungeon music 5; the Sky Jukebox's) */
#define MUS_SKY_CRAGGY_COAST                961 /* EoS BGM_CRAGGY_COAST (dungeon music 6; the Sky Jukebox's) */
#define MUS_SKY_CAVE_AND_SIDE_PATH          962 /* EoS BGM_CAVE_AND_SIDE_PATH (dungeon music 7) */
#define MUS_SKY_MT_HORN                     963 /* EoS BGM_MT_HORN (dungeon music 8) */
#define MUS_SKY_FOGGY_FOREST                964 /* EoS BGM_FOGGY_FOREST (dungeon music 10; the Sky Jukebox's) */
#define MUS_SKY_LUDICOLO_DANCE              959 /* EoS BGM_LUDICOLO_DANCE */
#define MUS_SKY_SPINDAS_CAFE                958 /* EoS BGM_SPINDAS_CAFE (the Sky Jukebox's): Spinda's Café */
/* chapters 9-11 (SkyChapter9.md .. SkyChapter11.md): the Sky Jukebox's
 * conversions, and three ambience tracks of their own (story songs 84-86) */
#define MUS_SKY_STEAM_CAVE                  965 /* EoS BGM_STEAM_CAVE */
#define MUS_SKY_UPPER_STEAM_CAVE            966 /* EoS BGM_UPPER_STEAM_CAVE */
#define MUS_SKY_AMP_PLAINS                  967 /* EoS BGM_AMP_PLAINS */
#define MUS_SKY_FAR_AMP_PLAINS              968 /* EoS BGM_FAR_AMP_PLAINS */
#define MUS_SKY_HIDDEN_HIGHLAND             990 /* EoS BGM_HIDDEN_HIGHLAND */
#define MUS_SKY_TIME_GEAR                   992 /* EoS BGM_TIME_GEAR */
#define MUS_SKY_TIME_RESTORED               1001 /* EoS BGM_TIME_RESTORED */
#define MUS_SKY_MEMORIES_RETURNED           1006 /* EoS BGM_MEMORIES_RETURNED */
#define MUS_SKY_RISING_FEAR                 970 /* EoS BGM_RISING_FEAR (chapter 11) */
#define MUS_SKY_NORTHERN_DESERT             971 /* EoS BGM_NORTHERN_DESERT (chapter 11) */
#define MUS_SKY_BLIZZARD_ISLAND             1019 /* EoS BGM_BLIZZARD_ISLAND_RESCUE_TEAM_MEDLEY */
#define MUS_SKY_QUICKSAND_CAVE              972 /* EoS BGM_QUICKSAND_CAVE (chapter 11) */
#define MUS_SKY_QUICKSAND_PIT               973 /* EoS BGM_QUICKSAND_PIT (chapter 11) */
#define MUS_SKY_CRYSTAL_CAVE                974 /* EoS BGM_CRYSTAL_CAVE (chapter 12) */
#define MUS_SKY_CRYSTAL_CROSSING            975 /* EoS BGM_CRYSTAL_CROSSING (chapter 12) */
#define MUS_SKY_AT_THE_END_OF_THE_DAY       976 /* EoS BGM_AT_THE_END_OF_THE_DAY (chapter 13) */
#define MUS_SKY_IN_THE_FUTURE               977 /* EoS BGM_IN_THE_FUTURE (chapter 14) */
#define MUS_SKY_PLANETS_PARALYSIS           978 /* EoS BGM_PLANETS_PARALYSIS (chapter 14) */
#define MUS_SKY_IN_THE_HANDS_OF_FATE        994 /* EoS BGM_IN_THE_HANDS_OF_FATE */
#define MUS_SKY_CHASM_CAVE                  979 /* EoS BGM_CHASM_CAVE (chapter 14) */
#define MUS_SKY_DARK_HILL                   980 /* EoS BGM_DARK_HILL (chapter 14) */
#define MUS_SKY_SEALED_RUIN                 981 /* EoS BGM_SEALED_RUIN (chapter 14) */
#define MUS_SKY_SEALED_RUIN_PIT             982 /* EoS BGM_SEALED_RUIN_PIT (chapter 14) */
#define MUS_SKY_DUSK_FOREST                 983 /* EoS BGM_DUSK_FOREST (chapter 15) */
#define MUS_SKY_DEEP_DUSK_FOREST            984 /* EoS BGM_DEEP_DUSK_FOREST (chapter 15) */
#define MUS_SKY_THE_POWER_OF_DARKNESS       985 /* EoS BGM_THE_POWER_OF_DARKNESS (chapter 15) */
#define MUS_SKY_TREESHROUD_FOREST           986 /* EoS BGM_TREESHROUD_FOREST (chapter 16) */
#define MUS_SKY_BRINE_CAVE                  987 /* EoS BGM_BRINE_CAVE (chapter 16) */
#define MUS_SKY_LOWER_BRINE_CAVE            988 /* EoS BGM_LOWER_BRINE_CAVE (chapter 18) */
#define MUS_SKY_STRONG_BLAST_NOISE          88 /* EoS BGM_STRONG_BLAST_NOISE (bgm0113): Primal Dialga's blast (chapter 15) */
#define MUS_SKY_ANOTHER_STATIC_NOISE        89 /* EoS BGM_ANOTHER_STATIC_NOISE (bgm0114): after Celebi's light (chapter 15) */
#define MUS_SKY_GLOWING_NOISE               90 /* EoS BGM_GLOWING_NOISE (bgm0117): the hum at the carving (chapter 18) */
#define MUS_SKY_ANOTHER_GLOWING_NOISE       91 /* EoS BGM_ANOTHER_GLOWING_NOISE (bgm0118): the summit (chapter 20) */
#define MUS_SKY_RAINBOW_STONESHIP_NOISE     92 /* EoS BGM_RAINBOW_STONESHIP_NOISE (bgm0119): the timestream fall (chapter 20) */
#define MUS_SKY_HEAVY_FEELING               93 /* EoS BGM_HEAVY_FEELING (bgm0107): the return (chapter 20) */
#define MUS_SKY_HIDDEN_LAND                 989 /* EoS BGM_HIDDEN_LAND (bgm0048, Sky Jukebox) */
#define MUS_SKY_THROUGH_THE_SEA_OF_TIME     993 /* EoS BGM_THROUGH_THE_SEA_OF_TIME (Sky Jukebox) */
#define MUS_SKY_TEMPORAL_TOWER              995 /* EoS BGM_TEMPORAL_TOWER (Sky Jukebox) */
#define MUS_SKY_TEMPORAL_SPIRE              996 /* EoS BGM_TEMPORAL_SPIRE (Sky Jukebox) */
#define MUS_SKY_TEMPORAL_PINNACLE           997 /* EoS BGM_TEMPORAL_PINNACLE (Sky Jukebox) */
#define MUS_SKY_DOWN_A_DARK_PATH            998 /* EoS BGM_DOWN_A_DARK_PATH (Sky Jukebox) */
/* Chapter 21's ending tracks (Sky Jukebox; the shortened beach track is
 * the beach-at-dusk seq itself). */
#define MUS_SKY_DONT_EVER_FORGET            1002 /* EoS BGM_DONT_EVER_FORGET (Sky Jukebox) */
#define MUS_SKY_HAVE_TO_GET_HOME            1003 /* EoS BGM_HAVE_TO_GET_HOME (Sky Jukebox) */
#define MUS_SKY_FARTHER_AWAY                1004 /* EoS BGM_FARTHER_AWAY (Sky Jukebox) */
#define MUS_SKY_A_WISH_FOR_PEACE            1005 /* EoS BGM_A_WISH_FOR_PEACE (Sky Jukebox) */
#define MUS_SKY_ENDING_THEME_INTRO          1007 /* EoS BGM_ENDING_THEME_INTRO (Sky Jukebox) */
#define MUS_SKY_ENDING_THEME                1008 /* EoS BGM_ENDING_THEME (Sky Jukebox) */
#define MUS_SKY_EPILOGUE_THEME              1009 /* EoS BGM_EPILOGUE_THEME (Sky Jukebox) */
#define MUS_SKY_ON_THE_BEACH_AT_DUSK_SHORTENED 61 /* the beach-at-dusk seq (MUS_SKY_ON_THE_BEACH_AT_DUSK) */
#define MUS_SKY_RAIN1                       84 /* EoS BGM_RAIN1 (bgm0106): the rain at the base camp (m10a0904) */
#define MUS_SKY_ON_THE_CEILING              87 /* EoS BGM_ON_THE_CEILING (bgm0127): the paralyzed future (chapter 14) */
#define MUS_SKY_OCEAN3                      85 /* EoS BGM_OCEAN3 (bgm0182): the sea at night (m12a0102) */
#define MUS_SKY_STATIC_NOISE                86 /* EoS BGM_STATIC_NOISE (bgm0112): Amp Clearing's storm (m12a1001) */
/* Sky Jukebox range (src/data/sky_jukebox_data.h, SKY_JUKEBOX_FIRST_SONG):
 * chapter 2's songs play the jukebox's conversion. */
#define MUS_SKY_WIGGLYTUFFS_GUILD           940 /* EoS BGM_WIGGLYTUFFS_GUILD (bgm 7) */
#define MUS_SKY_GUILDMASTER_WIGGLYTUFF      941 /* EoS BGM_GUILDMASTER_WIGGLYTUFF (bgm 73) */
#define MUS_SKY_GOODNIGHT                   942 /* EoS BGM_GOODNIGHT (bgm 70) */
#define MUS_SKY_WIGGLYTUFFS_GUILD_REMIX     943 /* EoS BGM_WIGGLYTUFFS_GUILD_REMIX (bgm 8) */
#define MUS_SKY_DRENCHED_BLUFF              944 /* EoS BGM_DRENCHED_BLUFF (bgm 22, dungeon music 2) */
#define MUS_SKY_MT_BRISTLE                  950 /* EoS BGM_MT_BRISTLE (bgm 23, dungeon music 3) */
#define MUS_SKY_JOB_CLEAR                   945 /* EoS BGM_JOB_CLEAR (bgm 5) */
/* chapter 3 (documentation/Features/SkyChapter3.md): Sky Jukebox songs */
#define MUS_SKY_TREASURE_TOWN               946 /* EoS BGM_TREASURE_TOWN (bgm 9) */
#define MUS_SKY_HEARTWARMING                947 /* EoS BGM_HEARTWARMING */
#define MUS_SKY_MYSTIFYING_FOREST           1010 /* EoS BGM_MYSTIFYING_FOREST (Sky Jukebox) */
#define MUS_SKY_DO_YOUR_BEST_AS_ALWAYS      1011 /* EoS BGM_DO_YOUR_BEST_AS_ALWAYS (Sky Jukebox) */
#define SE_SKY_EVENT_SUB01_ANA_01            468 /* SE_NUM_EVENT_SUB01_ANA_01 (0x1F01) */
#define SE_SKY_EVENT_SUB01_ANA_04_L          474 /* SE_NUM_EVENT_SUB01_ANA_04_L (0x1F04), loops */
#define SE_SKY_EVENT_SUB01_ANA_05            475 /* SE_NUM_EVENT_SUB01_ANA_05 (0x1F05) */
#define SE_SKY_EVENT_EFF_SHINKA              459 /* SE_NUM_EVENT_EFF_SHINKA (0x140F) */
#define SE_SKY_EVENT_SUB01_ANA_02            460 /* SE_NUM_EVENT_SUB01_ANA_02 (0x1F02) */
#define SE_SKY_EVENT_SUB01_TAIATARI          462 /* SE_NUM_EVENT_SUB01_TAIATARI (0x1F06) */
#define SE_SKY_EV_S30_MASKIPPA_01_3          490 /* SE_NUM_EV_S30_MASKIPPA_01_3 (0x2b02) */
#define SE_SKY_EV_S30_BETOBETA_01            491 /* SE_NUM_EV_S30_BETOBETA_01 (0x2b03) */
#define SE_SKY_EV_S30_BETOBETA_02_2          492 /* SE_NUM_EV_S30_BETOBETA_02_2 (0x2b04) */
#define SE_SKY_EV_S30_BETOBETA_THREAT_2      494 /* SE_NUM_EV_S30_BETOBETA_THREAT_2 (0x2b05) */
#define SE_SKY_EV_S30_SYAYMIN_01             495 /* SE_NUM_EV_S30_SYAYMIN_01 (0x2b06) */
#define SE_SKY_EV_S30_SYAYMIN_02             496 /* SE_NUM_EV_S30_SYAYMIN_02 (0x2b07) */
#define SE_SKY_EV_S30_SYAYMIN_03             498 /* SE_NUM_EV_S30_SYAYMIN_03 (0x2b08) */
#define SE_SKY_EV_S30_SYAYMIN_TOP            499 /* SE_NUM_EV_S30_SYAYMIN_TOP (0x2b09) */
#define SE_SKY_EV_S30_SYAYMIN_CHANGE         503 /* SE_NUM_EV_S30_SYAYMIN_CHANGE (0x2b0a) */
#define SE_SKY_EV_S30_SYAYMIN_FRY            505 /* SE_NUM_EV_S30_SYAYMIN_FRY (0x2b0b) */
#define SE_SKY_EV_S30_BOXOPEN                506 /* SE_NUM_EV_S30_BOXOPEN (0x2b0d): a Sky Gift opens (the stations' talks) */
#define MUS_SKY_SHAYMIN_VILLAGE              1012 /* EoS BGM_SHAYMIN_VILLAGE (Sky Jukebox) */
#define MUS_SKY_SKY_PEAK_FOREST              1013 /* EoS BGM_SKY_PEAK_FOREST (Sky Jukebox) */
#define MUS_SKY_SKY_PEAK_CAVE                1014 /* EoS BGM_SKY_PEAK_CAVE (Sky Jukebox) */
#define MUS_SKY_SKY_PEAK_PRAIRIE             1015 /* EoS BGM_SKY_PEAK_PRAIRIE (Sky Jukebox) */
#define MUS_SKY_SKY_PEAK_COAST               1016 /* EoS BGM_SKY_PEAK_COAST (Sky Jukebox) */
#define MUS_SKY_SKY_PEAK_SNOWFIELD           1017 /* EoS BGM_SKY_PEAK_SNOWFIELD (Sky Jukebox) */
#define MUS_SKY_SKY_PEAK_FINAL_PASS          1018 /* EoS BGM_SKY_PEAK_FINAL_PASS (Sky Jukebox) */
#define MUS_SKY_SYMPATHY                     1035 /* EoS BGM_SYMPATHY (Sky Jukebox) */
#define MUS_SKY_GROWING_ANXIETY             948 /* EoS BGM_GROWING_ANXIETY */
#define MUS_SKY_OH_NO                       949 /* EoS BGM_OH_NO */
#define MUS_SKY_TIME_GEAR_REMIX             951 /* EoS BGM_TIME_GEAR_REMIX */

/* EoS scene sound effects with no Red equivalent (song table slots that are
 * empty in Red; tools/eos_music/sky_red_se_map.py). */
#define SE_SKY_TACKLE                       519 /* SE_NUM_EVENT_MOTION_DAMEGE_01 (0x1401) */
#define SE_SKY_SWEAT_DROP                   520 /* SE_NUM_EVENT_SIGN_ASE_01 (0x2301) */
#define SE_SKY_FLUSTERED                    521 /* SE_NUM_EVENT_SIGN_HATENA_03 (0x2303) */
#define SE_SKY_EVENT_MAIN18_MIKARUGE_01      383 /* SE_NUM_EVENT_MAIN18_MIKARUGE_01 (0x1D01) */
#define SE_SKY_EVENT_MAIN18_MIKARUGE_02      384 /* SE_NUM_EVENT_MAIN18_MIKARUGE_02 (0x1D02) */
#define SE_SKY_EVENT_MAIN18_MIKARUGE_03      385 /* SE_NUM_EVENT_MAIN18_MIKARUGE_03 (0x1D03) */
#define SE_SKY_EVENT_MAIN18_MIKARUGE_04      386 /* SE_NUM_EVENT_MAIN18_MIKARUGE_04 (0x1D04) */
#define SE_SKY_EVENT_MAIN18_MIKARUGE_05      387 /* SE_NUM_EVENT_MAIN18_MIKARUGE_05 (0x1D05) */
#define SE_SKY_EVENT_MAIN18_MIKARUGE_08      388 /* SE_NUM_EVENT_MAIN18_MIKARUGE_08 (0x1D17) */
#define SE_SKY_EVENT_MAIN20_LIGHT_01         427 /* SE_NUM_EVENT_MAIN20_LIGHT_01 (0x1D10), chapter 16 */
#define SE_SKY_EVENT_MAIN20_KAKIWAKE         428 /* SE_NUM_EVENT_MAIN20_KAKIWAKE (0x1D1A), chapter 16 */
#define SE_SKY_EVENT_MAIN17_GANKOU            429 /* SE_NUM_EVENT_MAIN17_GANKOU (0x1C11), chapter 18 */
#define SE_SKY_EVENT_MAIN23_CHAKUCHI          430 /* SE_NUM_EVENT_MAIN23_CHAKUCHI (0x1D13), chapter 18 */
#define SE_SKY_EVENT_MAIN23_LIGHT_01_L        431 /* SE_NUM_EVENT_MAIN23_LIGHT_01_L (0x1D14), chapter 18 */
#define SE_SKY_EVENT_MAIN23_LIGHT_02_L        432 /* SE_NUM_EVENT_MAIN23_LIGHT_02_L (0x1D15), chapter 18 */
#define SE_SKY_EVENT_MAIN23_LIGHT_03_L        433 /* SE_NUM_EVENT_MAIN23_LIGHT_03_L (0x1D19), chapter 18 */
#define SE_SKY_EVENT_MAIN26_LIGHT_03          434 /* SE_NUM_EVENT_MAIN26_LIGHT_03 (0x2106), chapter 18 */
#define SE_SKY_EVENT_MAIN26_HOUKOU            435 /* SE_NUM_EVENT_MAIN26_HOUKOU (0x210F), chapter 19 */
#define SE_SKY_EVENT_EFF_FLASH_DUB            436 /* SE_NUM_EVENT_EFF_FLASH_DUB (0x1414), chapter 19 */
#define SE_SKY_EVENT_SUB04_SEKIHI_02          437 /* SE_NUM_EVENT_SUB04_SEKIHI_02 (0x1F0D), chapter 19 */
/* chapter 20 (documentation/Features/SkyChapter20.md) */
#define SE_SKY_EVENT_MAIN25_HADOU_01_L        438 /* SE_NUM_EVENT_MAIN25_HADOU_01_L (0x1E01), loops */
#define SE_SKY_EVENT_MAIN11_FLASH_01          439 /* SE_NUM_EVENT_MAIN11_FLASH_01 (0x1B0C) */
#define SE_SKY_EVENT_MAIN25_3ATTACK_01        440 /* SE_NUM_EVENT_MAIN25_3ATTACK_01 (0x1E02) */
#define SE_SKY_EVENT_MAIN25_3ATTACK_02        441 /* SE_NUM_EVENT_MAIN25_3ATTACK_02 (0x1E03) */
#define SE_SKY_EVENT_MAIN25_DOWN              442 /* SE_NUM_EVENT_MAIN25_DOWN (0x1E04) */
#define SE_SKY_EV_S08_STANDUP                 443 /* SE_NUM_EV_S08_STANDUP (0x2901) */
#define SE_SKY_EVENT_MAIN25_ATTACK_01         444 /* SE_NUM_EVENT_MAIN25_ATTACK_01 (0x1E06) */
#define SE_SKY_EVENT_MAIN25_HAGURUMA_01       445 /* SE_NUM_EVENT_MAIN25_HAGURUMA_01 (0x1E07) */
#define SE_SKY_EVENT_MAIN25_DISAPPEAR         446 /* SE_NUM_EVENT_MAIN25_DISAPPEAR (0x1E08) */
#define SE_SKY_EVENT_MAIN25_ISHIBUNE          447 /* SE_NUM_EVENT_MAIN25_ISHIBUNE (0x1E09) */
#define SE_SKY_EVENT_MAIN26_ISHIBUNE          448 /* SE_NUM_EVENT_MAIN26_ISHIBUNE (0x2102) */
#define SE_SKY_EVENT_MAIN25_THUNDER_02        449 /* SE_NUM_EVENT_MAIN25_THUNDER_02 (0x1E0B) */
#define SE_SKY_EVENT_MAIN25_GAREKI            450 /* SE_NUM_EVENT_MAIN25_GAREKI (0x1E0C), loops */
#define SE_SKY_EVENT_MAIN25_THUNDER_03        451 /* SE_NUM_EVENT_MAIN25_THUNDER_03 (0x1E0D) */
/* chapter 21 (documentation/Features/SkyChapter21.md) */
#define SE_SKY_EVENT_MAIN26_KOROGARU          452 /* SE_NUM_EVENT_MAIN26_KOROGARU (0x2103) */
#define SE_SKY_EVENT_MAIN26_SEKICYUU          453 /* SE_NUM_EVENT_MAIN26_SEKICYUU (0x2107) */
#define SE_SKY_EVENT_MAIN26_WHITEOUT          454 /* SE_NUM_EVENT_MAIN26_WHITEOUT (0x210A) */
#define SE_SKY_EVENT_MAIN26_DISAPPEAR         635 /* SE_NUM_EVENT_MAIN26_DISAPPEAR (0x210B) */
#define SE_SKY_EVENT_MAIN26_HAGURUMA_01       456 /* SE_NUM_EVENT_MAIN26_HAGURUMA_01 (0x210E) */
#define SE_SKY_RELIC_FRAGMENT               522 /* SE_NUM_EVENT_MAIN02_HAKO_01 (0x190A) */
#define SE_SKY_FRAGMENT_TOSS                523 /* SE_NUM_EVENT_MAIN01_KAKERA_03 (0x1906) */
#define SE_SKY_FLEE                         524 /* SE_NUM_EVENT_MAIN18_MIKARUGE_06 (0x1D06) */
#define SE_SKY_PICK_UP                      525 /* SE_NUM_EVENT_MOTION_ITEM (0x2206) */
#define SE_SKY_FLASH_HEAVY                  526 /* SE_NUM_EVENT_EFF_FLASH_HEAVY (0x1417) */
#define SE_SKY_BOSS_WIPE                    527 /* SE_NUM_EVENT_EFF_WIPE_01 (0x1410) */
#define SE_SKY_QUIZ_REVEAL                  528 /* SE_NUM_ETC01_HADO_02 (0x2C02) */
/* chapter 2 (documentation/Features/SkyChapter2.md) */
#define SE_SKY_WING_FLAP                    529 /* SE_NUM_EVENT_MOTION_WING_01 (0x1402): Chatot's wings */
#define SE_SKY_DINNER_BELL                  530 /* SE_NUM_EVENT_EFF_BELL_01 (0x1403): Chimecho rings for dinner */
#define SE_SKY_TAIL_FEATHERS                531 /* SE_NUM_EVENT_MOTION_TALE_01 (0x1404): Chatot at the board */
#define SE_SKY_GATE_OPEN                    532 /* SE_NUM_EVENT_MAIN02_DOOROPEN (0x1908): the guild's gate */
#define SE_SKY_KIT_OPEN                     533 /* SE_NUM_EVENT_MAIN02_HAKO_02 (0x190B): the Exploration Team Kit */
#define SE_SKY_CHEER                        534 /* SE_NUM_EVENT_MOTION_CLAP_02_L (0x1412): the crew cheers */
#define SE_SKY_DOOR                         535 /* SE_NUM_EVENT_MOTION_DOOR (0x2207): Wigglytuff's door */
#define SE_SKY_REWARD_MONEY                 536 /* SE_NUM_DUN_MOTION_MONEY (0x2209): the reward's Poké */
#define SE_SKY_NOTICE_5                     537 /* SE_NUM_EVENT_SIGN_NOTICE_05 (0x2312) */
/* chapter 3's scene SEs (tools/eos_music/sky_red_se_map.py, SkyChapter3.md) */
#define SE_SKY_VISION_START                 538 /* SE_NUM_EVENT_EFF_JIKUU_WIPE (0x140C): the dizzy spell */
#define SE_SKY_DIZZY                        539 /* SE_NUM_EVENT_EFF_JIKUU_MEMAI (0x140D) */
#define SE_SKY_VISION_CUT                   540 /* SE_NUM_EVENT_EFF_JIKUU_WIPE_02 (0x1413): the scream, to white */
#define SE_SKY_AZURILL                      541 /* SE_NUM_EVENT_MAIN03_RURIRI (0x190C): Azurill trips */
#define SE_SKY_APPLE                        542 /* SE_NUM_EVENT_MAIN03_RINGO (0x190D) */
#define SE_SKY_BUMP                         543 /* SE_NUM_EVENT_MAIN03_SLEEP_01 (0x190E): Drowzee bumps the hero */
#define SE_SKY_SIREN                        544 /* SE_NUM_EVENT_MAIN03_SIREN (0x190F): the outlaw board alarm */
#define SE_SKY_PANEL_TURN                   545 /* SE_NUM_EVENT_MAIN03_KABE (0x1910): the outlaw board */
#define SE_SKY_DROWZEE_DOWN                 546 /* SE_NUM_EVENT_MAIN03_SLEEP_02 (0x1911): Drowzee beaten */
#define SE_SKY_MAGNEZONE                    547 /* SE_NUM_EVENT_MAIN03_JIBACOIL (0x1912) */
#define SE_SKY_GROVYLE_RUN                  548 /* SE_NUM_EVENT_MAIN03_JUPUTORU_01_L (0x1914), loops */
#define SE_SKY_ROCK_CRUMBLE                 549 /* SE_NUM_EVENT_MAIN03_JUPUTORU_02 (0x1915) */
#define SE_SKY_THUNDER                      550 /* SE_NUM_EVENT_MAIN03_THUNDER_01 (0x1918) */
#define SE_SKY_STOMACH                      551 /* SE_NUM_DUN_MOTION_HUNGRY (0x2210) */
#define SE_SKY_NOTICE_3                     552 /* SE_NUM_EVENT_SIGN_NOTICE_03 (0x2306) */
/* chapter 4's scene SEs (SkyChapter4.md) */
#define SE_SKY_DIGLETT_POP                  553 /* SE_NUM_EVENT_MAIN04_DIGDA (0x1916): Diglett pops out under the sentry post */
#define SE_SKY_APPLAUSE                     554 /* SE_NUM_EVENT_SUB01_CLAP_L (0x1F08): the crew applauds a perfect sentry duty */
/* chapter 5's scene SEs (SkyChapter5.md) */
#define SE_SKY_FLASH_LIGHT                  555 /* SE_NUM_EVENT_EFF_FLASH_LIGHT (0x1407) */
#define SE_SKY_QUAKE_HEAVY                  556 /* SE_NUM_EVENT_EFF_QUAKE_HEAVY_L (0x140A), loops */
#define SE_SKY_QUAKE_LIGHT                  557 /* SE_NUM_EVENT_EFF_QUAKE_LIGHT_L (0x140B), loops */
#define SE_SKY_BOULDER_ROLL                 558 /* SE_NUM_EVENT_MAIN05_ROLLING (0x1A01) */
#define SE_SKY_CAVE_SWITCH                  559 /* SE_NUM_EVENT_MAIN05_SWITCH (0x1A02) */
#define SE_SKY_GEYSER_FLY                   560 /* SE_NUM_EVENT_MAIN05_FLY (0x1A03) */
#define SE_SKY_SPLASH                       561 /* SE_NUM_EVENT_MAIN05_SPLASH (0x1A04) */
#define SE_SKY_MAP_MARK                     562 /* SE_NUM_EVENT_MAIN08_MAP_01 (0x1A0B) */
#define SE_SKY_WATERFALL_DASH               563 /* SE_NUM_EVENT_MAIN05_TOBIKOMU (0x1A13) */
/* sentry duty (src/sky_sentry_duty.c): EoS's [se_play:0] in its lines */
#define SE_SKY_MINIGAME_OK                  564 /* SE_NUM_EVENT_MINIGAME_OK (0x2310): a right answer */
#define SE_SKY_MINIGAME_NG                  565 /* SE_NUM_EVENT_MINIGAME_NG (0x2311): a wrong one */
/* chapter 6's scene SEs (SkyChapter6.md) */
#define SE_SKY_SKUNTANK_GAS                 566 /* EoS se 0x1A05: Skuntank's gas */
/* chapter 6b's scene SEs (SkyChapter6b.md) */
#define SE_SKY_TREE_SHAKE                   567 /* SE_NUM_EVENT_MAIN07_TREE_01_L (0x1A06), loops */
#define SE_SKY_TREE_THUD                    568 /* SE_NUM_EVENT_MAIN07_TREE_02 (0x1A07) */
#define SE_SKY_APPLES_TUMBLE                569 /* SE_NUM_EVENT_MAIN07_SEKAIICHI_L (0x1A08): the Perfect Apples tumble, loops */
#define SE_SKY_WIGGLYTUFF_WAIL              570 /* SE_NUM_EVENT_MAIN07_GOUKUU (0x1A09) */
#define SE_SKY_GAS_COMBO                    571 /* SE_NUM_EVENT_MAIN10_GUS_L (0x1B01): the noxious gas combo, loops */
/* chapter 7's scene SEs (SkyChapter7.md) */
#define SE_SKY_CROWD_MURMUR                 572 /* SE_NUM_EVENT_MAIN11_GAYA_01_L (0x1B0B): the guild's crowd murmurs, loops */
/* chapter 8's scene SEs (SkyChapter8.md) */
#define SE_SKY_STATUE_STONE                 573 /* SE_NUM_EVENT_MAIN09_HIDERIISHI_02 (0x1A0F) */
#define SE_SKY_STATUE_FLASH                 574 /* SE_NUM_EVENT_MAIN09_FLASH_01 (0x1A10) */
#define SE_SKY_STATUE_FLASH_2               575 /* SE_NUM_EVENT_MAIN09_FLASH_02 (0x1A11) */
#define SE_SKY_APPLES_ROLL                  576 /* SE_NUM_EVENT_MAIN09_RINGO_L (0x1A12), played once */
/* chapter 9 (documentation/Features/SkyChapter9.md) */
#define SE_SKY_GROUDON_STEP                    577 /* SE_NUM_EVENT_MAIN10_ASHIOTO_01 (0x1B02) */
#define SE_SKY_GROUDON_STEP_2                  578 /* SE_NUM_EVENT_MAIN10_ASHIOTO_02 (0x1B03) */
#define SE_SKY_GUILD_CHARGE                    579 /* SE_NUM_EVENT_MAIN10_TOTSUNYUU_L (0x1B04) */
#define SE_SKY_GROUDON_BLAST                   580 /* SE_NUM_EVENT_MAIN10_BOMB (0x1B05) */
#define SE_SKY_GROUDON_FALLS                   581 /* SE_NUM_EVENT_MAIN10_DOWN (0x1B06) */
#define SE_SKY_GROUDON_VANISHES                582 /* SE_NUM_EVENT_MAIN10_BANISH (0x1B07) */
#define SE_SKY_UXIE_APPEARS                    583 /* SE_NUM_EVENT_MAIN10_APPEAR_01 (0x1B08) */
#define SE_SKY_LAKE_LIGHT                      584 /* SE_NUM_EVENT_MAIN10_LIGHT (0x1B09) */
#define SE_SKY_UXIE_APPEARS_2                  585 /* SE_NUM_EVENT_MAIN10_APPEAR_02 (0x1B0A) */
#define SE_SKY_GROUDON_ROAR                    586 /* SE_NUM_EVENT_MAIN10_HOUKOU (0x1B12) */
#define SE_SKY_UXIE_FADES                      587 /* SE_NUM_EVENT_MAIN10_HANTOUMEI (0x1B13) */
#define SE_SKY_GROUDON_ROAR_FAR                588 /* SE_NUM_EVENT_MAIN10_HOUKOU_02 (0x1B15) */
#define SE_SKY_GROUDON_ROAR_FAR_2              589 /* SE_NUM_EVENT_MAIN10_HOUKOU_03 (0x1B16) */
#define SE_SKY_GROUDON_STEP_3                  590 /* SE_NUM_EVENT_MAIN10_ASHIOTO_03 (0x1B17) */
/* chapter 10 (documentation/Features/SkyChapter10.md) */
#define SE_SKY_GUILD_CLAP                   591 /* SE_NUM_EVENT_MOTION_CLAP_01_L (0x1411): the guild applauds, loops */
/* chapter 10b (documentation/Features/SkyChapter10b.md) */
#define SE_SKY_AMP_FLASH                       592 /* SE_NUM_EVENT_MAIN12_EFFECT_01 (0x1B0D) */
#define SE_SKY_AMP_SHOCK                       593 /* SE_NUM_EVENT_MAIN12_DENGEKI_01 (0x1B0E) */
#define SE_SKY_AMP_SHOCK_2                     594 /* SE_NUM_EVENT_MAIN12_DENGEKI_02 (0x1B0F) */
#define SE_SKY_STONE_BLOCK                     595 /* SE_NUM_EVENT_MAIN15_BLOCK (0x1C0C) */
/* chapter 11 (documentation/Features/SkyChapter11.md) */
#define SE_SKY_GUILD_CROWD                     596 /* SE_NUM_EVENT_MAIN09_GAYA_L (0x1A0D): the guild's crowd, loops */
/* chapter 11's M14 part (documentation/Features/SkyChapter11.md): Red's empty slots 597-599, 314-318 */
#define SE_SKY_WHITEOUT                       597 /* SE_NUM_EVENT_EFF_WHITEOUT_01 (0x1405) */
#define SE_SKY_QUICKSAND                      598 /* SE_NUM_EVENT_MAIN14_RYUUSA_L (0x1C01) */
#define SE_SKY_SUB02_ICE_02                   633 /* SE_NUM_EVENT_SUB02_ICE_02 (0x1F14) */
#define SE_SKY_EFF_SNOW                       634 /* SE_NUM_EFF_SNOW (0x1103): the blizzard, loops */
#define SE_SKY_EVENT_MOTION_JUNP_01           455 /* SE_NUM_EVENT_MOTION_JUNP_01 (0x230E) */
#define SE_SKY_EVENT_SUB04_PUKURIN            329 /* SE_NUM_EVENT_SUB04_PUKURIN (0x1F0B), the Aegis Cave arc */
#define SE_SKY_EVENT_SUB04_SEKIHI_01_L        334 /* 0x1F0C */
#define SE_SKY_EVENT_SUB04_LIGHT_01_L         806 /* 0x1F0E */
#define SE_SKY_EVENT_SUB04_LIGHT_02           390 /* 0x1F0F */
#define SE_SKY_EVENT_SUB04_ATTACK             392 /* 0x1F11 */
#define SE_SKY_EVENT_SUB04_FLASH_01           391 /* 0x1F10 */
#define SE_SKY_EVENT_SUB03_EGG_02             637 /* SE_NUM_EVENT_SUB03_EGG_02 (0x1F15) */
#define SE_SKY_EVENT_SUB03_EGG_03             335 /* SE_NUM_EVENT_SUB03_EGG_03 (0x1F16) */
#define SE_SKY_QUICKSAND_FALL                 599 /* SE_NUM_EVENT_MAIN14_FALL (0x1C02) */
#define SE_SKY_MESPRIT_APPEAR                 314 /* SE_NUM_EVENT_MAIN14_APPEAR (0x1C03) */
#define SE_SKY_MESPRIT_ATTACK                 315 /* SE_NUM_EVENT_MAIN14_ATTACK (0x1C04) */
#define SE_SKY_QUICKSAND_DIVE                 316 /* SE_NUM_EVENT_MAIN14_DIVE (0x1C05) */
#define SE_SKY_TIME_CRACKLE                   317 /* SE_NUM_EVENT_MAIN14_ELECTRIC_L (0x1C06) */
#define SE_SKY_HOLE_DROP                      318 /* SE_NUM_EVENT_SUB01_ANA_03 (0x1F03) */
/* chapter 12 (documentation/Features/SkyChapter12.md): Red's empty slots 319-328 */
#define SE_SKY_CRYSTAL                        319 /* SE_NUM_EVENT_CRISTAL (0x1418) */
#define SE_SKY_CRYSTAL_CHANGE                 320 /* SE_NUM_EVENT_MAIN15_SUISYOU (0x1C07) */
#define SE_SKY_CRYSTAL_REACT                  321 /* SE_NUM_EVENT_MAIN15_HANNOU (0x1C08) */
#define SE_SKY_CRYSTAL_CRACKLE                322 /* SE_NUM_EVENT_MAIN15_ELECTRIC_L (0x1C09): loops */
#define SE_SKY_PSYCHIC                        323 /* SE_NUM_EVENT_MAIN15_NENRIKI (0x1C0A) */
#define SE_SKY_STANCE                         324 /* SE_NUM_EVENT_MAIN15_KAMAE (0x1C0B) */
#define SE_SKY_WARP                           325 /* SE_NUM_EVENT_MAIN15_WARP (0x1C0D) */
#define SE_SKY_SIREN_LOOP                     326 /* SE_NUM_EVENT_MAIN15_SIREN_L (0x1C0E): loops */
#define SE_SKY_CLUNK                          327 /* SE_NUM_EVENT_MAIN15_GAKON (0x1C1D) */
#define SE_SKY_THUNDER_2                      328 /* SE_NUM_EVENT_MAIN25_THUNDER_01 (0x1E0A) */
#define SE_SKY_HOLE_1                        345 /* SE_NUM_EVENT_MAIN16_HOLE_01 (0x1C0F) */
#define SE_SKY_HOLE_2                        347 /* SE_NUM_EVENT_MAIN16_HOLE_02 (0x1C10) */
#define SE_SKY_HOLE_3                        349 /* SE_NUM_EVENT_MAIN16_HOLE_03 (0x1C1B) */
#define SE_SKY_TREASURE_BOX                  350 /* SE_NUM_EVENT_SUB01_TAKARABAKO (0x1F07) */
#define SE_SKY_DIALGA_GROWL                  373 /* SE_NUM_EVENT_MAIN17_KESSYOU_L (0x1C12): loops */
#define SE_SKY_JAIL_DOOR                     374 /* SE_NUM_EVENT_MAIN17_DOOR (0x1C13) */
#define SE_SKY_SABLEYE_CRY                   375 /* SE_NUM_EVENT_MAIN17_YAMIRAMI_01 (0x1C14) */
#define SE_SKY_BLINDFOLD                     376 /* SE_NUM_EVENT_MAIN17_MEKAKUSHI (0x1C15) */
#define SE_SKY_LUMINOUS_ORB                  377 /* SE_NUM_EVENT_MAIN17_HIKARIDAMA (0x1C17) */
#define SE_SKY_BURROW_OUT                    378 /* SE_NUM_EVENT_MAIN17_APPEAR (0x1C18) */
#define SE_SKY_FOOTSTEPS                     379 /* SE_NUM_EVENT_MAIN17_ASHIOTO (0x1C19) */
#define SE_SKY_STANCE_2                      380 /* SE_NUM_EVENT_MAIN15_KAMAE_02 (0x1C1A) */
#define SE_SKY_SABLEYE_CLAWS                 381 /* SE_NUM_EVENT_MAIN17_YAMIRAMI_02_L (0x1C1C): loops */
#define SE_SKY_FLASH_HEAVY_2                 382 /* SE_NUM_EVENT_EFF_FLASH_HEAVY_02 (0x1406) */
#define SE_SKY_MAIN19_LIGHT_1                389 /* SE_NUM_EVENT_MAIN19_LIGHT_01 (0x1D07) */
#define SE_SKY_MAIN19_LIGHT_3                393 /* SE_NUM_EVENT_MAIN19_LIGHT_03 (0x1D09) */
#define SE_SKY_MAIN19_DARK                   394 /* SE_NUM_EVENT_MAIN19_DARK (0x1D0A) */
#define SE_SKY_MAIN19_LIGHT_4                395 /* SE_NUM_EVENT_MAIN19_LIGHT_04 (0x1D0B) */
#define SE_SKY_MAIN19_WING                   396 /* SE_NUM_EVENT_MAIN19_WING (0x1D0D) */
#define SE_SKY_MAIN19_GLASS                  397 /* SE_NUM_EVENT_MAIN19_GLASS (0x1D0E) */
#define SE_SKY_MAIN19_LIGHT_5                398 /* SE_NUM_EVENT_MAIN19_LIGHT_05 (0x1D0F) */
#define SE_SKY_MAIN19_LIGHT_6                399 /* SE_NUM_EVENT_MAIN19_LIGHT_06 (0x1D18) */

#ifndef __ASSEMBLER__
s32 SkyStory_GetDungeonBgm(s32 defaultSong);
#endif

/* Full-screen cutaways for EoS second-screen art (src/sky_cutaways.c). Their
 * pictures and settings are in events/sky/cutaways.cfg. */
enum {
    SKY_CUTAWAY_SKY_DAY,
    SKY_CUTAWAY_SKY_DUSK,
    /* 2, 3: the storm cliff CGs (now src/sky_storm.c). Ids stay as they
     * were: an object built with the old enum still names the same picture. */
    SKY_CUTAWAY_GUILD_SKY = 4,
    SKY_CUTAWAY_RELIC_FRAGMENT,
    SKY_CUTAWAY_SUNSET_SKY,
    SKY_CUTAWAY_SUNSET_SEA0,
    SKY_CUTAWAY_COUNT = SKY_CUTAWAY_SUNSET_SEA0 + 8,
    /* sequences */
    SKY_CUTAWAY_STORM = 100,
    SKY_CUTAWAY_SUNSET_SEA_ANIM,
    /* boot / title (gSkyTitleArt); these leave the screen black */
    SKY_CUTAWAY_BOOT_SCREENS,
    SKY_CUTAWAY_TITLE_SCREEN,
    /* connected CGs: pan down from EoS's top-screen CG into the scene */
    SKY_CUTAWAY_SKY_DAY_SCROLL,
    SKY_CUTAWAY_GUILD_SKY_SCROLL,
    /* EoS's opening, the Shaymin scene (src/sky_opening.c); leaves the screen black */
    SKY_CUTAWAY_OPENING,
    /* EoS's copyright notice (gSkyTitleArt); leaves the screen black */
    SKY_CUTAWAY_COPYRIGHT,
};

/* Boot and title screens, generated by tools/make_sky_title_screens.py. */
enum {
    SKY_TITLE_NINTENDO,
    SKY_TITLE_ESRB,
    SKY_TITLE_CARD,     /* the logo and emblem; "Press START" is gSkyPressStart* */
    SKY_TITLE_COPYRIGHT,
    SKY_TITLE_ART_COUNT,
};

typedef struct SkyCutawayArt
{
    const u8 *at4px;
    const u8 *pal;
} SkyCutawayArt;

/* SKY_CUTAWAY_COUNT, then the CGs events/sky/cutaways.cfg adds (SKY_CG_COUNT) */
extern const SkyCutawayArt gSkyCutaways[];

/* Gen 4 species and moves (src/data/sky_gen4_data.c, tools/make_sky_gen4_data.py):
 * the sky build reads species, move and learnset data from these tables. */
#include "structs/str_pokemon.h"
#include "moves.h"
extern const MonsterDataEntry gSkyMonsterData[];
extern const MoveDataEntry gSkyMoveData[];
extern const MoveLearnset gSkyMoveLearnsets[];
/* Red species EoS also has: index into gSkyRedLevelData, or -1 (Red's own). */
extern const s16 gSkyRedLevelIndex[];
/* EoS level-up tables, one LZ77 blob a species (tools/lz_chunks.py, from
 * data/sky/level_data.bin): SKY_RED_LEVEL_TABLES for Red species, then one a
 * Gen 4 species, then Munchlax. */
extern const u32 gSkyLevelDataLz[];

/* Gen 4 moves borrow Red effect handlers / animations (src/sky_gen4_moves.c). */
u16 SkyStory_MoveEffectId(u16 moveId);
u16 SkyStory_MoveAnimId(u16 moveId);
extern const SkyCutawayArt gSkyTitleArt[SKY_TITLE_ART_COUNT];
/* "Press START" as OBJ: 64x32 pieces in OBJ 1D order, 16 colours,
 * and x, y, number of pieces (src/sky_title_data.c). */
extern const u8 gSkyPressStartGfx[];
extern const u16 gSkyPressStartPal[];
extern const u8 gSkyPressStartPos[3];
void SkyStory_ShowCutaway_Async(s32 id, s32 frames);
void SkyCutaway_UpdateCover(void);
void SkyCutaway_LoadScrollRow(const u32 *rows, s32 row);   /* a tools/lz_chunks.py pack */
void SkyOpening_Play(void);
/* The opening's scenes use BG2/BG3 as 4bpp layers (src/reg_control.c), and
 * the title fades in from white after the whole opening (as EoS's does). */
extern bool8 gSkyOpeningBg4bpp;
extern bool8 gSkyTitleFromWhite;
#define SKY_OPENING_SCENE_TITLE 0xFE
extern u8 gSkyOpeningScene;
void SkyGroundSprite_DrawActors(s32 x, s32 y);
extern bool8 gSkyCoverActive;

/* Krabby bubbles (src/sky_bubbles.c): SKY_BUBBLES(mode) in scripts. */
enum {
    SKY_BUBBLES_OFF,
    SKY_BUBBLES_KRABBY_SAND,
    SKY_BUBBLES_KRABBY_SUNSET,
    SKY_BUBBLES_BEACH,
    SKY_BUBBLES_RAIN, /* the storm in m01a0102 */
    SKY_BUBBLES_BLIZZARD, /* the Crevice Caves (EoS effects 647 / 648) */
};
void SkyBubbles_Start(s32 mode);
bool8 SkyBubbles_Active(void);
void SkyBubbles_SetBrightness(s32 brightness);
/* SKY_DIM: darken the map and sprites under the rain by level/16 (0: off) */
void SkyBubbles_SetDim(s32 level);
void SkyBubbles_Draw(void);

/* Lightning over the stormy sea (src/sky_storm.c): SKY_STORM_BOLT in scripts. */
void SkyStorm_StartBolt(bool8 clouds);
void SkyStorm_Stop(void);
void SkyStorm_Draw(void);
/* The dimensional scream (src/sky_scream.c): SKY_SCREAM(1) into a vision (ends
 * on white), SKY_SCREAM(2) out of one (from white); 0 stops it. */
void SkyScream_Start(s32 mode);
/* src/sky_sentry_duty.c: EoS QUIZ01 (SKY_SENTRY_DUTY); 0 failed .. 3 perfect */
s32 SkySentryDuty_Play_Async(s32 mode);
/* EoS's small effects on ground actors (src/sky_actor_effect.c, from your EoS
 * ROM at build time): SKY_ACTOR_EFFECT(effect, dy) in an actor's script. */
enum
{
    SKY_EFFECT_NONE,
    SKY_EFFECT_APPLE_ON_HEAD,   /* EoS EFFECT_APPLE_ON_HEAD (624) */
    SKY_EFFECT_EATING,          /* EoS EFFECT_EATING (642) */
    SKY_EFFECT_EATING_SLOW,     /* EoS EFFECT_EATING_SLOW (643) */
    /* chapter 5's Hot Spring: a bather in the water, by depth (EoS 625-629) */
    SKY_EFFECT_STUCK_IN_YELLOW_WATER,
    SKY_EFFECT_STUCK_IN_YELLOW_WATER_DEEP,
    SKY_EFFECT_STUCK_IN_YELLOW_WATER_MEDIUM,
    SKY_EFFECT_STUCK_IN_YELLOW_WATER_MEDIUM2,
    SKY_EFFECT_STUCK_IN_YELLOW_WATER_DEEP2,
    /* chapter 18: Lapras's ripples (EoS 646 blue at the night shore, 664 gold at sunset) */
    SKY_EFFECT_LAPRAS_RIPPLE,
    SKY_EFFECT_LAPRAS_RIPPLE_GOLD,
};
void SkyActorEffect_Set(s32 liveId, s32 effect, s32 dy);
void SkyActorEffect_StopAll(void);
void SkyActorEffect_DrawWater(void); /* before the sprites' flatten (src/ground_sprite.c) */
void SkyActorEffect_Draw(void);
/* The debug menu's Scenes (src/sky_debug_scene.c, the list generated by
 * tools/make_sky_debug_scenes.py into src/data/sky_debug_scenes.h). */
struct ScriptCommand;
struct SkyDebugScene
{
    u8 chapter;
    const u8 *label;    /* EoS script and what happens */
    const u8 *info;     /* its story event and the scenario it starts at */
    const struct ScriptCommand *script;
};
extern const struct SkyDebugScene gSkyDebugScenes[];
extern const s32 gSkyDebugSceneCount;
/* a spare event slot (chapter 3's events end at EVENT_M01E03A_L007): its
 * script is the chosen scene's (GetFunctionScript) */
#define SKY_DEBUG_SCENE_EVENT EVENT_M01E03A_L008
void SkyDebugScene_Request(s32 index);
const struct ScriptCommand *SkyDebugScene_Script(void);
void SkyDebugScene_Poll(void);
void SkyScream_Stop(void);
void SkyScream_Draw(void);
/* Chapter 5's flood in Waterfall Cave's depths (src/sky_flood.c, EoS
 * SpecialActing(7)): SKY_FLOOD(top), its crest `top` px down the screen; 0 stops. */
void SkyFlood_Start(s32 top);
void SkyFlood_Stop(void);
void SkyFlood_Draw(void);
/* src/sky_portal_glow.c: the gap in time's glow on the sea (EoS m24a0204's
 * back_SetEffect(13)): SKY_PORTAL_GLOW(top), its tip `top` px down; 0 stops. */
void SkyPortalGlow_Start(s32 top);
void SkyPortalGlow_Stop(void);
void SkyPortalGlow_Draw(void);
/* Sky Peak's summit haze and its star/sparkles (src/sky_fog.c): SKY_FOG(on)
 * (EoS back_SetWeather(11) / SpecialActing(34)), SKY_STAR(frames)
 * (SpecialActing(16)), SKY_SLUDGE_SPARKLE(frames) (back_SetEffect(17)). */
void SkyFog_Start(s32 on);
void SkyStar_Start(s32 frames);
void SkySludgeSparkle_Start(s32 frames);
void SkyFog_Stop(void);
void SkyFog_Draw(void);
bool8 SkyFog_Active(void);
/* The geyser's foam cap and column (src/sky_geyser.c): SKY_GEYSER(mode). */
#define SKY_GEYSER_OFF    0
#define SKY_GEYSER_RIDE   1
#define SKY_GEYSER_LET_GO 2
void SkyGeyser_Set(s32 liveId, s32 mode);
void SkyGeyser_Stop(void);
void SkyGeyser_Draw(void);
/* EoS's world map marks (src/sky_world_map.c): SKY_WORLD_MARK(what, x, y):
 * 1 the mark, 2 the arrow at map pixel (x, y), 3 the arrow off, 0 all off. */
void SkyWorldMap_Mark(s32 what, s32 x, s32 y);
void SkyWorldMap_Stop(void);
void SkyWorldMap_Draw(void);
void SkyWorldMap_PartClouds(s32 level);
bool8 SkyWorldMap_IsParting(void);
void GroundMap_SkySwapPanel(s32 mapId); /* src/ground_map.c */
extern bool8 gSkyKeepTilemaps;          /* src/ground_bg.c */
extern bool8 gSkyCloudWindow; /* an OBJ window hides BG2 (VBlank_CB) */
/* src/sky_confetti.c: EoS EFFECT_CONFETTI, a burst at a map pixel (SKY_CONFETTI) */
void SkyConfetti_Burst(s32 x, s32 y);
void SkyConfetti_Draw(void);
/* Skuntank's gas (src/sky_gas.c): SKY_GAS / SKY_GAS_MOVE */
void SkyGas_Start(s32 x, s32 y);
void SkyGas_Move(s32 dx, s32 dy);
void SkyGas_Draw(void);
void SkyGas_Reset(void);
void SkyConfetti_Reset(void);
/* the pieces the confetti and the gas share (never on the same map) */
#define SKY_PARTICLE_MAX 48
struct ConfettiPiece
{
    s32 x, y;       /* map pixels, 8.8 */
    s16 vx, vy;     /* 8.8 per frame */
    u8 life;
    u8 shape;       /* the confetti's colour / the gas: 1 a big puff */
};
/* SKY_TEAM_POS (src/ground_lives.c): 1 keeps the hero's and the partner's
 * places and facings, 2 puts them back (and returns the hero's in heroOut). */
struct PixelPos;
bool8 GroundLives_SkyTeamPos(s32 mode, struct PixelPos *heroOut);
/* SKY_SET_LIVES_POS (src/ground_lives.c): put the hero (who 0) or the partner
 * (who 1) at map pixel (x, y), facing dir (EoS SetPositionMark<actor>). */
void GroundLives_SkySetTeamPos(s32 who, s32 x, s32 y, s32 dir);
/* src/ground_map.c: restart the map's palette animations (SKY_MAP_PAL_RESTART). */
void GroundMap_SkyRestartPaletteAnims(void);
/* src/ground_map.c: EoS back_SetBackEffect(n) (SKY_BACK_EFFECT): 3 plays the
 * map's palette animation in a loop (the crew room's lightning), 1 stops it and
 * puts the base palettes back, 2 blends the upper layer over the lower one
 * (v03p09a's time flow). Map changes end every effect. */
void GroundMap_SkyBackEffect(s32 effect);

/* Chapter 2 (documentation/Features/SkyChapter2.md) runs in Red's chapter 2
 * event slots (EVENT_M01E02A_*), which the sky build otherwise never reaches.
 * EVENT_DIVIDE (EVENT_DIVIDE_FIRST) sends scenario (3,0) to (3,1) and
 * SKY_CH2_EVENT, (3,1) to SKY_CH2_EVENT and (3,3) to SKY_CH2_FAINTED_PATH_EVENT,
 * as Red sends them to its own chapter 2's events.
 *   SKY_CH2_EVENT: EoS EVENT_M02_01_02 (m02a0101 .. m02a0202), then free roam
 *     in the guild (gs180 group 0); with SKY_CH2_FLAG_MORNING (a save at the
 *     good night) it starts at the next morning.
 *   SKY_CH2_JOB_EVENT: EoS EVENT_M02_03_04 (leaving B2F in free roam): the
 *     bulletin board, Drenched Bluff's entrance, into the dungeon.
 *   SKY_CH2_START: make DEBUG_BOOT_EVENT=SKY_CH2_START (scenario (3,0), then
 *     EVENT_DIVIDE: the chapter card and chapter 2).
 *   SKY_DEMO_END_EVENT: the save prompt and "The demo ends here" after
 *     chapter 2's good night; Continue from a finished save (scenario (4,0)
 *     or later) shows it again (src/ground_main.c). */
#define SKY_CH2_EVENT              EVENT_M01E02A_L001
#define SKY_CH2_FAINTED_PATH_EVENT EVENT_M01E02A_L001C
#define SKY_CH2_START              EVENT_M01E02A_L003
#define SKY_CH2_JOB_EVENT          EVENT_M01E02A_L001B
#define SKY_DEMO_END_EVENT         EVENT_M01E02A_L005
/* Drenched Bluff (Red's Thunderwave Cave slots, SkyChapter2.md "Drenched
 * Bluff"): after the dungeon, GETOUT_M01E02A runs the cleared event
 * (STARTMODE_DUNGEON_WON: EoS EVENT_M02_09_10) or the fainted event (any
 * other result, leaving early included: EoS EVENT_M02_05_07A, then
 * EVENT_M02_07B back to the bluff). SKY_DRENCHED_BLUFF_DEBUG_EVENT enters
 * the dungeon at scenario (3,3), as m02a0401:
 * make DEBUG_BOOT_EVENT=SKY_DRENCHED_BLUFF_DEBUG_EVENT. */
#define SKY_DRENCHED_BLUFF_DEBUG_EVENT   EVENT_M01E02A_L002
#define SKY_DRENCHED_BLUFF_FAINTED_EVENT EVENT_M01E02A_L004
#define SKY_DRENCHED_BLUFF_CLEARED_EVENT EVENT_M01E02A_L006
/* Chapter 3, Mt. Bristle and its peak (Red's Mt. Steel slots, see
 * documentation/Features/SkyChapter3.md, "Mt. Bristle"): after either run
 * GETOUT_M01E02B (sky version) runs, by DUNGEON_ENTER: Mt. Bristle cleared
 * (2, STARTMODE_DUNGEON_WON) -> SKY_MT_BRISTLE_CLEARED_EVENT (m03a0801 /
 * m03a0901, then the peak: NEXT_DUNGEON SCRIPT_DUNGEON_3); the peak won (3)
 * -> SKY_MT_BRISTLE_PEAK_CLEARED_EVENT (m03a1001); fainted or left early in
 * either -> SKY_MT_BRISTLE_FAINTED_EVENT (EVENT_M03_07A). The debug events
 * enter Mt. Bristle at scenario (4,5) (m03a0601) or the peak at (4,6)
 * (m03a0801): make DEBUG_BOOT_EVENT=SKY_MT_BRISTLE_DEBUG_EVENT or
 * SKY_MT_BRISTLE_PEAK_DEBUG_EVENT. */
#define SKY_MT_BRISTLE_DEBUG_EVENT          EVENT_M01E02B_L001
#define SKY_MT_BRISTLE_PEAK_DEBUG_EVENT     EVENT_M01E02B_L002
#define SKY_MT_BRISTLE_CLEARED_EVENT        EVENT_M01E02B_L005
#define SKY_MT_BRISTLE_FAINTED_EVENT        EVENT_M01E02B_L006
#define SKY_MT_BRISTLE_PEAK_CLEARED_EVENT   EVENT_M01E02B_L008
/* Chapter 3 (documentation/Features/SkyChapter3.md, "What plays") runs in
 * Red's chapter 4 event slots (EVENT_M01E03A_*), which the sky build never
 * reaches; the events are in src/data/ground/sky/sky_ch3_events.h and play
 * gs181's groups (events/sky/scenes/sky_d02p02_scenes.scene).
 *   SKY_CH3_MORNING_EVENT: EVENT_DIVIDE at (4, 0) (chapter 2's good night):
 *     EoS EVENT_HA_KI, c00a0201 (chapter 3's card, the morning, the save),
 *     then free roam in the crew room.
 *   SKY_CH3_ADDRESS_EVENT: leaving the crew room after a morning (EoS
 *     $SCENARIO_MAIN_BIT_FLAG[1]): the morning address (c00a0101), then B2F at
 *     (4, 0) (EoS EVENT_HA_CHO) or, after fainting, m03a0702 (EVENT_M03_07B).
 *   SKY_CH3_TOWN_EVENT: EoS EVENT_M03_01B (B2F's triggers): Treasure Town.
 *   SKY_CH3_DETOUR_EVENT: EVENT_M03_02 (the square's east edge at (4, 1)).
 *   SKY_CH3_KECLEON_EVENT: EVENT_M03_03 (the Kecleon brothers at (4, 1)).
 *   SKY_CH3_VISION_EVENT: EVENT_M03_04 (the square at (4, 2)): the vision.
 *   SKY_CH3_OUTLAW_EVENT: EVENT_M03_05_06 (Bidoof at B1F, "Yes"): the outlaw
 *     board, Drowzee's poster, Mt. Bristle.
 *   SKY_CH3_START: make DEBUG_BOOT_EVENT=SKY_CH3_START (scenario (4, 0), then
 *     EVENT_DIVIDE: the card and chapter 3). */
#define SKY_CH3_MORNING_EVENT      EVENT_M01E03A_L000
#define SKY_CH3_ADDRESS_EVENT      EVENT_M01E03A_L001
#define SKY_CH3_TOWN_EVENT         EVENT_M01E03A_L002
#define SKY_CH3_DETOUR_EVENT       EVENT_M01E03A_L003
#define SKY_CH3_KECLEON_EVENT      EVENT_M01E03A_L004
#define SKY_CH3_VISION_EVENT       EVENT_M01E03A_L005
#define SKY_CH3_OUTLAW_EVENT       EVENT_M01E03A_L006
#define SKY_CH3_START              EVENT_M01E03A_L007
/* Chapter 4 (documentation/Features/SkyChapter4.md, "What plays") runs in
 * Red's chapter 5 event slots (EVENT_M01E04A_*), which the sky build never
 * reaches; the events are in src/data/ground/sky/sky_ch4_events.h and play
 * gs182's groups (events/sky/scenes/sky_d03p01_scenes.scene).
 *   SKY_NEXT_MORNING_EVENT: after chapter 3's dream (m03a1314, (4, 7)): EoS
 *     EVENT_HA_KI, the morning (c00a0201, the save), free roam.
 *   SKY_DAY_END_EVENT: EoS EVENT_HA_YU_KI, from a dungeon's exit after (4, 7)
 *     or a sentry duty: the scenario's job gates, dinner, the good night, the
 *     next morning (chapter 4's card at (5, 0); the demo's end at (6, 0)).
 *   SKY_CH4_MORNING_EVENT: (5, 0): chapter 4's card, the morning, the save.
 *   SKY_CH4_SENTRY_EVENT: leaving the crew room at (5, 0): EoS EVENT_M04_01
 *     and EVENT_M04_02_03 (the sentry duty, its results, the night).
 *   SKY_SENTRY_DUTY_EVENT: Loudred's "Will you go on sentry duty?" from
 *     (5, 5) (EoS HA_MIHARIBAN).
 *   SKY_CH4_START / SKY_CH4_DAYS_START: make DEBUG_BOOT_EVENT=... (scenario
 *     (5, 0) / (4, 7)). */
#define SKY_NEXT_MORNING_EVENT     EVENT_M01E04A_L000
#define SKY_DAY_END_EVENT          EVENT_M01E04A_L001
/* gs181's group with EoS's job rewards (request.ssb), run by SKY_DAY_END_EVENT */
#define SKY_JOB_REWARD_GROUP       70
#define SKY_CH4_MORNING_EVENT      EVENT_M01E04A_L002
#define SKY_CH4_SENTRY_EVENT       EVENT_M01E04A_L003
#define SKY_SENTRY_DUTY_EVENT      EVENT_M01E04A_L004
#define SKY_CH4_START              EVENT_M01E04A_L005
#define SKY_CH4_DAYS_START         EVENT_M01E04A_L006
/* Chapter 5 (documentation/Features/SkyChapter5.md) runs in Red's chapter 6
 * event slots (EVENT_M01E05A_*), src/data/ground/sky/sky_ch5_events.h.
 * Waterfall Cave is Red's Sinister Woods (SCRIPT_DUNGEON_SINISTER_WOODS);
 * after it GETOUT_M01E03A (sky version) runs the cleared event
 * (STARTMODE_DUNGEON_WON: EoS EVENT_M05_06_09) or the fainted one (any other
 * result: EoS EVENT_M05_04). SKY_WATERFALL_CAVE_DEBUG_EVENT enters the
 * dungeon at scenario (6, 4): make DEBUG_BOOT_EVENT=SKY_WATERFALL_CAVE_DEBUG_EVENT. */
#define SKY_WATERFALL_CAVE_DEBUG_EVENT   EVENT_M01E05A_L000
#define SKY_WATERFALL_CAVE_CLEARED_EVENT EVENT_M01E05A_L001
#define SKY_WATERFALL_CAVE_FAINTED_EVENT EVENT_M01E05A_L002
/* SKY_CH5_MORNING_EVENT: (6, 0)'s morning (c00a0201: chapter 5's card, the
 * save), after chapter 4's last day; SKY_CH5_BRIEFING_EVENT: leaving the crew
 * room at (6, 0) (EoS EVENT_M05_01_02); SKY_WATERFALL_CAVE_ENTER_EVENT: the
 * crossroads' "Waterfall Cave" from (6, 2) (EoS ENTER_SCENARIO_DUNGEON:
 * EVENT_M05_03 the first time, EVENT_M05_05 after); SKY_CH5_NIGHT_EVENT: the
 * second half of EVENT_M05_06_09, after the Hot Spring's save (Continue goes
 * on there: SKY_CH5_FLAG_NIGHT); SKY_CH5_START: make DEBUG_BOOT_EVENT=... (the
 * (6, 0) morning). */
#define SKY_CH5_MORNING_EVENT            EVENT_M01E05A_L003
#define SKY_CH5_BRIEFING_EVENT           EVENT_M01E05A_L004
#define SKY_WATERFALL_CAVE_ENTER_EVENT   EVENT_M01E05A_L005
#define SKY_CH5_START                    EVENT_M01E05A_L006
#define SKY_CH5_NIGHT_EVENT              EVENT_M01E05B_L000
/* make DEBUG_BOOT_EVENT=SKY_BOARDS_DEBUG_EVENT: the days of jobs (4, 7), the
 * Job Bulletin Board, then the Outlaw Notice Board (the guild's boards'
 * menus: src/pelipper_board.c), again and again */
#define SKY_BOARDS_DEBUG_EVENT           EVENT_M01E05B_L001

/* make DEBUG_BOOT_EVENT=SKY_DOJO_DEBUG_EVENT: Marowak Dojo's first visit at (6, 2)
 * (m00p0501, then the hall: events/sky/scenes/sky_t01p05_scenes.scene). */
#define SKY_DOJO_DEBUG_EVENT             EVENT_M01E05B_L002

/* make DEBUG_BOOT_EVENT=SKY_JOB_REWARD_DEBUG_EVENT: back from a job run in
 * Drenched Bluff with two jobs done (SKY_DEBUG_JOBS_DONE: an outlaw, a rescue)
 * at (4, 7): the job rewards (gs181 group SKY_JOB_REWARD_GROUP), then the day's
 * end (SKY_DAY_END_EVENT). */
#define SKY_JOB_REWARD_DEBUG_EVENT       EVENT_M01E05B_L003

/* Chapter 6 (documentation/Features/SkyChapter6.md) runs in Red's slots
 * EVENT_M01E05B_L004, _L005 and EVENT_M01E06A_* (not reached in the sky
 * build), src/data/ground/sky/sky_ch6_events.h:
 *   SKY_CH6_MORNING_EVENT: (7, 0)'s morning (c00a0201: chapter 6's card, the
 *     save), after chapter 5's night;
 *   SKY_CH6_ADDRESS_EVENT: leaving the crew room on a (7, x) morning (EoS
 *     EVENT_M06_01, _03, _04 and _05 by the day);
 *   SKY_CH6_B1F_EVENT: the way up to B1F at (7, 1) (EoS EVENT_M06_02);
 *   SKY_CH6_START / SKY_CH6_SENTRY_START: make DEBUG_BOOT_EVENT=... ((7, 0)'s
 *     morning / (7, 2) after EVENT_M06_03: the sentry duty, then Team Skull). */
#define SKY_CH6_MORNING_EVENT            EVENT_M01E05B_L004
#define SKY_CH6_ADDRESS_EVENT            EVENT_M01E05B_L005
#define SKY_CH6_B1F_EVENT                EVENT_M01E06A_L001
/* EoS EVENT_M00_02: Croagunk's Swap Shop opens (sky_ch6_events.h) */
#define SKY_SWAP_OPEN_EVENT              EVENT_M01E08A_T002
#define SKY_CH6_START                    EVENT_M01E06A_L002
#define SKY_CH6_SENTRY_START             EVENT_M01E06A_L003

/* Chapter 6b (EoS's M07 scripts, documentation/Features/SkyChapter6b.md) runs
 * in Red's chapter 8 slots (EVENT_M01E07A_*, not reached in the sky build),
 * src/data/ground/sky/sky_ch6b_events.h:
 *   SKY_CH6B_EVENING_EVENT: (8, 0), after chapter 6's last day (EoS
 *     EVENT_M07_01_02: dinner with Team Skull, the night, the morning);
 *   SKY_CH6B_ADDRESS_EVENT: leaving the crew room on an (8, x) morning (EoS
 *     EVENT_M07_03, _14, _13, HA_CHO_DO by the day);
 *   SKY_APPLE_WOODS_ENTER_EVENT: the crossroads' "Apple Woods" (EoS
 *     EVENT_M07_04 / _06);
 *   SKY_APPLE_WOODS_CLEARED_EVENT / _FAINTED_EVENT: after Apple Woods at
 *     (8, 1)-(8, 2) (EoS EVENT_M07_07_12 / EVENT_M07_05; GETOUT_M01E04A);
 *   SKY_CH6B_START / SKY_APPLE_WOODS_DEBUG_EVENT: make DEBUG_BOOT_EVENT=...
 *     ((8, 0) / into the dungeon at (8, 2)). */
#define SKY_CH6B_EVENING_EVENT            EVENT_M01E07A_L001
#define SKY_CH6B_ADDRESS_EVENT            EVENT_M01E07A_L002
#define SKY_APPLE_WOODS_ENTER_EVENT      EVENT_M01E07A_L003
#define SKY_APPLE_WOODS_CLEARED_EVENT    EVENT_M01E07A_L004
#define SKY_APPLE_WOODS_FAINTED_EVENT    EVENT_M01E07A_L005
#define SKY_CH6B_START                    EVENT_M01E07A_T001
#define SKY_APPLE_WOODS_DEBUG_EVENT      EVENT_M01E07A_T002
/* SKY_CH6B_RETURN_EVENT: EVENT_M07_07_12 after m07a0701's save (Continue goes
 * on there: SKY_CH6B_FLAG_RETURN). */
#define SKY_CH6B_RETURN_EVENT             EVENT_M01E07B_L001
/* make DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT: the crossroads at (8, 7). */
#define SKY_FREE_ROAM_DEBUG_EVENT        EVENT_M01E07B_L002

/* Chapter 7 (EoS's M08 scripts, "The Guild's Big Expedition":
 * documentation/Features/SkyChapter7.md) runs in Red's slots EVENT_M01E07B_L003
 * and on (not reached in the sky build), src/data/ground/sky/sky_ch7_events.h:
 *   SKY_CH7_EVENING_EVENT: (9, 0), after chapter 6b's last day (EoS
 *     EVENT_M08_01_02: the announcement at dinner, Grovyle, the morning);
 *   SKY_CH7_ADDRESS_EVENT: leaving the crew room on a (9, x) morning (EoS
 *     EVENT_M08_03 at (9, 0));
 *   SKY_CH7_DEPART_EVENT: Chatot's "Yes" on B2F at (9, 1) (EoS EVENT_M08_05_06
 *     up to its save), SKY_CH7_SET_OUT_EVENT after the save (Continue goes on
 *     there: SKY_CH7_FLAG_SET_OUT);
 *   SKY_COAST_CHOICE_EVENT / SKY_HORN_CHOICE_EVENT: the camps' way on (EoS
 *     EVENT_M08_09 / EVENT_M08_13);
 *   SKY_CH7_GETOUT_EVENT: after Craggy Coast, Side Path, Mt. Horn, Rock Path
 *     (src/code_80A26CC.c: their scriptID3);
 *   SKY_CH7_START / SKY_COAST_CAMP_DEBUG_EVENT / SKY_HORN_CAMP_DEBUG_EVENT:
 *     make DEBUG_BOOT_EVENT=... ((9, 0) / the camps at (9, 2) and (9, 4)). */
#define SKY_CH7_EVENING_EVENT            EVENT_M01E07B_L003
#define SKY_CH7_ADDRESS_EVENT            EVENT_M01E07B_L004
#define SKY_CH7_DEPART_EVENT             EVENT_M01E07B_L005
#define SKY_CH7_SET_OUT_EVENT            EVENT_M01E07B_T001
#define SKY_COAST_CHOICE_EVENT           EVENT_M01E07B_T002
#define SKY_HORN_CHOICE_EVENT            EVENT_M01E08A_L001
#define SKY_CH7_GETOUT_EVENT             EVENT_M01E08A_L002
#define SKY_CH7_START                    EVENT_M01E08A_L003
#define SKY_COAST_CAMP_DEBUG_EVENT       EVENT_M01E08A_L004
#define SKY_HORN_CAMP_DEBUG_EVENT        EVENT_M01E08A_L005

/* Chapter 8 (EoS's M09 scripts, "Groudon's Heart": documentation/Features/SkyChapter8.md)
 * runs in Red's slots EVENT_M01E08B_*, src/data/ground/sky/sky_ch8_events.h:
 *   SKY_CH8_ARRIVAL_EVENT: (10, 0), after Mt. Horn (EoS EVENT_M09_01);
 *   SKY_BASE_CAMP_WAY_ON_EVENT: the base camp's way on (EVENT_M09_02 / _05);
 *   SKY_CH8_GETOUT_EVENT: after Foggy Forest / Forest Path;
 *   SKY_FOGGY_FOREST_CLEARED_EVENT / SKY_CH8_AFTER_SAVE_EVENT: EVENT_M09_06_07
 *     before / after its save (Continue goes on there: SKY_CH8_FLAG_SAVED);
 *   SKY_CH8_START / SKY_BASE_CAMP_DEBUG_EVENT / SKY_FOGGY_FOREST_DEBUG_EVENT:
 *     make DEBUG_BOOT_EVENT=... ((10, 0) / the camp at (10, 2) / into Foggy Forest). */
#define SKY_CH8_ARRIVAL_EVENT            EVENT_M01E08B_L001
#define SKY_BASE_CAMP_WAY_ON_EVENT       EVENT_M01E08B_L002
#define SKY_CH8_GETOUT_EVENT             EVENT_M01E08B_L003
#define SKY_FOGGY_FOREST_CLEARED_EVENT   EVENT_M01E08B_L004
#define SKY_CH8_AFTER_SAVE_EVENT         EVENT_M01E08B_L005
#define SKY_CH8_START                    EVENT_M01E08B_L006
#define SKY_BASE_CAMP_DEBUG_EVENT        EVENT_M01E08B_T001
#define SKY_FOGGY_FOREST_DEBUG_EVENT     EVENT_M01E08B_T002

/* Chapter 9 (EoS's M10 scripts, "The Mystery of Fogbound Lake":
 * documentation/Features/SkyChapter9.md) runs in Red's slots EVENT_M01E09A_*,
 * src/data/ground/sky/sky_ch9_events.h:
 *   SKY_CH9_ARRIVAL_EVENT: (11, 0), after m09a0701 (EoS EVENT_M10_01);
 *   SKY_STEAM_CAVE_WAY_ON_EVENT / SKY_CH9_LAKESHORE_EVENT: Steam Cave's way on
 *     (EVENT_M10_02 / _03);
 *   SKY_REST_STOP_WAY_ON_EVENT / SKY_CH9_VISION_EVENT: Upper Steam Cave's
 *     (EVENT_M10_06 / _07);
 *   SKY_CH9_GETOUT_EVENT: after Steam Cave / Upper Steam Cave / the peak;
 *   SKY_STEAM_CAVE_PEAK_EVENT: EVENT_M10_09 (the peak, Groudon);
 *   SKY_GROUDON_BEATEN_EVENT / SKY_CH9_AFTER_SAVE_EVENT: EVENT_M10_11_12
 *     before / after its save (Continue goes on there: SKY_CH9_FLAG_SAVED);
 *   SKY_CH9_START / SKY_REST_STOP_DEBUG_EVENT / SKY_STEAM_CAVE_PEAK_DEBUG_EVENT:
 *     make DEBUG_BOOT_EVENT=... ((11, 0) / the rest stop at (11, 4) / the peak).
 * SKY_CH9_NEXT_EVENT: what (12, 0) goes on with. */
#define SKY_CH9_ARRIVAL_EVENT           EVENT_M01E09A_L001
#define SKY_STEAM_CAVE_WAY_ON_EVENT      EVENT_M01E09A_L002
#define SKY_CH9_LAKESHORE_EVENT         EVENT_M01E09A_L003
#define SKY_REST_STOP_WAY_ON_EVENT       EVENT_M01E09A_L004
#define SKY_CH9_VISION_EVENT            EVENT_M01E09A_L005
#define SKY_CH9_GETOUT_EVENT            EVENT_M01E09A_L006
#define SKY_STEAM_CAVE_PEAK_EVENT        EVENT_M01E09A_L007
#define SKY_GROUDON_BEATEN_EVENT         EVENT_M01E09A_L008
#define SKY_CH9_AFTER_SAVE_EVENT        EVENT_M01E09A_L009
#define SKY_CH9_START                   EVENT_M01E09A_L010
#define SKY_REST_STOP_DEBUG_EVENT        EVENT_M01E09A_L011
#define SKY_STEAM_CAVE_PEAK_DEBUG_EVENT  EVENT_M01E09A_L012
#define SKY_CH9_NEXT_EVENT              SKY_CH10_ARRIVAL_EVENT

/* Chapter 10 (EoS's M11 scripts, "Dusknoir": documentation/Features/SkyChapter10.md)
 * runs in Red's slots EVENT_M01E09A_L013 .. EVENT_M01E10A_L002,
 * src/data/ground/sky/sky_ch10_events.h:
 *   SKY_CH10_ARRIVAL_EVENT: (12, 0), after m10a1213 (EoS EVENT_M11_01);
 *   SKY_CH10_ADDRESS_EVENT: leaving the crew room from (12, 0) (EVENT_M11_02,
 *     _04, and chapter 10b's EVENT_M12_01, _03B; SKY_CH3_ADDRESS);
 *   SKY_CH10_TOWN_EVENT: on the way to the west side at (12, 3) (EVENT_M11_05);
 *   SKY_CH10_DAY_END_EVENT: (12, 1)'s and (12, 4)'s ends (EVENT_M11_03, _06_07);
 *   SKY_CH10_START: make DEBUG_BOOT_EVENT=... ((12, 0)).
 * (13, 0)'s morning: chapter 10's day end goes on with c00a0201 (gs181). */
#define SKY_CH10_ARRIVAL_EVENT           EVENT_M01E09A_L013
#define SKY_CH10_ADDRESS_EVENT           EVENT_M01E09A_L014
#define SKY_CH10_TOWN_EVENT              EVENT_M01E09A_L015
#define SKY_CH10_DAY_END_EVENT           EVENT_M01E10A_L001
#define SKY_CH10_START                   EVENT_M01E10A_L002

/* Chapter 10b (EoS's M12 scripts, the second half of its chapter 10:
 * documentation/Features/SkyChapter10b.md) runs in Red's slots
 * EVENT_M01E10A_L003 .. _L008, src/data/ground/sky/sky_ch10b_events.h:
 *   SKY_AMP_PLAINS_ENTER_EVENT: the crossroads' Amp Plains (EVENT_M12_02 / _04);
 *   SKY_FAR_AMP_WAY_ON_EVENT / SKY_CH10B_TOWN_EVENT: the rest stop's way on
 *     (EVENT_M12_05 / _06);
 *   SKY_CH10B_GETOUT_EVENT: after Amp Plains / Far Amp Plains / Amp Clearing;
 *   SKY_CH10B_AFTER_SAVE_EVENT: EVENT_M12_10_12 after its save (Continue goes
 *     on there: SKY_CH10B_FLAG_SAVED);
 *   SKY_CH10B_START: make DEBUG_BOOT_EVENT=... ((13, 0); with DEBUG_BOOT_SCENARIO
 *     the rest stop).
 * (13, 0)'s morning is chapter 10's day end's (SKY_CH10_DAY_END_EVENT). */
#define SKY_AMP_PLAINS_ENTER_EVENT       EVENT_M01E10A_L003
#define SKY_FAR_AMP_WAY_ON_EVENT         EVENT_M01E10A_L004
#define SKY_CH10B_TOWN_EVENT              EVENT_M01E10A_L005
#define SKY_CH10B_GETOUT_EVENT            EVENT_M01E10A_L006
#define SKY_CH10B_AFTER_SAVE_EVENT        EVENT_M01E10A_L007
#define SKY_CH10B_START                   EVENT_M01E10A_L008

/* Chapter 11 (EoS's M13 and M14 scripts, its chapter 11, "Grovyle the Thief":
 * documentation/Features/SkyChapter11.md) runs in Red's slots
 * EVENT_M01E04B_L000 .. _L005 (Red's own chapter of them is never reached in
 * the sky build), src/data/ground/sky/sky_ch11_events.h:
 *   SKY_CH11_ARRIVAL_EVENT: (14, 0), after m12a1201 (EoS EVENT_M13_01);
 *   SKY_CH11_GUILD_EVENT: the gate's way in at (14, 1) (EVENT_M13_03);
 *   SKY_NORTHERN_DESERT_ENTER_EVENT: the crossroads' Northern Desert
 *     (EVENT_M13_04 / _06);
 *   SKY_CH11_GETOUT_EVENT: after Northern Desert (EVENT_M13_05A / _07) and
 *     M14's three dungeons (EVENT_M14_02A .. _08_09, up to its save at
 *     (15, 3): SKY_CH12_MORNING_EVENT goes on);
 *   SKY_CH11_VISION_EVENT: leaving the crew room at (14, 5) (EVENT_M13_09),
 *     then B2F's free roam at (14, 6);
 *   SKY_CH11_START: make DEBUG_BOOT_EVENT=... ((14, 0); DEBUG_BOOT_SCENARIO
 *     14,1 / 14,2 / 14,5 / 15,2 / 15,3: the gate, the crossroads, the desert
 *     cleared, the rest stop, Quicksand Pit cleared). */
#define SKY_CH11_ARRIVAL_EVENT           EVENT_M01E04B_L000
#define SKY_CH11_GUILD_EVENT             EVENT_M01E04B_L001
#define SKY_NORTHERN_DESERT_ENTER_EVENT  EVENT_M01E04B_L002
#define SKY_CH11_GETOUT_EVENT            EVENT_M01E04B_L003
#define SKY_CH11_VISION_EVENT            EVENT_M01E04B_L004
#define SKY_CH11_START                   EVENT_M01E04B_L005
/* and its M14 part: the crossroads' Quicksand Cave (EVENT_M14_01 / _03), the
 * rest stop's way on (EVENT_M14_05) */
#define SKY_QUICKSAND_CAVE_ENTER_EVENT   EVENT_M01E04B_L006
#define SKY_QUICKSAND_WAY_ON_EVENT       EVENT_M01E04B_L007

/* Chapter 12 (EoS's m14a0901 on and its M15 scripts, its chapter 12, "The Only
 * Option": documentation/Features/SkyChapter12.md) runs in Red's post-ending
 * slots EVENT_M02E01A_L001 .. _L003 and EVENT_M02E02A .. D_L001 (Red's
 * scenarios (18, x) on: never reached in the sky build, whose demo ends at
 * (17, 0)), src/data/ground/sky/sky_ch12_events.h:
 *   SKY_CH12_MORNING_EVENT: EVENT_M14_08_09 after its save ((15, 3), bit 8):
 *     the card, the vision of Crystal Lake, the plan, (15, 4);
 *   SKY_CRYSTAL_CAVE_ENTER_EVENT: the crossroads' Crystal Cave (EVENT_M15_01
 *     at (15, 4), _03 at (16, 1), _08 from (16, 2): Crystal Crossing);
 *   SKY_CH12_GETOUT_EVENT: after Crystal Cave (EVENT_M15_02 / _04), Crystal
 *     Crossing (_07 / _09) and Crystal Lake (_10_12, up to its save);
 *   SKY_CRYSTALS_SOLVED_EVENT: the crystals all blue (EVENT_M15_06);
 *   SKY_CRYSTAL_HINT_EVENT: the partner's talk in the crystal room (EVENT_M15_05);
 *   SKY_CH12_AFTER_SAVE_EVENT: EVENT_M15_10_12 after its save: the crew room,
 *     B2F ((17, 0)), the demo's end (EoS's chapter 13 card next);
 *   SKY_CH12_START: make DEBUG_BOOT_EVENT=... ((15, 3) after the save). */
#define SKY_CH12_MORNING_EVENT           EVENT_M02E01A_L001
#define SKY_CRYSTAL_CAVE_ENTER_EVENT     EVENT_M02E01A_L002
#define SKY_CH12_GETOUT_EVENT            EVENT_M02E01A_L003
#define SKY_CRYSTALS_SOLVED_EVENT        EVENT_M02E02A_L001
#define SKY_CH12_AFTER_SAVE_EVENT        EVENT_M02E02B_L001
#define SKY_CH12_START                   EVENT_M02E02C_L001
#define SKY_CRYSTAL_HINT_EVENT           EVENT_M02E02D_L001
/* Chapter 13 (EoS's M16 scripts, its chapter 13, "Dusknoir's Secret":
 * documentation/Features/SkyChapter13.md), src/data/ground/sky/sky_ch13_events.h:
 *   SKY_CH13_START: EVENT_M16_01 after chapter 12 ((17, 1));
 *   SKY_CH13_NIGHT_EVENT: (17, 1)'s day end (EVENT_M16_03 / _04: (17, 3));
 *   SKY_CH13_CAPTURE_EVENT: (17, 3)'s day end (EVENT_M16_05 .. _07: (18, 0),
 *     then chapter 14). */
#define SKY_CH13_START                   EVENT_M02E02F_L001
#define SKY_CH13_NIGHT_EVENT             EVENT_M02E02G_L001
#define SKY_CH13_CAPTURE_EVENT           EVENT_M02E02H_L001
/* Chapter 14 (EoS's M17 scripts, its chapter 14, "Into the Future":
 * documentation/Features/SkyChapter14.md), src/data/ground/sky/sky_ch14_events.h:
 *   SKY_CH14_START: EVENT_M17_01 after chapter 13 ((18, 1));
 *   SKY_CH14_JAILERS_EVENT: the jail's doors (EVENT_M17_02: (18, 2)), then
 *     EVENT_M17_03_05 up to its save;
 *   SKY_CH14_AFTER_SAVE_EVENT: EVENT_M17_03_05 after its save (Continue goes
 *     on there: SKY_CH14_FLAG_SAVED): (18, 3), Chasm Cave's way in;
 *   SKY_CH14_GETOUT_EVENT, SKY_SEALED_HALL_WAY_ON_EVENT: sky_ch14b_events.h.
 */
#define SKY_CH14_START                   EVENT_M02END_L001
#define SKY_CH14_JAILERS_EVENT           EVENT_S00E01A_L003
#define SKY_CH14_AFTER_SAVE_EVENT        EVENT_S00E01A_L004
#define SKY_CH14_GETOUT_EVENT            EVENT_S01E02A_L001
#define SKY_SEALED_HALL_WAY_ON_EVENT     EVENT_S01E02A_L002
/* Bit 8 (EoS's) at (18, 2): m17a0302's compulsory save was made. */
#define SKY_CH14_FLAG_SAVED              8
#define SKY_CH16_FLAG_SAVED              8   /* chapter 16: saved on the way (after its card) */
#define SKY_CH16_FLAG_SAVED_LATER        4   /* ... at Sharpedo Bluff (m20a0207) */
/* Chapter 15 (EoS's m18b1401 and M19 scripts, its chapter 15, "The Secret of
 * the Planet's Paralysis": documentation/Features/SkyChapter15.md),
 * src/data/ground/sky/sky_ch15_events.h:
 *   SKY_CH15_START: EVENT_M18_13_14's card, EVENT_M19_01_02: (20, 1), Dusk
 *     Forest's way in;
 *   SKY_DUSK_FOREST_WAY_ON_EVENT: "Yes" there (EVENT_M19_03 / _04: (20, 2));
 *   SKY_DEEP_DUSK_FOREST_WAY_ON_EVENT: "Yes" at Deep Dusk Forest's (EVENT_M19_08);
 *   SKY_CH15_GETOUT_EVENT: after Dusk Forest (EVENT_M19_05 / _06_07) and Deep
 *     Dusk Forest (EVENT_M19_09 / _10);
 *   SKY_CH15_PASSAGE_EVENT: EVENT_M19_10, the Passage of Time ((21, 0)), the
 *     demo's end (EoS's chapter 16 card next). */
#define SKY_CH15_START                   EVENT_S00E01A_L001
#define SKY_DUSK_FOREST_WAY_ON_EVENT     EVENT_S00E01A_L002
#define SKY_DEEP_DUSK_FOREST_WAY_ON_EVENT EVENT_S01E01A_L002
#define SKY_CH15_GETOUT_EVENT            EVENT_S01E01A_L003
#define SKY_CH15_PASSAGE_EVENT           EVENT_S01E01B_L001
/* Chapter 16 (src/data/ground/sky/sky_ch16_events.h):
 *   SKY_CH16_START: EVENT_M20_01_04: (21, 0), the card, to Brine Cave's way in;
 *   SKY_CH16_AFTER_SAVE_EVENT: Continue after its two saves on the way;
 *   SKY_CH16_GETOUT_EVENT: after Brine Cave (EVENT_M20_06 / _07_09);
 *   SKY_BRINE_CAVE_WAY_ON_EVENT: the way on's "Yes" (EVENT_M20_05). */
#define SKY_CH16_START                   EVENT_S02E01A_L001
#define SKY_CH16_AFTER_SAVE_EVENT        EVENT_S02E01A_L002
#define SKY_CH16_GETOUT_EVENT            EVENT_S02E01A_L003
#define SKY_BRINE_CAVE_WAY_ON_EVENT      EVENT_S02E01A_L004
/* Chapter 17 (src/data/ground/sky/sky_ch17_events.h):
 *   SKY_CH17_START: EVENT_M21_01_03 / _04: (22, 0), the card, to the free roam at (22, 2);
 *   SKY_CH17_NIGHT_EVENT: the day's end at (22, 2) (EVENT_M21_05);
 *   SKY_CH17_SPRING_EVENT: Torkoal at the Hot Spring (EVENT_M21_06). */
#define SKY_CH17_START                   EVENT_S04E01B_L001
#define SKY_CH17_NIGHT_EVENT             EVENT_S04E01C_L001
#define SKY_CH17_SPRING_EVENT            EVENT_S04E01D_L001
/* Chapter 17's second half (src/data/ground/sky/sky_ch17b_events.h): EoS
 * EVENT_M22_01_02 (START: (23, 0)) .. _08, and the beach path (the demo's end). */
#define SKY_CH17B_START                  EVENT_S04E01E_L001
#define SKY_CH17B_LEAVE_EVENT            EVENT_S04E01F_L001
#define SKY_CH17B_DUNGEONS_EVENT         EVENT_S06E01B_L001
#define SKY_CH17B_SQUARE_EVENT           EVENT_S06E01B_L002
#define SKY_CH17B_BLUFF_EVENT            EVENT_S07E01A_L001
#define SKY_CH17B_ROADS_EVENT            EVENT_S07E01A_L002
#define SKY_CH17B_BEACH_EVENT            EVENT_S07E01A_L003
#define SKY_CH18_START                   EVENT_S09E01A_L001
#define SKY_CH18_CAVE                    EVENT_S09E01A_L002
#define SKY_CH18_GETOUT_EVENT            EVENT_S09E01A_L003
#define SKY_CH18_CAVE_ON_EVENT           EVENT_S09E01A_L004   /* the way in's free roam, going on */
#define SKY_CH18_LOWER_ON_EVENT          EVENT_S09E01A_L005   /* the stop's */
#define SKY_CH19_START                   EVENT_S03E01A_L001
#define SKY_CH19_GETOUT_EVENT            EVENT_S03E01A_L002
#define SKY_CH19_ON_EVENT                EVENT_S03E01A_L002L   /* the Hidden Land shore's free roam, going on */
#define SKY_CH19_TOWER_ON_EVENT          EVENT_S05E01A_L001   /* the Temporal Tower entrance's, going on */
/* Chapter 20 (src/data/ground/sky/sky_ch20_events.h): EoS EVENT_M25_01_05
 * .. _12. SKY_CH20_FLAG_INTRO is EoS's bit 8 (the summit intro seen). */
#define SKY_CH20_FLAG_INTRO              8
#define SKY_CH20_START                   EVENT_S06E01A_L001
#define SKY_CH20_GETOUT_EVENT            EVENT_S06E01A_L002
#define SKY_CH20_ON_EVENT                EVENT_S08E01A_L001   /* the Rainbow Stoneship's free roam, going on */
#define SKY_CH20_TOWER_ON_EVENT          EVENT_S08E01A_L002   /* the tower approach's, going on */
/* Chapter 21 (src/data/ground/sky/sky_ch21_events.h): EoS EVENT_M26_01_08,
 * the ending. */
#define SKY_CH21_START                   EVENT_S04E01A_L001
/* The graduation exam (src/data/ground/sky/sky_graduation_events.h): EoS
 * EVENT_S01_01 .. _12. */
#define SKY_GRAD_START                   EVENT_S05E01A_L002
#define SKY_GRAD_GETOUT_EVENT            EVENT_S08E01A_L003
/* Sky Peak's scenes (src/data/ground/sky/sky_peak_events.h): EoS EVENT_S31.
 * The free roams' way-on events run in Red's friend-area dismissal variants
 * EVENT_S08E01A_L008A .. _C (never referenced in the sky build): */
#define SKY_PEAK_START                   EVENT_S05E01A_L002L
#define SKY_PEAK_CLIMB_EVENT             EVENT_S08E01A_L008A   /* a station's upper exit: on to the next clearing */
#define SKY_PEAK_RETURN_EVENT            EVENT_S08E01A_L008B   /* a lower exit answered Yes */
#define SKY_PEAK_FIGHT_EVENT             EVENT_S08E01A_L007    /* out of a boss fight */
/* The ice arc (EoS's S02; src/data/ground/sky/sky_ice_events.h), in Red's
 * unused EVENT_S08E01A_L004 (its start) and _L005 (out of its dungeons). */
#define SKY_ICE_START                    EVENT_S08E01A_L004
#define SKY_ICE_GETOUT_EVENT             EVENT_S08E01A_L005
/* the Crevice Cave rest stop's free roam (scenes g87): on into Lower Crevice
 * Cave, or back to town */
#define SKY_ICE_REST_ON_EVENT            EVENT_S02E02A_L001
#define SKY_ICE_REST_BACK_EVENT          EVENT_S02E02A_L002
/* the Miracle Sea rest stop's free roam (scenes g114): on into the Deep
 * Miracle Sea, or back to town */
#define SKY_SEA_REST_ON_EVENT            EVENT_S02E02A_L003
#define SKY_SEA_REST_BACK_EVENT          EVENT_S02E02A_L003L
/* the Miracle Sea arc's events (src/data/ground/sky/sky_sea_events.h): the
 * morning after a day's end (by scenario), and out of its dungeons */
#define SKY_SEA_MORNING_EVENT            EVENT_S04E01A_L002L
#define SKY_SEA_GETOUT_EVENT             EVENT_S04E01A_L002
/* the Aegis Cave arc (src/data/ground/sky/sky_aegis_events.h): the morning,
 * out of its dungeons, and its rest stops' ways */
#define SKY_AEGIS_START                  EVENT_S09E01A_L005L
#define SKY_AEGIS_GETOUT_EVENT           EVENT_S09E01B_L002L
#define SKY_AEGIS_ON_EVENT               EVENT_S08E01A_L006L
#define SKY_AEGIS_BACK_EVENT             EVENT_S08E01A_L008L
#define SKY_AEGIS_DOOR_EVENT             EVENT_S07E01A_L003L
#define SKY_AEGIS_CHAMBER_EVENT          EVENT_S06E01B_L002L
#define SKY_PEAK_GONDOLA_EVENT           EVENT_S08E01A_L008C   /* Drifblim's gondola (EVENT_LOCAL: the destination; 9 the assembly post) */
/* Spinda's Café's story (EoS EVENT_S30_01 .. _03: documentation/Features/SpindaCafe.md,
 * "Explorers of Sky demake"; src/data/ground/sky/sky_cafe_events.h): gs181's exits
 * into the crossroads at (6, 2)-(6, 3), (7, 2) and (8, 4). In Red's post-ending
 * slot EVENT_M02E02E_L001 (never reached in the sky build). */
#define SKY_CAFE_STORY_EVENT             EVENT_M02E02E_L001
/* EoS's $CRYSTAL_COLOR_01 .. 03 (Crystal Cave's three crystals: 0 red, 1 green,
 * 2 purple, 3 orange, 4 yellow, 5 blue): Red's EVENT_ORNAMENT_01 .. 03, which the
 * sky build has no use for (no save-layout change). */
#define SKY_CRYSTAL_COLOR_1              EVENT_ORNAMENT_01
#define SKY_CRYSTAL_COLOR_2              EVENT_ORNAMENT_02
#define SKY_CRYSTAL_COLOR_3              EVENT_ORNAMENT_03
/* EoS's $SCENARIO_BALANCE_FLAG: the story's bag level (m03a1314 sets 1 after
 * Drowzee, m08a0301 2, m10a1213 3). The bag holds EoS's BAG_CAPACITY_TABLE
 * (arm9: 16, 24, 32, 40, 40, 40, 48, 48) items for it (GetBagCapacity,
 * src/items.c). Red's EVENT_ORNAMENT_04 (s8, kept in the save), which the sky
 * build has no other use for (no save-layout change). */
#define SKY_SCENARIO_BALANCE_FLAG        EVENT_ORNAMENT_04
/* Chapter 11: bit 8 (EoS's) at (15, 3): m14a0804's compulsory save was made;
 * Continue goes on with chapter 12's card (SKY_CH12_MORNING_EVENT). Chapter 12:
 * bit 8 at (16, x): m15b1001's save; Continue goes on with SKY_CH12_AFTER_SAVE_EVENT. */
#define SKY_CH11_FLAG_SAVED              8
#define SKY_CH12_FLAG_SAVED              8

/* A speaker id plus this (MSG_NPC who=X+SKY_SPEAKER_FACE_ONLY): X's face, the
 * speech bubble for its name (EoS message_SetFaceOnly; src/textbox.c). */
#define SKY_SPEAKER_FACE_ONLY 0x1000
/* Plus this: X's face and no name at all (EoS message_SetFaceEmpty: the line
 * says who talks, "Grand Master: ..."). */
#define SKY_SPEAKER_NO_NAME 0x2000

/* src/pelipper_board.c: a day passed; the boards roll new jobs when next opened. */
void SkyBoards_NewDay(void);
/* What Beach Cave's and Drenched Bluff's exits run outside their own
 * chapter: EVENT_DIVIDE, or in the sky build the end of a day (a single
 * line in ground_event_data.h, so the retail build's line numbers stay). */
#ifdef SKY_STORY
#define GETOUT_DUNGEON_NEXT        SKY_DAY_END_EVENT
#else
#define GETOUT_DUNGEON_NEXT        EVENT_DIVIDE
#endif
/* Where Beach Cave's and Drenched Bluff's exits (GETOUT_M01E01A / 02A) send a
 * job run (DUNGEON_ENTER 81: from the crossroads once the dungeon is open and
 * the story is past (3, 3), sub_80A2750). Red's label 1 is GETOUT_R00E01A,
 * Red's Pelipper Post return, whose scene is not in the sky build: the screen
 * stayed black after the dungeon. The sky build takes label 2,
 * GETOUT_DUNGEON_NEXT, as Mt. Bristle's, Waterfall Cave's and Apple Woods'
 * exits do. */
#ifdef SKY_STORY
#define GETOUT_JOB_RUN_LABEL       2
#else
#define GETOUT_JOB_RUN_LABEL       1
#endif
/* EoS's $SCENARIO_MAIN_BIT_FLAG (story flags kept in the save): Red's
 * EVENT_T01P01, Pokémon Square's flags, which the sky build has no use for
 * (no save-layout change). Bit 8 (EoS's): the good night of chapter 2 was
 * saved, chapter 2 goes on from the next morning. */
#define SKY_SCENARIO_MAIN_BIT_FLAG EVENT_T01P01
#define SKY_CH2_FLAG_MORNING       8
/* Bit 7 (EoS's): the morning after fainting in Drenched Bluff was saved
 * (c00a0201); Continue goes on with EVENT_M02_07B. */
#define SKY_CH2_FLAG_FAINTED_MORNING 7
/* Chapter 3: bit 1 (EoS's): a morning was played (c00a0201), the morning
 * address comes when the team leaves the crew room; bit 7 at scenario (4, 0):
 * the morning was saved, Continue goes on in free roam (not the card again);
 * bit 10 (EoS's, set after m03a1314): chapter 3 is done, Continue shows the
 * demo end. */
#define SKY_CH3_FLAG_ADDRESS       1
#define SKY_CH3_FLAG_MORNING       7
#define SKY_CH3_FLAG_DONE          10
/* Bit 12: the demo is done (EoS's chapter 5, scenario (6, 0), reached):
 * Continue shows the demo end. (A save made at chapter 3's old demo end has
 * bit 10 at (4, 7): Continue goes on with the next morning.) */
#define SKY_DEMO_FLAG_DONE         12
/* Bit 2: the campfire of Sky Peak's epilogue was seen (EoS's bit 48; the
 * scene sets it, scenes g76). */
#define SKY_PEAK_FLAG_CAMPFIRE     2
/* Bit 9: past the demo's end, the free roam has begun (after "no new events
 * will occur until an update"): Continue goes straight back to it. */
#define SKY_DEMO_FLAG_ROAM         9
/* Bit 15: Marowak Dojo's first visit (m00p0501) was seen: EoS's
 * $SCENARIO_MAIN_BIT_FLAG[12], whose GBA bit 12 is SKY_DEMO_FLAG_DONE (sharing it
 * sent every Continue after the first visit back to a chapter's start:
 * src/ground_main.c, DEC-186). */
#define SKY_DOJO_FLAG_SEEN         15
/* Bit 13: Chatot's assignment for the day is due (EoS's $SCENARIO_MAIN_BIT_FLAG[10],
 * whose GBA bit 10 is SKY_CH3_FLAG_DONE): set by chapter 3's end and by each day
 * of jobs that ends without moving the story on (EoS EVENT_M03_10_13,
 * EVENT_HA_YU_KI); leaving the crew room after the morning address plays c00a1501
 * and clears it (EoS EVENT_HA_CHO). */
#define SKY_CH4_FLAG_ASSIGNMENT    13
/* Bit 8 (EoS's) at (6, 6): the Hot Spring's save (m05a0606) was made;
 * Continue goes on with the night (SKY_CH5_NIGHT_EVENT), which clears it.
 * (Chapter 2's SKY_CH2_FLAG_MORNING is the same bit, read only at (3, x).) */
#define SKY_CH5_FLAG_NIGHT         8
/* Chapter 6: bit 14, the first (7, 2) morning played EoS EVENT_M06_03: the
 * next one plays EVENT_M06_04 (sentry duty). */
#define SKY_CH6_FLAG_JOBS          14
/* Bit 6: the Assembly's opening (m00p0101) was seen. */
#define SKY_CHIMECHO_FLAG_SEEN     6
/* EoS EVENT_M00_01 (src/data/ground/sky/sky_ch5_events.h), in Red's unreached
 * EVENT_M01E08A_T001. */
#define SKY_ASSEMBLY_EVENT         EVENT_M01E08A_T001
/* Chapter 6b: bit 11 (EoS's): the first of the two days at (8, 7) passed. */
#define SKY_CH6B_FLAG_DAY           11
/* Bit 8 (EoS's) at (8, 3): m07a0701's compulsory save was made; Continue goes
 * on with the return to the guild (SKY_CH6B_RETURN_EVENT). Chapter 5 uses the
 * same bit at (6, 6) (SKY_CH5_FLAG_NIGHT). */
#define SKY_CH6B_FLAG_RETURN        8
/* Chapter 7: bit 8 (EoS's) at (9, 1): m08a0503's compulsory save was made;
 * Continue goes on with the setting out (SKY_CH7_SET_OUT_EVENT). Bit 5 (EoS's):
 * the team chose Side Path at m08a0603 (read by the scene). Bit 4: Chatot's
 * "Yes" (gs187 group 6, when played as a scene). */
#define SKY_CH7_FLAG_SET_OUT       8
#define SKY_CH7_FLAG_DEPART        4
/* Chapter 8: bit 8 (EoS's) at (10, x): m09a0608's compulsory save was made;
 * Continue goes on with m09a0701 (SKY_CH8_AFTER_SAVE_EVENT). */
#define SKY_CH8_FLAG_SAVED         8
/* Chapter 9: bit 8 (EoS's) at (11, 5): m10a1101's compulsory save was made;
 * Continue goes on with Fogbound Lake (SKY_CH9_AFTER_SAVE_EVENT). */
#define SKY_CH9_FLAG_SAVED        8
/* Chapter 10b: bit 8 (EoS's) at (13, 4): m12a1001's compulsory save was made;
 * Continue goes on with Treasure Town and the beach (SKY_CH10B_AFTER_SAVE_EVENT). */
#define SKY_CH10B_FLAG_SAVED        8
bool8 SkyStory_SaveGame(void);
void SkyStory_DemoToTitle(void);
void SkyBubbles_DrawCutaway(void);

/* Beach Cave Pit boss cutscene (src/dungeon_cutscene_beach_cave.c). */
bool8 SkyStory_TrySetBeachCavePitCutscene(void);
void SkyStory_BeachCavePitSetup(void);
void SkyStory_BeachCavePitPreFightDialogue(void);
void SkyStory_HandleBeachCavePitBossFaint(u8 monsterBehavior);
/* Mt. Bristle Peak (src/dungeon_cutscene_mt_bristle.c): Drowzee's closing
 * lines, the boss battle transition, Boss Battle!; the dungeon is won once
 * Drowzee is down. */
bool8 SkyStory_TrySetMtBristlePeakCutscene(void);
void SkyStory_MtBristlePeakSetup(void);
void SkyStory_MtBristlePeakPreFightDialogue(void);
void SkyStory_HandleMtBristlePeakBossFaint(u8 monsterBehavior);
/* Steam Cave Peak (src/dungeon_cutscene_steam_cave.c): the boss battle
 * transition, Boss Battle!; the dungeon is won once Groudon is down. */
bool8 SkyStory_TrySetSteamCavePeakCutscene(void);
void SkyStory_SteamCavePeakSetup(void);
void SkyStory_SteamCavePeakPreFightDialogue(void);
void SkyStory_HandleSteamCavePeakBossFaint(u8 monsterBehavior);
/* Amp Clearing (src/dungeon_cutscene_amp_clearing.c): the boss battle
 * transition, Boss Battle!; the dungeon is won once Manectric and the eight
 * Electrike are down. */
bool8 SkyStory_TrySetAmpClearingCutscene(void);
void SkyStory_AmpClearingSetup(void);
void SkyStory_AmpClearingPreFightDialogue(void);
void SkyStory_HandleAmpClearingBossFaint(struct Entity *fainted);
/* Underground Lake (src/dungeon_cutscene_underground_lake.c): the boss
 * battle transition, Boss Battle!; the dungeon is won once Mesprit is down. */
bool8 SkyStory_TrySetUndergroundLakeCutscene(void);
void SkyStory_UndergroundLakeSetup(void);
void SkyStory_UndergroundLakePreFightDialogue(void);
void SkyStory_HandleUndergroundLakeBossFaint(u8 monsterBehavior);
/* Crystal Lake (src/dungeon_cutscene_crystal_lake.c): the same for Grovyle. */
bool8 SkyStory_TrySetCrystalLakeCutscene(void);
void SkyStory_CrystalLakeSetup(void);
/* Spiritomb's floor (src/dungeon_cutscene_spiritomb.c). */
bool8 SkyStory_TrySetSpiritombCutscene(void);
bool8 SkyStory_TrySetBrinePitCutscene(void);
void SkyStory_BrinePitSetup(void);
void SkyStory_BrinePitPreFightDialogue(void);
void SkyStory_HandleBrinePitBossFaint(u8 monsterBehavior);
void SkyStory_SpiritombSetup(void);
void SkyStory_SpiritombPreFightDialogue(void);
void SkyStory_HandleSpiritombBossFaint(u8 monsterBehavior);
void SkyStory_CrystalLakePreFightDialogue(void);
void SkyStory_HandleCrystalLakeBossFaint(u8 monsterBehavior);
#endif

#endif /* GUARD_SKY_STORY_H */
