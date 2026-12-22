#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_poliwhirl
#include "data/ax/poliwhirl.h"
#endif
#ifndef SKY_DROP_ax_poliwrath
#include "data/ax/poliwrath.h"
#endif
#ifndef SKY_DROP_ax_abra
#include "data/ax/abra.h"
#endif
#ifndef SKY_DROP_ax_kadabra
#include "data/ax/kadabra.h"
#endif
#ifndef SKY_DROP_ax_alakazam
#include "data/ax/alakazam.h"
#endif
#ifndef SKY_DROP_ax_machop
#include "data/ax/machop.h"
#endif
#ifndef SKY_DROP_ax_machoke
#include "data/ax/machoke.h"
#endif
#ifndef SKY_DROP_ax_machamp
#include "data/ax/machamp.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxBellsproutsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_bellsprout
#include "data/ax/bellsprout.h"
#endif
#endif
#ifndef SKY_DROP_ax_weepinbell
#include "data/ax/weepinbell.h"
#endif
