#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_electrode
#include "data/ax/electrode.h"
#endif
#ifndef SKY_DROP_ax_exeggcute
#include "data/ax/exeggcute.h"
#endif
#ifndef SKY_DROP_ax_exeggutor
#include "data/ax/exeggutor.h"
#endif
#ifndef SKY_DROP_ax_cubone
#include "data/ax/cubone.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxMarowaksky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_marowak
#include "data/ax/marowak.h"
#endif
#endif
#ifndef SKY_DROP_ax_hitmonlee
#include "data/ax/hitmonlee.h"
#endif
#ifndef SKY_DROP_ax_hitmonchan
#include "data/ax/hitmonchan.h"
#endif
#ifndef SKY_DROP_ax_lickitung
#include "data/ax/lickitung.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxKoffingsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_koffing
#include "data/ax/koffing.h"
#endif
#endif
#ifndef SKY_DROP_ax_weezing
#include "data/ax/weezing.h"
#endif
