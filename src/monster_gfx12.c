#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_rhyhorn
#include "data/ax/rhyhorn.h"
#endif
#ifndef SKY_DROP_ax_rhydon
#include "data/ax/rhydon.h"
#endif
#ifndef SKY_DROP_ax_chansey
#include "data/ax/chansey.h"
#endif
#ifndef SKY_DROP_ax_tangela
#include "data/ax/tangela.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxKangaskhansky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_kangaskhan
#include "data/ax/kangaskhan.h"
#endif
#endif
#ifndef SKY_DROP_ax_horsea
#include "data/ax/horsea.h"
#endif
#ifndef SKY_DROP_ax_seadra
#include "data/ax/seadra.h"
#endif
#ifndef SKY_DROP_ax_goldeen
#include "data/ax/goldeen.h"
#endif
#ifndef SKY_DROP_ax_seaking
#include "data/ax/seaking.h"
#endif
#ifndef SKY_DROP_ax_staryu
#include "data/ax/staryu.h"
#endif
