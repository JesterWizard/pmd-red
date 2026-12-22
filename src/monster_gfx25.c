#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_STORY /* the sky build uses gAxTeddiursasky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_teddiursa
#include "data/ax/teddiursa.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxUrsaringsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_ursaring
#include "data/ax/ursaring.h"
#endif
#endif
#ifndef SKY_DROP_ax_slugma
#include "data/ax/slugma.h"
#endif
#ifndef SKY_DROP_ax_magcargo
#include "data/ax/magcargo.h"
#endif
#ifndef SKY_DROP_ax_swinub
#include "data/ax/swinub.h"
#endif
#ifndef SKY_DROP_ax_piloswine
#include "data/ax/piloswine.h"
#endif
#ifndef SKY_DROP_ax_corsola
#include "data/ax/corsola.h"
#endif
#ifndef SKY_DROP_ax_remoraid
#include "data/ax/remoraid.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxOctillerysky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_octillery
#include "data/ax/octillery.h"
#endif
#endif
#ifndef SKY_DROP_ax_delibird
#include "data/ax/delibird.h"
#endif
