#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_metapod
#include "data/ax/metapod.h"
#endif
#ifndef SKY_DROP_ax_butterfree
#include "data/ax/butterfree.h"
#endif
#ifndef SKY_DROP_ax_weedle
#include "data/ax/weedle.h"
#endif
#ifndef SKY_DROP_ax_kakuna
#include "data/ax/kakuna.h"
#endif
#ifndef SKY_DROP_ax_beedrill
#include "data/ax/beedrill.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxPidgeysky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_pidgey
#include "data/ax/pidgey.h"
#endif
#endif
#ifndef SKY_DROP_ax_pidgeotto
#include "data/ax/pidgeotto.h"
#endif
#ifndef SKY_DROP_ax_pidgeot
#include "data/ax/pidgeot.h"
#endif
#ifndef SKY_DROP_ax_rattata
#include "data/ax/rattata.h"
#endif
#ifndef SKY_DROP_ax_raticate
#include "data/ax/raticate.h"
#endif
