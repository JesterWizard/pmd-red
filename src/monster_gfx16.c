#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_mew
#include "data/ax/mew.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxChikoritasky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_chikorita
#include "data/ax/chikorita.h"
#endif
#endif
#ifndef SKY_DROP_ax_bayleef
#include "data/ax/bayleef.h"
#endif
#ifndef SKY_DROP_ax_meganium
#include "data/ax/meganium.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxCyndaquilsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_cyndaquil
#include "data/ax/cyndaquil.h"
#endif
#endif
#ifndef SKY_DROP_ax_quilava
#include "data/ax/quilava.h"
#endif
#ifndef SKY_DROP_ax_typhlosion
#include "data/ax/typhlosion.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxTotodilesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_totodile
#include "data/ax/totodile.h"
#endif
#endif
#ifndef SKY_DROP_ax_croconaw
#include "data/ax/croconaw.h"
#endif
#ifndef SKY_DROP_ax_feraligatr
#include "data/ax/feraligatr.h"
#endif
