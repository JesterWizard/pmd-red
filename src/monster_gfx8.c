#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_victreebel
#include "data/ax/victreebel.h"
#endif
#ifndef SKY_DROP_ax_tentacool
#include "data/ax/tentacool.h"
#endif
#ifndef SKY_DROP_ax_tentacruel
#include "data/ax/tentacruel.h"
#endif
#ifndef SKY_DROP_ax_geodude
#include "data/ax/geodude.h"
#endif
#ifndef SKY_DROP_ax_graveler
#include "data/ax/graveler.h"
#endif
#ifndef SKY_DROP_ax_golem
#include "data/ax/golem.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxPonytasky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_ponyta
#include "data/ax/ponyta.h"
#endif
#endif
#ifndef SKY_DROP_ax_rapidash
#include "data/ax/rapidash.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxSlowpokesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_slowpoke
#include "data/ax/slowpoke.h"
#endif
#endif
#ifndef SKY_DROP_ax_slowbro
#include "data/ax/slowbro.h"
#endif
