#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_spearow
#include "data/ax/spearow.h"
#endif
#ifndef SKY_DROP_ax_fearow
#include "data/ax/fearow.h"
#endif
#ifndef SKY_DROP_ax_ekans
#include "data/ax/ekans.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxArboksky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_arbok
#include "data/ax/arbok.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxPikachusky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_pikachu
#include "data/ax/pikachu.h"
#endif
#endif
#ifndef SKY_DROP_ax_raichu
#include "data/ax/raichu.h"
#endif
#ifndef SKY_DROP_ax_sandshrew
#include "data/ax/sandshrew.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxSandslashsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_sandslash
#include "data/ax/sandslash.h"
#endif
#endif
#ifndef SKY_DROP_ax_nidoranf
#include "data/ax/nidoranf.h"
#endif
#ifndef SKY_DROP_ax_nidorina
#include "data/ax/nidorina.h"
#endif
