#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_dunsparce
#include "data/ax/dunsparce.h"
#endif
#ifndef SKY_DROP_ax_gligar
#include "data/ax/gligar.h"
#endif
#ifndef SKY_DROP_ax_steelix
#include "data/ax/steelix.h"
#endif
#ifndef SKY_DROP_ax_snubbull
#include "data/ax/snubbull.h"
#endif
#ifndef SKY_DROP_ax_granbull
#include "data/ax/granbull.h"
#endif
#ifndef SKY_DROP_ax_qwilfish
#include "data/ax/qwilfish.h"
#endif
#ifndef SKY_DROP_ax_scizor
#include "data/ax/scizor.h"
#endif
#ifndef SKY_DROP_ax_shuckle
#include "data/ax/shuckle.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxHeracrosssky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_heracross
#include "data/ax/heracross.h"
#endif
#endif
#ifndef SKY_DROP_ax_sneasel
#include "data/ax/sneasel.h"
#endif
