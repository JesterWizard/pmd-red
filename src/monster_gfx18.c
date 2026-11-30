#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_lanturn
#include "data/ax/lanturn.h"
#endif
#ifndef SKY_DROP_ax_pichu
#include "data/ax/pichu.h"
#endif
#ifndef SKY_DROP_ax_cleffa
#include "data/ax/cleffa.h"
#endif
#ifndef SKY_DROP_ax_igglybuff
#include "data/ax/igglybuff.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxTogepisky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_togepi
#include "data/ax/togepi.h"
#endif
#endif
#ifndef SKY_DROP_ax_togetic
#include "data/ax/togetic.h"
#endif
#ifndef SKY_DROP_ax_natu
#include "data/ax/natu.h"
#endif
#ifndef SKY_DROP_ax_xatu
#include "data/ax/xatu.h"
#endif
#ifndef SKY_DROP_ax_mareep
#include "data/ax/mareep.h"
#endif
#ifndef SKY_DROP_ax_flaaffy
#include "data/ax/flaaffy.h"
#endif
