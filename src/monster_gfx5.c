#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_STORY /* the sky build uses gAxZubatsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_zubat
#include "data/ax/zubat.h"
#endif
#endif
#ifndef SKY_DROP_ax_golbat
#include "data/ax/golbat.h"
#endif
#ifndef SKY_DROP_ax_oddish
#include "data/ax/oddish.h"
#endif
#ifndef SKY_DROP_ax_gloom
#include "data/ax/gloom.h"
#endif
#ifndef SKY_DROP_ax_vileplume
#include "data/ax/vileplume.h"
#endif
#ifndef SKY_DROP_ax_paras
#include "data/ax/paras.h"
#endif
#ifndef SKY_DROP_ax_parasect
#include "data/ax/parasect.h"
#endif
#ifndef SKY_DROP_ax_venonat
#include "data/ax/venonat.h"
#endif
#ifndef SKY_DROP_ax_venomoth
#include "data/ax/venomoth.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxDiglettsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_diglett
#include "data/ax/diglett.h"
#endif
#endif
