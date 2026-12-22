#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_breloom
#include "data/ax/breloom.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxSlakothsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_slakoth
#include "data/ax/slakoth.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxVigorothsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_vigoroth
#include "data/ax/vigoroth.h"
#endif
#endif
#ifndef SKY_DROP_ax_slaking
#include "data/ax/slaking.h"
#endif
#ifndef SKY_DROP_ax_nincada
#include "data/ax/nincada.h"
#endif
#ifndef SKY_DROP_ax_ninjask
#include "data/ax/ninjask.h"
#endif
#ifndef SKY_DROP_ax_shedinja
#include "data/ax/shedinja.h"
#endif
#ifndef SKY_DROP_ax_whismur
#include "data/ax/whismur.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxLoudredsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_loudred
#include "data/ax/loudred.h"
#endif
#endif
#ifndef SKY_DROP_ax_exploud
#include "data/ax/exploud.h"
#endif
