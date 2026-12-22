#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_STORY /* the sky build uses gAxDugtriosky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_dugtrio
#include "data/ax/dugtrio.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxMeowthsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_meowth
#include "data/ax/meowth.h"
#endif
#endif
#ifndef SKY_DROP_ax_persian
#include "data/ax/persian.h"
#endif
#ifndef SKY_DROP_ax_psyduck
#include "data/ax/psyduck.h"
#endif
#ifndef SKY_DROP_ax_golduck
#include "data/ax/golduck.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxMankeysky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_mankey
#include "data/ax/mankey.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxPrimeapesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_primeape
#include "data/ax/primeape.h"
#endif
#endif
#ifndef SKY_DROP_ax_growlithe
#include "data/ax/growlithe.h"
#endif
#ifndef SKY_DROP_ax_arcanine
#include "data/ax/arcanine.h"
#endif
#ifndef SKY_DROP_ax_poliwag
#include "data/ax/poliwag.h"
#endif
