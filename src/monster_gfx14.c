#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_lapras
#include "data/ax/lapras.h"
#endif
#ifndef SKY_DROP_ax_ditto
#include "data/ax/ditto.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxEeveesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_eevee
#include "data/ax/eevee.h"
#endif
#endif
#ifndef SKY_DROP_ax_vaporeon
#include "data/ax/vaporeon.h"
#endif
#ifndef SKY_DROP_ax_jolteon
#include "data/ax/jolteon.h"
#endif
#ifndef SKY_DROP_ax_flareon
#include "data/ax/flareon.h"
#endif
#ifndef SKY_DROP_ax_porygon
#include "data/ax/porygon.h"
#endif
#ifndef SKY_DROP_ax_omanyte
#include "data/ax/omanyte.h"
#endif
#ifndef SKY_DROP_ax_omastar
#include "data/ax/omastar.h"
#endif
#ifndef SKY_DROP_ax_kabuto
#include "data/ax/kabuto.h"
#endif
