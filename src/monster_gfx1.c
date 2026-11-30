#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_STORY /* the sky build uses gAxBulbasaursky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_bulbasaur
#include "data/ax/bulbasaur.h"
#endif
#endif
#ifndef SKY_DROP_ax_ivysaur
#include "data/ax/ivysaur.h"
#endif
#ifndef SKY_DROP_ax_venusaur
#include "data/ax/venusaur.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxCharmandersky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_charmander
#include "data/ax/charmander.h"
#endif
#endif
#ifndef SKY_DROP_ax_charmeleon
#include "data/ax/charmeleon.h"
#endif
#ifndef SKY_DROP_ax_charizard
#include "data/ax/charizard.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxSquirtlesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_squirtle
#include "data/ax/squirtle.h"
#endif
#endif
#ifndef SKY_DROP_ax_wartortle
#include "data/ax/wartortle.h"
#endif
#ifndef SKY_DROP_ax_blastoise
#include "data/ax/blastoise.h"
#endif
#ifndef SKY_DROP_ax_caterpie
#include "data/ax/caterpie.h"
#endif
