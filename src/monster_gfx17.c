#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_sentret
#include "data/ax/sentret.h"
#endif
#ifndef SKY_DROP_ax_furret
#include "data/ax/furret.h"
#endif
#ifndef SKY_DROP_ax_hoothoot
#include "data/ax/hoothoot.h"
#endif
#ifndef SKY_DROP_ax_noctowl
#include "data/ax/noctowl.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxLedybasky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_ledyba
#include "data/ax/ledyba.h"
#endif
#endif
#ifndef SKY_DROP_ax_ledian
#include "data/ax/ledian.h"
#endif
#ifndef SKY_DROP_ax_spinarak
#include "data/ax/spinarak.h"
#endif
#ifndef SKY_DROP_ax_ariados
#include "data/ax/ariados.h"
#endif
#ifndef SKY_DROP_ax_crobat
#include "data/ax/crobat.h"
#endif
#ifndef SKY_DROP_ax_chinchou
#include "data/ax/chinchou.h"
#endif
