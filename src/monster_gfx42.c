#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_STORY /* the sky build uses gAxGroudonsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_groudon
#include "data/ax/groudon.h"
#endif
#endif
#ifndef SKY_DROP_ax_rayquaza
#include "data/ax/rayquaza.h"
#endif
#ifndef SKY_DROP_ax_jirachi
#include "data/ax/jirachi.h"
#endif
#ifndef SKY_DROP_ax_deoxysnormal
#include "data/ax/deoxysnormal.h"
#endif
#ifndef SKY_DROP_ax_unownemark
#include "data/ax/unownemark.h"
#endif
#ifndef SKY_DROP_ax_unownqmark
#include "data/ax/unownqmark.h"
#endif
#ifndef SKY_DROP_ax_deoxysattack
#include "data/ax/deoxysattack.h"
#endif
#ifndef SKY_DROP_ax_deoxysdefense
#include "data/ax/deoxysdefense.h"
#endif
#ifndef SKY_DROP_ax_deoxysspeed
#include "data/ax/deoxysspeed.h"
#endif
#ifndef SKY_DROP_ax_munchlax
#include "data/ax/munchlax.h"
#endif
