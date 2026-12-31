#include "global.h"
#include "globaldata.h"

/*
 * Explorers of Sky demake: ground maps converted from the EoS ROM with
 * tools/convert_eos_ground_map.py. Large maps keep raw BPCs and stream tiles
 * from ROM; maps whose tiles all fit VRAM link them compressed (.bpc.tlz,
 * tools/compress_ground_assets.py). BMAs are GMLZ like the other ground maps.
 */
#ifdef SKY_STORY
#include "data/sky_tile_pools.h"

/* EoS d01p11a: beach by day (streamed) */
const u8 gFileED0111A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0111A.bpl");
const u8 gFileED0111Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0111Ac.bpc.tpk");
const u8 gFileED0111Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0111Am.bma.lz");
/* EoS d01p11b: beach at sunset (streamed) */
const u8 gFileED0111B[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0111B.bpl");
const u8 gFileED0111Bc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0111Bc.bpc.tpk");
const u8 gFileED0111Bm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0111Bm.bma.lz");
/* EoS d01p41a: Beach Cave Pit (streamed) */
const u8 gFileED0141A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0141A.bpl");
const u8 gFileED0141Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0141Ac.bpc.tpk");
const u8 gFileED0141Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0141Am.bma.lz");
/* EoS d02p11a: Drenched Bluff entrance (streamed) */
const u8 gFileED0211A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0211A.bpl");
const u8 gFileED0211Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0211Ac.bpc.tpk");
const u8 gFileED0211Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0211Am.bma.lz");
/* EoS d02p31a: Drenched Bluff's end (streamed; its BPA's frame 0 baked) */
const u8 gFileED0231A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0231A.bpl");
const u8 gFileED0231Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0231Ac.bpc.tpk");
const u8 gFileED0231Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0231Am.bma.lz");
/* EoS d03p11a: Mt. Bristle's entrance */
const u8 gFileED0311A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0311A.bpl");
const u8 gFileED0311Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0311Ac.bpc.tlz");
const u8 gFileED0311Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0311Am.bma.lz");
/* EoS d03p41a: Mt. Bristle's peak (one layer) */
const u8 gFileED0341A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0341A.bpl");
const u8 gFileED0341Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0341Ac.bpc.tlz");
const u8 gFileED0341Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0341Am.bma.lz");
/* EoS g01p01a: Wigglytuff's Guild by day */
const u8 gFileEG0101A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0101A.bpl");
const u8 gFileEG0101Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0101Ac.bpc.tlz");
const u8 gFileEG0101Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0101Am.bma.lz");
/* BPA tile animation */
const u8 gFileEG0101A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0101A1.bpa.tpk");
/* EoS g01p01b: Wigglytuff's Guild, gate open. g01p01b2 (gate closed, at
 * dusk) is EoS's second BMA over the same BPC, BPL and BPA: EG0101B2m */
const u8 gFileEG0101B[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0101B.bpl");
const u8 gFileEG0101Bc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0101Bc.bpc.tlz");
const u8 gFileEG0101Bm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0101Bm.bma.lz");
const u8 gFileEG0101B2m[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0101B2m.bma.lz");
/* torches (BPA tile animation) */
const u8 gFileEG0101B1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0101B1.bpa.tpk");
/* EoS g01p02a: the guild's 1F */
const u8 gFileEG0102A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0102A.bpl");
const u8 gFileEG0102Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0102Ac.bpc.tlz");
const u8 gFileEG0102Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0102Am.bma.lz");
/* EoS g01p03a: the guild's B1F, the bulletin boards (streamed) */
const u8 gFileEG0103A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0103A.bpl");
const u8 gFileEG0103Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0103Ac.bpc.tpk");
const u8 gFileEG0103Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0103Am.bma.lz");
/* EoS g01p04a: the guild's B2F (streamed). g01p04a2 is EoS's second BMA
 * over the same BPC and BPL: EG0104A2m */
const u8 gFileEG0104A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0104A.bpl");
const u8 gFileEG0104Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0104Ac.bpc.tpk");
const u8 gFileEG0104Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0104Am.bma.lz");
const u8 gFileEG0104A2m[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0104A2m.bma.lz");
/* EoS g01p04c: the guild's B2F at night (streamed) */
const u8 gFileEG0104C[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0104C.bpl");
const u8 gFileEG0104Cc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0104Cc.bpc.tpk");
const u8 gFileEG0104Cm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0104Cm.bma.lz");
/* EoS g01p05a: Wigglytuff's room */
const u8 gFileEG0105A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0105A.bpl");
const u8 gFileEG0105Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0105Ac.bpc.tlz");
const u8 gFileEG0105Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0105Am.bma.lz");
/* BPA tile animation */
const u8 gFileEG0105A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0105A1.bpa.tpk");
/* EoS g01p05c: Wigglytuff's room at night */
const u8 gFileEG0105C[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0105C.bpl");
const u8 gFileEG0105Cc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0105Cc.bpc.tlz");
const u8 gFileEG0105Cm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0105Cm.bma.lz");
/* BPA tile animation */
const u8 gFileEG0105C1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0105C1.bpa.tpk");
/* EoS g01p06b: the mess hall (streamed; its BPA's frame 0 baked) */
const u8 gFileEG0106B[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0106B.bpl");
const u8 gFileEG0106Bc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0106Bc.bpc.tpk");
const u8 gFileEG0106Bm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0106Bm.bma.lz");
/* EoS g01p07a: the crew room. g01p07c (night) has EoS's same BPC and BMA
 * and its own BPL (palette animation): EG0107C */
const u8 gFileEG0107A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0107A.bpl");
const u8 gFileEG0107Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0107Ac.bpc.tlz");
const u8 gFileEG0107Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0107Am.bma.lz");
const u8 gFileEG0107C[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0107C.bpl");
/* g01p07c's BPL with EoS's palette animation (the lightning: chapter 3's
 * back_SetBackEffect(3), SKY_BACK_EFFECT; it plays only when a script starts it) */
const u8 gFileEG0107CS[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0107CS.bpl");
/* EoS p01p01a: the crossroads */
const u8 gFileEP0101A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0101A.bpl");
const u8 gFileEP0101Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0101Ac.bpc.tlz");
const u8 gFileEP0101Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0101Am.bma.lz");
/* BPA tile animation */
const u8 gFileEP0101A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0101A1.bpa.tpk");
/* EoS p01p02a: the path from the crossroads to the beach */
const u8 gFileEP0102A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0102A.bpl");
const u8 gFileEP0102Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0102Ac.bpc.tlz");
const u8 gFileEP0102Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0102Am.bma.lz");
/* BPA tile animation */
const u8 gFileEP0102A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0102A1.bpa.tpk");
/* EoS p15p01a: Bidoof's family's lodge (its top-left 19x12 chunks; EoS's BMA is 60x40) */
const u8 gFileEP1501A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP1501A.bpl");
const u8 gFileEP1501Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1501Ac.bpc.tlz");
const u8 gFileEP1501Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1501Am.bma.lz");
/* BPA tile animation */
const u8 gFileEP1501A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1501A1.bpa.tpk");
/* EoS t01p01a: the main square (east): Duskull Bank, Electivire,
 * Chansey, the Dojo; streamed, its river BPA streamed too */
const u8 gFileET0101A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ET0101A.bpl");
const u8 gFileET0101Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ET0101Ac.bpc.tpk");
const u8 gFileET0101Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ET0101Am.bma.lz");
/* river and waterfall (stream BPA) */
const u8 gFileET0101A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ET0101A1.bpa.tpk");
/* EoS t01p02a: the west: Kecleon Market, Kangaskhan Storage, Xatu */
const u8 gFileET0102A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ET0102A.bpl");
const u8 gFileET0102Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ET0102Ac.bpc.tlz");
const u8 gFileET0102Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ET0102Am.bma.lz");
/* BPA tile animation */
const u8 gFileET0102A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ET0102A1.bpa.tpk");
/* EoS v01p01a: storm at sea */
const u8 gFileEV0101A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0101A.bpl");
const u8 gFileEV0101Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0101Ac.bpc.tlz");
const u8 gFileEV0101Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0101Am.bma.lz");
/* waves (BPA tile animation) */
const u8 gFileEV0101A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0101A1.bpa.tpk");
/* EoS v01p04b: Krabby bubbles (streamed) */
const u8 gFileEV0104B[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0104B.bpl");
const u8 gFileEV0104Bc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0104Bc.bpc.tpk");
const u8 gFileEV0104Bm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0104Bm.bma.lz");
/* EoS v01p05b: Krabby at sunset (streamed) */
const u8 gFileEV0105B[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0105B.bpl");
const u8 gFileEV0105Bc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0105Bc.bpc.tpk");
const u8 gFileEV0105Bm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0105Bm.bma.lz");
/* EoS v01p07b: the stormy sea before the cliff (sky, waves, clouds;
 * tools/make_sky_storm_waves_map.py; waves animation: EV0101A1) */
const u8 gFileEV0107B[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0107B.bpl");
const u8 gFileEV0107Bc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0107Bc.bpc.tlz");
const u8 gFileEV0107Bm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0107Bm.bma.lz");
/* EoS v03p03a: behind the boards: Dugtrio's tunnel (m03a0505) */
const u8 gFileEV0303A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0303A.bpl");
const u8 gFileEV0303Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0303Ac.bpc.tlz");
const u8 gFileEV0303Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0303Am.bma.lz");
/* EoS v03p05c: storm clouds (one layer, streamed) */
const u8 gFileEV0305C[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0305C.bpl");
const u8 gFileEV0305Cc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0305Cc.bpc.tpk");
const u8 gFileEV0305Cm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0305Cm.bma.lz");
/* EoS v03p06a: a Time Gear in a forest (streamed) */
const u8 gFileEV0306A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0306A.bpl");
const u8 gFileEV0306Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0306Ac.bpc.tpk");
const u8 gFileEV0306Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0306Am.bma.lz");
/* EoS v03p07a: a Time Gear at an underground lake */
const u8 gFileEV0307A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0307A.bpl");
const u8 gFileEV0307Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0307Ac.bpc.tlz");
const u8 gFileEV0307Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0307Am.bma.lz");
/* EoS v03p08a: a Time Gear in a volcano */
const u8 gFileEV0308A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0308A.bpl");
const u8 gFileEV0308Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0308Ac.bpc.tlz");
const u8 gFileEV0308Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0308Am.bma.lz");
/* EoS v03p09a: time flowing (palette animation; streamed) */
const u8 gFileEV0309A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0309A.bpl");
const u8 gFileEV0309Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0309Ac.bpc.tlz");
const u8 gFileEV0309Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0309Am.bma.lz");
/* EoS v03p11a: the dream: Grovyle running through the rain (streamed) */
const u8 gFileEV0311A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0311A.bpl");
const u8 gFileEV0311Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0311Ac.bpc.tpk");
const u8 gFileEV0311Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0311Am.bma.lz");
/* EoS v03p12a: the dream: Grovyle close up, his silhouette (streamed) */
const u8 gFileEV0312A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0312A.bpl");
const u8 gFileEV0312Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0312Ac.bpc.tpk");
const u8 gFileEV0312Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0312Am.bma.lz");
/* v02p03a: the sentry post under the grate (m02a0104), streamed */
const u8 gFileEV0203A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0203A.bpl");
const u8 gFileEV0203Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0203Ac.bpc.tpk");
const u8 gFileEV0203Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0203Am.bma.lz");
/* v02p08a: the Exploration Team Kit, opened (m02a0110) */
const u8 gFileEV0208A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0208A.bpl");
const u8 gFileEV0208Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0208Ac.bpc.tlz");
const u8 gFileEV0208Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0208Am.bma.lz");

/* Sharpedo Bluff (h01p99a), converted by tools/convert_eos_ground_map.py. */
const u8 gFileEH0199A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EH0199A.bpl");
const u8 gFileEH0199Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0199Ac.bpc.tpk");
const u8 gFileEH0199Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0199Am.bma.lz");
/* the sea (stream BPA) */
const u8 gFileEH0199A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0199A1.bpa.tpk");

/* The crew quarters (g01p08a corridor, g01p09a Sunflora's room, g01p10a
 * Bidoof's room): converted from EoS, as Sharpedo Bluff. */
const u8 gFileEG0108A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0108A.bpl");
const u8 gFileEG0108Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0108Ac.bpc.tlz");
const u8 gFileEG0108Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0108Am.bma.lz");
const u8 gFileEG0109A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0109A.bpl");
const u8 gFileEG0109Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0109Ac.bpc.tlz");
const u8 gFileEG0109Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0109Am.bma.lz");
const u8 gFileEG0110A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0110A.bpl");
const u8 gFileEG0110Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0110Ac.bpc.tlz");
const u8 gFileEG0110Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0110Am.bma.lz");
const u8 gFileEG0110A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0110A1.bpa.tpk");

/* Chapter 4 (documentation/Features/SkyChapter4.md): v04p01a, the guild and
 * the sentry tunnel cut away (m04a0105). */
const u8 gFileEV0401A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0401A.bpl");
const u8 gFileEV0401Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0401Ac.bpc.tlz");
const u8 gFileEV0401Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0401Am.bma.lz");

/* Chapter 5 (documentation/Features/SkyChapter5.md): the Waterfall Cave, the
 * Hot Spring, the visions. */
const u8 gFileED0411A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0411A.bpl");
const u8 gFileED0411Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0411Ac.bpc.tpk");
const u8 gFileED0411Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0411Am.bma.lz");
/* the waterfall's BPA tile animation, streamed (stream BPA: tools/convert_eos_ground_map.py) */
const u8 gFileED0411A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0411A1.bpa.tpk");
const u8 gFileED0412A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0412A.bpl");
const u8 gFileED0412Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0412Ac.bpc.tpk");
const u8 gFileED0412Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0412Am.bma.lz");
const u8 gFileED0431A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0431A.bpl");
const u8 gFileED0431Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0431Ac.bpc.tpk");
const u8 gFileED0431Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0431Am.bma.lz");
const u8 gFileEP0201A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0201A.bpl");
const u8 gFileEP0201Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0201Ac.bpc.tpk");
const u8 gFileEP0201Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0201Am.bma.lz");
const u8 gFileEV0501A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0501A.bpl");
const u8 gFileEV0501Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0501Ac.bpc.tlz");
const u8 gFileEV0501Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0501Am.bma.lz");
const u8 gFileEV0502A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0502A.bpl");
const u8 gFileEV0502Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0502Ac.bpc.tpk");
const u8 gFileEV0502Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0502Am.bma.lz");
const u8 gFileEV0503A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0503A.bpl");
const u8 gFileEV0503Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0503Ac.bpc.tlz");
const u8 gFileEV0503Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0503Am.bma.lz");
const u8 gFileES0101A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ES0101A.bpl");
const u8 gFileES0101Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ES0101Ac.bpc.tpk");
const u8 gFileES0101Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ES0101Am.bma.lz");
const u8 gFileES0201A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ES0201A.bpl");
const u8 gFileES0201Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ES0201Ac.bpc.tlz");
const u8 gFileES0201Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ES0201Am.bma.lz");
const u8 gFileET0103A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ET0103A.bpl");
const u8 gFileET0103Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ET0103Ac.bpc.tpk");
const u8 gFileET0103Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ET0103Am.bma.lz");
const u8 gFileED0511A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0511A.bpl");
const u8 gFileED0511Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0511Ac.bpc.tpk");
const u8 gFileED0511Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0511Am.bma.lz");
const u8 gFileED0531A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0531A.bpl");
const u8 gFileED0531Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0531Ac.bpc.tpk");
const u8 gFileED0531Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0531Am.bma.lz");
const u8 gFileEP0104A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0104A.bpl");
const u8 gFileEP0104Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0104Ac.bpc.tpk");
const u8 gFileEP0104Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0104Am.bma.lz");
const u8 gFileED0611A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0611A.bpl");
const u8 gFileED0611Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0611Ac.bpc.tpk");
const u8 gFileED0611Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0611Am.bma.lz");
const u8 gFileED0711A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0711A.bpl");
const u8 gFileED0711Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0711Ac.bpc.tpk");
const u8 gFileED0711Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0711Am.bma.lz");
const u8 gFileED0811A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0811A.bpl");
const u8 gFileED0811Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0811Ac.bpc.tpk");
const u8 gFileED0811Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0811Am.bma.lz");
const u8 gFileEP0301A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0301A.bpl");
const u8 gFileEP0301Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0301Ac.bpc.tpk");
const u8 gFileEP0301Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0301Am.bma.lz");
/* the waterfall's BPA tile animation, streamed (stream BPA: tools/convert_eos_ground_map.py) */
const u8 gFileEP0301A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0301A1.bpa.tpk");
const u8 gFileEV0904A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0904A.bpl");
const u8 gFileEV0904Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0904Ac.bpc.tpk");
const u8 gFileEV0904Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0904Am.bma.lz");
const u8 gFileED0911A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED0911A.bpl");
const u8 gFileED0911Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0911Ac.bpc.tpk");
const u8 gFileED0911Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED0911Am.bma.lz");
const u8 gFileED1021A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1021A.bpl");
const u8 gFileED1021Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1021Ac.bpc.tlz");
const u8 gFileED1021Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1021Am.bma.lz");
const u8 gFileED1041A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1041A.bpl");
const u8 gFileED1041Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1041Ac.bpc.tpk");
const u8 gFileED1041Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1041Am.bma.lz");
const u8 gFileEP0401C[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0401C.bpl");
const u8 gFileEP0401Cc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0401Cc.bpc.tpk");
const u8 gFileEP0401Cm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0401Cm.bma.lz");
const u8 gFileEV1001C[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1001C.bpl");
const u8 gFileEV1001C1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1001C1.bpa.tpk");
const u8 gFileEV1001Cc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1001Cc.bpc.tlz");
const u8 gFileEV1001Cm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1001Cm.bma.lz");
const u8 gFileEV1003C[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1003C.bpl");
const u8 gFileEV1003C1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1003C1.bpa.tpk");
const u8 gFileEV1003Cc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1003Cc.bpc.tpk");
const u8 gFileEV1003Cm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1003Cm.bma.lz");
const u8 gFileEG0101C[] ALIGNED(4) = INCBIN_U8("data/map_bg/EG0101C.bpl");
const u8 gFileEG0101Cc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0101Cc.bpc.tpk");
const u8 gFileEG0101Cm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EG0101Cm.bma.lz");
const u8 gFileED1111A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1111A.bpl");
const u8 gFileED1111Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1111Ac.bpc.tpk");
const u8 gFileED1111Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1111Am.bma.lz");
const u8 gFileED1241A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1241A.bpl");
const u8 gFileED1241Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1241Ac.bpc.tpk");
const u8 gFileED1241Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1241Am.bma.lz");
const u8 gFileED1311A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1311A.bpl");
const u8 gFileED1311Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1311Ac.bpc.tpk");
const u8 gFileED1311Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1311Am.bma.lz");
const u8 gFileED1411A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1411A.bpl");
const u8 gFileED1411Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1411Ac.bpc.tlz");
const u8 gFileED1411Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1411Am.bma.lz");
const u8 gFileEW0002Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0002Ac.bpc.tpk");
const u8 gFileEW0002Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0002Am.bma.lz");
const u8 gFileEW0003Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0003Ac.bpc.tpk");
const u8 gFileEW0003Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0003Am.bma.lz");
const u8 gFileED1412A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1412A.bpl");
const u8 gFileED1412A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1412A1.bpa.tpk");
const u8 gFileED1412Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1412Ac.bpc.tlz");
const u8 gFileED1412Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1412Am.bma.lz");
const u8 gFileED1541A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1541A.bpl");
const u8 gFileED1541Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1541Ac.bpc.tlz");
const u8 gFileED1541Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1541Am.bma.lz");
const u8 gFileEV1403A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1403A.bpl");
const u8 gFileEV1403Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1403Ac.bpc.tpk");
const u8 gFileEV1403Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1403Am.bma.lz");
const u8 gFileEV1404A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1404A.bpl");
const u8 gFileEV1404Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1404Ac.bpc.tpk");
const u8 gFileEV1404Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1404Am.bma.lz");
const u8 gFileEW0004Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0004Ac.bpc.tpk");
const u8 gFileEW0004Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0004Am.bma.lz");
const u8 gFileED1611A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1611A.bpl");
const u8 gFileED1611Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1611Ac.bpc.tpk");
const u8 gFileED1611Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1611Am.bma.lz");
const u8 gFileED1631A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1631A.bpl");
const u8 gFileED1631Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1631Ac.bpc.tpk");
const u8 gFileED1631Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1631Am.bma.lz");
const u8 gFileED1711A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1711A.bpl");
const u8 gFileED1711Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1711Ac.bpc.tpk");
const u8 gFileED1711Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1711Am.bma.lz");
const u8 gFileED1731A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1731A.bpl");
const u8 gFileED1731Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1731Ac.bpc.tpk");
const u8 gFileED1731Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1731Am.bma.lz");
const u8 gFileED1732A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1732A.bpl");
const u8 gFileED1732Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1732Ac.bpc.tpk");
const u8 gFileED1732Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1732Am.bma.lz");
const u8 gFileED1733A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1733A.bpl");
const u8 gFileED1733Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1733Ac.bpc.tpk");
const u8 gFileED1733Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1733Am.bma.lz");
const u8 gFileED1734A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1734A.bpl");
const u8 gFileED1734Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1734Ac.bpc.tpk");
const u8 gFileED1734Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1734Am.bma.lz");
const u8 gFileED1745A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1745A.bpl");
const u8 gFileED1745Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1745Ac.bpc.tpk");
const u8 gFileED1745Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1745Am.bma.lz");
const u8 gFileEV1501A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1501A.bpl");
const u8 gFileEV1501Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1501Ac.bpc.tpk");
const u8 gFileEV1501Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1501Am.bma.lz");
const u8 gFileEV1502A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1502A.bpl");
const u8 gFileEV1502Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1502Ac.bpc.tpk");
const u8 gFileEV1502Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1502Am.bma.lz");
const u8 gFileEW0005Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0005Ac.bpc.tpk");
const u8 gFileEW0005Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0005Am.bma.lz");
const u8 gFileEP0103Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0103Ac.bpc.tlz");
const u8 gFileEP0103Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0103Am.bma.lz");
const u8 gFileEX1602A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EX1602A.bpl");
const u8 gFileEX1602A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_anim/EX1602A1.bpa");
const u8 gFileEX1602Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EX1602Ac.bpc.tlz");
const u8 gFileEX1602Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EX1602Am.bma.lz");
const u8 gFileEX1703A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EX1703A.bpl");
const u8 gFileEX1703Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EX1703Ac.bpc.tpk");
const u8 gFileEX1703Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EX1703Am.bma.lz");
const u8 gFileEV1702A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1702A.bpl");
const u8 gFileEV1702Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1702Ac.bpc.tpk");
const u8 gFileEV1702Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1702Am.bma.lz");
const u8 gFileEP0501A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0501A.bpl");
const u8 gFileEP0501Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0501Ac.bpc.tlz");
const u8 gFileEP0501Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0501Am.bma.lz");
const u8 gFileEP0502A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0502A.bpl");
const u8 gFileEP0502Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0502Ac.bpc.tlz");
const u8 gFileEP0502Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0502Am.bma.lz");
const u8 gFileEP0503A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0503A.bpl");
const u8 gFileEP0503Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0503Ac.bpc.tlz");
const u8 gFileEP0503Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0503Am.bma.lz");
const u8 gFileEP0504A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0504A.bpl");
const u8 gFileEP0504Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0504Ac.bpc.tpk");
const u8 gFileEP0504Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0504Am.bma.lz");
const u8 gFileED1811A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1811A.bpl");
const u8 gFileED1811Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1811Ac.bpc.tpk");
const u8 gFileED1811Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1811Am.bma.lz");
const u8 gFileEP0502A2m[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0502A2m.bma.lz");
const u8 gFileED1911A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1911A.bpl");
const u8 gFileED1911Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1911Ac.bpc.tpk");
const u8 gFileED1911Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1911Am.bma.lz");
const u8 gFileED2011A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2011A.bpl");
const u8 gFileED2011Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2011Ac.bpc.tpk");
const u8 gFileED2011Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2011Am.bma.lz");
const u8 gFileED2121A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2121A.bpl");
const u8 gFileED2121Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2121Ac.bpc.tlz");
const u8 gFileED2121Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2121Am.bma.lz");
const u8 gFileED2141A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2141A.bpl");
const u8 gFileED2141Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2141Ac.bpc.tpk");
const u8 gFileED2141Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2141Am.bma.lz");
const u8 gFileEP0601A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0601A.bpl");
const u8 gFileEP0601Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0601Ac.bpc.tpk");
const u8 gFileEP0601Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0601Am.bma.lz");
const u8 gFileEP0701A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0701A.bpl");
const u8 gFileEP0701Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0701Ac.bpc.tpk");
const u8 gFileEP0701Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0701Am.bma.lz");
const u8 gFileED2211A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2211A.bpl");
const u8 gFileED2211Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2211Ac.bpc.tpk");
const u8 gFileED2211Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2211Am.bma.lz");
const u8 gFileEP0801A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0801A.bpl");
const u8 gFileEP0801Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0801Ac.bpc.tpk");
const u8 gFileEP0801Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0801Am.bma.lz");
const u8 gFileED2311A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2311A.bpl");
const u8 gFileED2311Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2311Ac.bpc.tpk");
const u8 gFileED2311Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2311Am.bma.lz");
const u8 gFileEP0901A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP0901A.bpl");
const u8 gFileEP0901Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0901Ac.bpc.tlz");
const u8 gFileEP0901Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP0901Am.bma.lz");
const u8 gFileEV1901A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1901A.bpl");
const u8 gFileEV1901Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1901Ac.bpc.tlz");
const u8 gFileEV1901Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1901Am.bma.lz");
const u8 gFileEV1902A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1902A.bpl");
const u8 gFileEV1902Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1902Ac.bpc.tlz");
const u8 gFileEV1902Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1902Am.bma.lz");
const u8 gFileEV1903A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1903A.bpl");
const u8 gFileEV1903Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1903Ac.bpc.tpk");
const u8 gFileEV1903Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1903Am.bma.lz");
const u8 gFileEV1904A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1904A.bpl");
const u8 gFileEV1904Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1904Ac.bpc.tlz");
const u8 gFileEV1904Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1904Am.bma.lz");
const u8 gFileEV1905A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1905A.bpl");
const u8 gFileEV1905Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1905Ac.bpc.tlz");
const u8 gFileEV1905Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1905Am.bma.lz");
const u8 gFileEV1906A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV1906A.bpl");
const u8 gFileEV1906Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1906Ac.bpc.tlz");
const u8 gFileEV1906Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV1906Am.bma.lz");
const u8 gFileED2411A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2411A.bpl");
const u8 gFileED2411Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2411Ac.bpc.tpk");
const u8 gFileED2411Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2411Am.bma.lz");
const u8 gFileED2431B[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2431B.bpl");
const u8 gFileED2431Bc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2431Bc.bpc.tpk");
const u8 gFileED2431Bm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2431Bm.bma.lz");
const u8 gFileEH0199D[] ALIGNED(4) = INCBIN_U8("data/map_bg/EH0199D.bpl");
const u8 gFileEH0199D1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0199D1.bpa.tpk");
const u8 gFileEH0199Dc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0199Dc.bpc.tpk");
const u8 gFileEH0199Dm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0199Dm.bma.lz");
const u8 gFileEH0199E[] ALIGNED(4) = INCBIN_U8("data/map_bg/EH0199E.bpl");
const u8 gFileEH0299A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EH0299A.bpl");
const u8 gFileEH0299A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0299A1.bpa.tpk");
const u8 gFileEH0299Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0299Ac.bpc.tpk");
const u8 gFileEH0299Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0299Am.bma.lz");
const u8 gFileEH0299C[] ALIGNED(4) = INCBIN_U8("data/map_bg/EH0299C.bpl");
const u8 gFileEH0299C1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0299C1.bpa.tpk");
const u8 gFileEH0299Cc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0299Cc.bpc.tpk");
const u8 gFileEH0299Cm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EH0299Cm.bma.lz");
const u8 gFileEP2601A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP2601A.bpl");
const u8 gFileEP2601Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP2601Ac.bpc.tpk");
const u8 gFileEP2601Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP2601Am.bma.lz");
const u8 gFileEV0103A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0103A.bpl");
const u8 gFileEV0103Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0103Ac.bpc.tlz");
const u8 gFileEV0103Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0103Am.bma.lz");
const u8 gFileEV0206A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0206A.bpl");
const u8 gFileEV0206Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0206Ac.bpc.tlz");
const u8 gFileEV0206Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0206Am.bma.lz");
const u8 gFileEV0306B[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV0306B.bpl");
const u8 gFileEV0306Bc[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0306Bc.bpc.tpk");
const u8 gFileEV0306Bm[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0306Bm.bma.lz");
const u8 gFileEV2101A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2101A.bpl");
const u8 gFileEV2101Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2101Ac.bpc.tlz");
const u8 gFileEV2101Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2101Am.bma.lz");
const u8 gFileEV2102A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2102A.bpl");
const u8 gFileEV2102Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2102Ac.bpc.tlz");
const u8 gFileEV2102Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2102Am.bma.lz");
const u8 gFileEV2102B[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2102B.bpl");
const u8 gFileEV2203A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2203A.bpl");
const u8 gFileEV2203Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2203Ac.bpc.tpk");
const u8 gFileEV2203Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2203Am.bma.lz");
const u8 gFileEP1001A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP1001A.bpl");
const u8 gFileEP1001A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1001A1.bpa.tpk");
const u8 gFileEP1001Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1001Ac.bpc.tlz");
const u8 gFileEP1001Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1001Am.bma.lz");
const u8 gFileEV2301A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2301A.bpl");
const u8 gFileEV2301Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2301Ac.bpc.tpk");
const u8 gFileEV2301Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2301Am.bma.lz");
const u8 gFileEV2304A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2304A.bpl");
const u8 gFileEV2304A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2304A1.bpa.tpk");
const u8 gFileEV2304Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2304Ac.bpc.tlz");
const u8 gFileEV2304Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2304Am.bma.lz");
const u8 gFileED2511A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2511A.bpl");
const u8 gFileED2511Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2511Ac.bpc.tpk");
const u8 gFileED2511Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2511Am.bma.lz");
const u8 gFileED2621A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2621A.bpl");
const u8 gFileED2621Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2621Ac.bpc.tlz");
const u8 gFileED2621Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2621Am.bma.lz");
const u8 gFileED2631A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2631A.bpl");
const u8 gFileED2631Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2631Ac.bpc.tpk");
const u8 gFileED2631Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2631Am.bma.lz");
const u8 gFileED2643A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2643A.bpl");
const u8 gFileED2643Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2643Ac.bpc.tpk");
const u8 gFileED2643Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2643Am.bma.lz");
const u8 gFileEP1101A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP1101A.bpl");
const u8 gFileEP1101A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1101A1.bpa.tpk");
const u8 gFileEP1101Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1101Ac.bpc.tpk");
const u8 gFileEP1101Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1101Am.bma.lz");
const u8 gFileED1221A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1221A.bpl");
const u8 gFileED1221Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1221Ac.bpc.tlz");
const u8 gFileED1221Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1221Am.bma.lz");
const u8 gFileED1521A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED1521A.bpl");
const u8 gFileED1521Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1521Ac.bpc.tlz");
const u8 gFileED1521Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED1521Am.bma.lz");
const u8 gFileEV2401A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2401A.bpl");
const u8 gFileEV2401A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2401A1.bpa.tpk");
const u8 gFileEV2401Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2401Ac.bpc.tlz");
const u8 gFileEV2401Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2401Am.bma.lz");
const u8 gFileEV2402A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2402A.bpl");
const u8 gFileEV2402A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2402A1.bpa.tpk");
const u8 gFileEV2402Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2402Ac.bpc.tlz");
const u8 gFileEV2402Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2402Am.bma.lz");
const u8 gFileEV2403A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2403A.bpl");
const u8 gFileEV2403Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2403Ac.bpc.tpk");
const u8 gFileEV2403Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2403Am.bma.lz");
const u8 gFileEV2404A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2404A.bpl");
const u8 gFileEV2404Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2404Ac.bpc.tlz");
const u8 gFileEV2404Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2404Am.bma.lz");
const u8 gFileEV2405A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2405A.bpl");
const u8 gFileEV2405Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2405Ac.bpc.tpk");
const u8 gFileEV2405Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2405Am.bma.lz");
const u8 gFileEV2406A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2406A.bpl");
const u8 gFileEV2406Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2406Ac.bpc.tlz");
const u8 gFileEV2406Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2406Am.bma.lz");
const u8 gFileEV2409A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2409A.bpl");
const u8 gFileEV2409A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2409A1.bpa.tpk");
const u8 gFileEV2409Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2409Ac.bpc.tlz");
const u8 gFileEV2409Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2409Am.bma.lz");
const u8 gFileED2711A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2711A.bpl");
const u8 gFileED2711A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2711A1.bpa.tpk");
const u8 gFileED2711Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2711Ac.bpc.tlz");
const u8 gFileED2711Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2711Am.bma.lz");
const u8 gFileED2821A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2821A.bpl");
const u8 gFileED2821Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2821Ac.bpc.tlz");
const u8 gFileED2821Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2821Am.bma.lz");
const u8 gFileED2831A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2831A.bpl");
const u8 gFileED2831Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2831Ac.bpc.tpk");
const u8 gFileED2831Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2831Am.bma.lz");
const u8 gFileED2832A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2832A.bpl");
const u8 gFileED2832Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2832Ac.bpc.tpk");
const u8 gFileED2832Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2832Am.bma.lz");
const u8 gFileED2833A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2833A.bpl");
const u8 gFileED2833Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2833Ac.bpc.tlz");
const u8 gFileED2833Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2833Am.bma.lz");
const u8 gFileED2844A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2844A.bpl");
const u8 gFileED2844Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2844Ac.bpc.tlz");
const u8 gFileED2844Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2844Am.bma.lz");
const u8 gFileED2911A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED2911A.bpl");
const u8 gFileED2911Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2911Ac.bpc.tpk");
const u8 gFileED2911Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED2911Am.bma.lz");
const u8 gFileED3021A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3021A.bpl");
const u8 gFileED3021Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3021Ac.bpc.tlz");
const u8 gFileED3021Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3021Am.bma.lz");
const u8 gFileED3041A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3041A.bpl");
const u8 gFileED3041Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3041Ac.bpc.tpk");
const u8 gFileED3041Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3041Am.bma.lz");
const u8 gFileEP1201A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP1201A.bpl");
const u8 gFileEP1201Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1201Ac.bpc.tlz");
const u8 gFileEP1201Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1201Am.bma.lz");
const u8 gFileEP1202A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP1202A.bpl");
const u8 gFileEP1202Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1202Ac.bpc.tpk");
const u8 gFileEP1202Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1202Am.bma.lz");
const u8 gFileEP1301A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP1301A.bpl");
const u8 gFileEP1301Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1301Ac.bpc.tpk");
const u8 gFileEP1301Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1301Am.bma.lz");
const u8 gFileED3032A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3032A.bpl");
const u8 gFileED3032Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3032Ac.bpc.tpk");
const u8 gFileED3032Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3032Am.bma.lz");
const u8 gFileED3033A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3033A.bpl");
const u8 gFileED3033Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3033Ac.bpc.tpk");
const u8 gFileED3033Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3033Am.bma.lz");
const u8 gFileEV2602A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2602A.bpl");
const u8 gFileEV2602Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2602Ac.bpc.tlz");
const u8 gFileEV2602Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2602Am.bma.lz");
const u8 gFileEV2603A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2603A.bpl");
const u8 gFileEV2603Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2603Ac.bpc.tpk");
const u8 gFileEV2603Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2603Am.bma.lz");
const u8 gFileEV2605A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2605A.bpl");
const u8 gFileEV2605Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2605Ac.bpc.tlz");
const u8 gFileEV2605Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2605Am.bma.lz");
const u8 gFileEV2607A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2607A.bpl");
const u8 gFileEV2607Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2607Ac.bpc.tpk");
const u8 gFileEV2607Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2607Am.bma.lz");
const u8 gFileEV2609A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2609A.bpl");
const u8 gFileEV2609A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2609A1.bpa.tpk");
const u8 gFileEV2609Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2609Ac.bpc.tlz");
const u8 gFileEV2609Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2609Am.bma.lz");
const u8 gFileEV2611A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2611A.bpl");
const u8 gFileEV2611Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2611Ac.bpc.tlz");
const u8 gFileEV2611Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2611Am.bma.lz");
const u8 gFileEV2610A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV2610A.bpl");
const u8 gFileEV2610Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2610Ac.bpc.tpk");
const u8 gFileEV2610Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV2610Am.bma.lz");
const u8 gFileED3111A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3111A.bpl");
const u8 gFileED3111Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3111Ac.bpc.tpk");
const u8 gFileED3111Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3111Am.bma.lz");
const u8 gFileED3131A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3131A.bpl");
const u8 gFileED3131Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3131Ac.bpc.tpk");
const u8 gFileED3131Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3131Am.bma.lz");
const u8 gFileED3141A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3141A.bpl");
const u8 gFileED3141Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3141Ac.bpc.tlz");
const u8 gFileED3141Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3141Am.bma.lz");
const u8 gFileEP1401A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EP1401A.bpl");
const u8 gFileEP1401A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1401A1.bpa.tpk");
const u8 gFileEP1401Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1401Ac.bpc.tpk");
const u8 gFileEP1401Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1401Am.bma.lz");
const u8 gFileEP1402Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EP1402Am.bma.lz");
const u8 gFileEV3701A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV3701A.bpl");
const u8 gFileEV3701Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV3701Ac.bpc.tpk");
const u8 gFileEV3701Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV3701Am.bma.lz");
const u8 gFileEV3702A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV3702A.bpl");
const u8 gFileEV3702Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV3702Ac.bpc.tpk");
const u8 gFileEV3702Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV3702Am.bma.lz");
const u8 gFileEV3703A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EV3703A.bpl");
const u8 gFileEV3703Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV3703Ac.bpc.tpk");
const u8 gFileEV3703Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV3703Am.bma.lz");
const u8 gFileED7311A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7311A.bpl");
const u8 gFileED7311A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7311A1.bpa.tpk");
const u8 gFileED7311Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7311Ac.bpc.tpk");
const u8 gFileED7311Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7311Am.bma.lz");
const u8 gFileED7321A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7321A.bpl");
const u8 gFileED7321Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7321Ac.bpc.tlz");
const u8 gFileED7321Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7321Am.bma.lz");
const u8 gFileED7322A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7322A.bpl");
const u8 gFileED7322Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7322Ac.bpc.tlz");
const u8 gFileED7322Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7322Am.bma.lz");
const u8 gFileED7323A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7323A.bpl");
const u8 gFileED7323Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7323Ac.bpc.tlz");
const u8 gFileED7323Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7323Am.bma.lz");
const u8 gFileED7324Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7324Am.bma.lz");
const u8 gFileED7325Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7325Am.bma.lz");
const u8 gFileED7326A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7326A.bpl");
const u8 gFileED7326Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7326Ac.bpc.tlz");
const u8 gFileED7326Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7326Am.bma.lz");
const u8 gFileED7327A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7327A.bpl");
const u8 gFileED7327Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7327Ac.bpc.tlz");
const u8 gFileED7327Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7327Am.bma.lz");
const u8 gFileED7328A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7328A.bpl");
const u8 gFileED7328A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7328A1.bpa.tpk");
const u8 gFileED7328Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7328Ac.bpc.tpk");
const u8 gFileED7328Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7328Am.bma.lz");
const u8 gFileED7329A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7329A.bpl");
const u8 gFileED7329Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7329Ac.bpc.tlz");
const u8 gFileED7329Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7329Am.bma.lz");
const u8 gFileED7331A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7331A.bpl");
const u8 gFileED7331A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7331A1.bpa.tpk");
const u8 gFileED7331Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7331Ac.bpc.tpk");
const u8 gFileED7331Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7331Am.bma.lz");
const u8 gFileED7341A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7341A.bpl");
const u8 gFileED7341Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7341Ac.bpc.tpk");
const u8 gFileED7341Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7341Am.bma.lz");
const u8 gFileEHAZE1A[] ALIGNED(4) = INCBIN_U8("data/map_bg/EHAZE1A.bpl");
const u8 gFileEHAZE1Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EHAZE1Ac.bpc.tlz");
const u8 gFileEHAZE1Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EHAZE1Am.bma.lz");
const u8 gFileED7911A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7911A.bpl");
const u8 gFileED7911Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7911Ac.bpc.tpk");
const u8 gFileED7911Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7911Am.bma.lz");
const u8 gFileED7941A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7941A.bpl");
const u8 gFileED7941Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7941Ac.bpc.tlz");
const u8 gFileED7941Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7941Am.bma.lz");
const u8 gFileEW0006Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0006Ac.bpc.tpk");
const u8 gFileEW0006Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0006Am.bma.lz");
const u8 gFileEW0007Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0007Ac.bpc.tpk");
const u8 gFileEW0007Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0007Am.bma.lz");
const u8 gFileEW0008Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0008Ac.bpc.tlz");
const u8 gFileEW0008Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EW0008Am.bma.lz");
const u8 gFileED7921Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7921Am.bma.lz");
const u8 gFileED7951A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7951A.bpl");
const u8 gFileED7951Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7951Ac.bpc.tlz");
const u8 gFileED7951Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7951Am.bma.lz");
const u8 gFileED7961A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED7961A.bpl");
const u8 gFileED7961Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7961Ac.bpc.tlz");
const u8 gFileED7961Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7961Am.bma.lz");
const u8 gFileED7971Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED7971Am.bma.lz");
const u8 gFileEV0904A1[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/EV0904A1.bpa.tpk");
const u8 gFileED3211A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3211A.bpl");
const u8 gFileED3211Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3211Ac.bpc.tlz");
const u8 gFileED3211Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3211Am.bma.lz");
const u8 gFileED3212A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3212A.bpl");
const u8 gFileED3213A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3213A.bpl");
const u8 gFileED3213Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3213Ac.bpc.tlz");
const u8 gFileED3213Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3213Am.bma.lz");
const u8 gFileED3214A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3214A.bpl");
const u8 gFileED3214Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3214Ac.bpc.tpk");
const u8 gFileED3214Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3214Am.bma.lz");
const u8 gFileED3231Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3231Am.bma.lz");
const u8 gFileED3232Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3232Am.bma.lz");
const u8 gFileED3233Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3233Am.bma.lz");
const u8 gFileED3244A[] ALIGNED(4) = INCBIN_U8("data/map_bg/ED3244A.bpl");
const u8 gFileED3244Ac[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3244Ac.bpc.tlz");
const u8 gFileED3244Am[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/ED3244Am.bma.lz");
#endif /* SKY_STORY */
