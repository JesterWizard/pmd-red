#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_unownu
#include "data/ax/unownu.h"
#endif
#ifndef SKY_DROP_ax_unownv
#include "data/ax/unownv.h"
#endif
#ifndef SKY_DROP_ax_unownw
#include "data/ax/unownw.h"
#endif
#ifndef SKY_DROP_ax_unownx
#include "data/ax/unownx.h"
#endif
#ifndef SKY_DROP_ax_unowny
#include "data/ax/unowny.h"
#endif
#ifndef SKY_DROP_ax_unownz
#include "data/ax/unownz.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxWobbuffetsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_wobbuffet
#include "data/ax/wobbuffet.h"
#endif
#endif
#ifndef SKY_DROP_ax_girafarig
#include "data/ax/girafarig.h"
#endif
#ifndef SKY_DROP_ax_pineco
#include "data/ax/pineco.h"
#endif
#ifndef SKY_DROP_ax_forretress
#include "data/ax/forretress.h"
#endif
