#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_nidoqueen
#include "data/ax/nidoqueen.h"
#endif
#ifndef SKY_DROP_ax_nidoranm
#include "data/ax/nidoranm.h"
#endif
#ifndef SKY_DROP_ax_nidorino
#include "data/ax/nidorino.h"
#endif
#ifndef SKY_DROP_ax_nidoking
#include "data/ax/nidoking.h"
#endif
#ifndef SKY_DROP_ax_clefairy
#include "data/ax/clefairy.h"
#endif
#ifndef SKY_DROP_ax_clefable
#include "data/ax/clefable.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxVulpixsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_vulpix
#include "data/ax/vulpix.h"
#endif
#endif
#ifndef SKY_DROP_ax_ninetales
#include "data/ax/ninetales.h"
#endif
#ifndef SKY_DROP_ax_jigglypuff
#include "data/ax/jigglypuff.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxWigglytuffsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_wigglytuff
#include "data/ax/wigglytuff.h"
#endif
#endif
