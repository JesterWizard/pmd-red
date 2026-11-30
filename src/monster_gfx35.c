#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_gulpin
#include "data/ax/gulpin.h"
#endif
#ifndef SKY_DROP_ax_swalot
#include "data/ax/swalot.h"
#endif
#ifndef SKY_DROP_ax_carvanha
#include "data/ax/carvanha.h"
#endif
#ifndef SKY_DROP_ax_sharpedo
#include "data/ax/sharpedo.h"
#endif
#ifndef SKY_DROP_ax_wailmer
#include "data/ax/wailmer.h"
#endif
#ifndef SKY_DROP_ax_wailord
#include "data/ax/wailord.h"
#endif
#ifndef SKY_DROP_ax_numel
#include "data/ax/numel.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxCameruptsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_camerupt
#include "data/ax/camerupt.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxTorkoalsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_torkoal
#include "data/ax/torkoal.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxSpoinksky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_spoink
#include "data/ax/spoink.h"
#endif
#endif
