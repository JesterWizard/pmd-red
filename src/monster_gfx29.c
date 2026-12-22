#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_combusken
#include "data/ax/combusken.h"
#endif
#ifndef SKY_DROP_ax_blaziken
#include "data/ax/blaziken.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxMudkipsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_mudkip
#include "data/ax/mudkip.h"
#endif
#endif
#ifndef SKY_DROP_ax_marshtomp
#include "data/ax/marshtomp.h"
#endif
#ifndef SKY_DROP_ax_swampert
#include "data/ax/swampert.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxPoochyenasky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_poochyena
#include "data/ax/poochyena.h"
#endif
#endif
#ifndef SKY_DROP_ax_mightyena
#include "data/ax/mightyena.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxZigzagoonsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_zigzagoon
#include "data/ax/zigzagoon.h"
#endif
#endif
#ifndef SKY_DROP_ax_linoone
#include "data/ax/linoone.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxWurmplesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_wurmple
#include "data/ax/wurmple.h"
#endif
#endif
