#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_cloyster
#include "data/ax/cloyster.h"
#endif
#ifndef SKY_DROP_ax_gastly
#include "data/ax/gastly.h"
#endif
#ifndef SKY_DROP_ax_haunter
#include "data/ax/haunter.h"
#endif
#ifndef SKY_DROP_ax_gengar
#include "data/ax/gengar.h"
#endif
#ifndef SKY_DROP_ax_onix
#include "data/ax/onix.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxDrowzeesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_drowzee
#include "data/ax/drowzee.h"
#endif
#endif
#ifndef SKY_DROP_ax_hypno
#include "data/ax/hypno.h"
#endif
#ifndef SKY_DROP_ax_krabby
#include "data/ax/krabby.h"
#endif
#ifndef SKY_DROP_ax_kingler
#include "data/ax/kingler.h"
#endif
#ifndef SKY_DROP_ax_voltorb
#include "data/ax/voltorb.h"
#endif
