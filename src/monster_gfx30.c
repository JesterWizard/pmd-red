#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_silcoon
#include "data/ax/silcoon.h"
#endif
#ifndef SKY_DROP_ax_beautifly
#include "data/ax/beautifly.h"
#endif
#ifndef SKY_DROP_ax_cascoon
#include "data/ax/cascoon.h"
#endif
#ifndef SKY_DROP_ax_dustox
#include "data/ax/dustox.h"
#endif
#ifndef SKY_DROP_ax_lotad
#include "data/ax/lotad.h"
#endif
#ifndef SKY_DROP_ax_lombre
#include "data/ax/lombre.h"
#endif
#ifndef SKY_DROP_ax_ludicolo
#ifndef SKY_STORY /* the sky build uses gAxLudicolosky (monster_gfx_sky.c) */
#include "data/ax/ludicolo.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxSeedotsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_seedot
#include "data/ax/seedot.h"
#endif
#endif
#ifndef SKY_DROP_ax_nuzleaf
#include "data/ax/nuzleaf.h"
#endif
#ifndef SKY_DROP_ax_shiftry
#include "data/ax/shiftry.h"
#endif
