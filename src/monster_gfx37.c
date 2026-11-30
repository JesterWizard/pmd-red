#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_seviper
#include "data/ax/seviper.h"
#endif
#ifndef SKY_DROP_ax_lunatone
#include "data/ax/lunatone.h"
#endif
#ifndef SKY_DROP_ax_solrock
#include "data/ax/solrock.h"
#endif
#ifndef SKY_DROP_ax_barboach
#include "data/ax/barboach.h"
#endif
#ifndef SKY_DROP_ax_whiscash
#include "data/ax/whiscash.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxCorphishsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_corphish
#include "data/ax/corphish.h"
#endif
#endif
#ifndef SKY_DROP_ax_crawdaunt
#include "data/ax/crawdaunt.h"
#endif
#ifndef SKY_DROP_ax_baltoy
#include "data/ax/baltoy.h"
#endif
#ifndef SKY_DROP_ax_claydol
#include "data/ax/claydol.h"
#endif
#ifndef SKY_DROP_ax_lileep
#include "data/ax/lileep.h"
#endif
