#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_taillow
#include "data/ax/taillow.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxSwellowsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_swellow
#include "data/ax/swellow.h"
#endif
#endif
#ifndef SKY_DROP_ax_wingull
#include "data/ax/wingull.h"
#endif
#ifndef SKY_DROP_ax_pelipper
#include "data/ax/pelipper.h"
#endif
#ifndef SKY_DROP_ax_ralts
#include "data/ax/ralts.h"
#endif
#ifndef SKY_DROP_ax_kirlia
#include "data/ax/kirlia.h"
#endif
#ifndef SKY_DROP_ax_gardevoir
#include "data/ax/gardevoir.h"
#endif
#ifndef SKY_DROP_ax_surskit
#include "data/ax/surskit.h"
#endif
#ifndef SKY_DROP_ax_masquerain
#include "data/ax/masquerain.h"
#endif
#ifndef SKY_DROP_ax_shroomish
#include "data/ax/shroomish.h"
#endif
