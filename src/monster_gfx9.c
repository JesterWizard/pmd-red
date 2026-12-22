#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_STORY /* the sky build uses gAxMagnemitesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_magnemite
#include "data/ax/magnemite.h"
#endif
#endif
#ifndef SKY_DROP_ax_magneton
#include "data/ax/magneton.h"
#endif
#ifndef SKY_DROP_ax_farfetchd
#include "data/ax/farfetchd.h"
#endif
#ifndef SKY_DROP_ax_doduo
#include "data/ax/doduo.h"
#endif
#ifndef SKY_DROP_ax_dodrio
#include "data/ax/dodrio.h"
#endif
#ifndef SKY_DROP_ax_seel
#include "data/ax/seel.h"
#endif
#ifndef SKY_DROP_ax_dewgong
#include "data/ax/dewgong.h"
#endif
#ifndef SKY_DROP_ax_grimer
#include "data/ax/grimer.h"
#endif
#ifndef SKY_DROP_ax_muk
#include "data/ax/muk.h"
#endif
#ifndef SKY_DROP_ax_shellder
#include "data/ax/shellder.h"
#endif
