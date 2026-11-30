#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_STORY /* the sky build uses gAxShuppetsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_shuppet
#include "data/ax/shuppet.h"
#endif
#endif
#ifndef SKY_DROP_ax_banette
#include "data/ax/banette.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxDuskullsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_duskull
#include "data/ax/duskull.h"
#endif
#endif
#ifndef SKY_DROP_ax_dusclops
#include "data/ax/dusclops.h"
#endif
#ifndef SKY_DROP_ax_tropius
#include "data/ax/tropius.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxChimechosky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_chimecho
#include "data/ax/chimecho.h"
#endif
#endif
#ifndef SKY_DROP_ax_absol
#include "data/ax/absol.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxWynautsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_wynaut
#include "data/ax/wynaut.h"
#endif
#endif
#ifndef SKY_DROP_ax_snorunt
#include "data/ax/snorunt.h"
#endif
#ifndef SKY_DROP_ax_glalie
#include "data/ax/glalie.h"
#endif
