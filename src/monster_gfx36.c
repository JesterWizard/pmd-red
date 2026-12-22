#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_grumpig
#include "data/ax/grumpig.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxSpindasky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_spinda
#include "data/ax/spinda.h"
#endif
#endif
#ifndef SKY_DROP_ax_trapinch
#include "data/ax/trapinch.h"
#endif
#ifndef SKY_DROP_ax_vibrava
#include "data/ax/vibrava.h"
#endif
#ifndef SKY_DROP_ax_flygon
#include "data/ax/flygon.h"
#endif
#ifndef SKY_DROP_ax_cacnea
#include "data/ax/cacnea.h"
#endif
#ifndef SKY_DROP_ax_cacturne
#include "data/ax/cacturne.h"
#endif
#ifndef SKY_DROP_ax_swablu
#include "data/ax/swablu.h"
#endif
#ifndef SKY_DROP_ax_altaria
#include "data/ax/altaria.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxZangoosesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_zangoose
#include "data/ax/zangoose.h"
#endif
#endif
