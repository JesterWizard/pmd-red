#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_starmie
#include "data/ax/starmie.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxMrmimesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_mrmime
#include "data/ax/mrmime.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxScythersky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_scyther
#include "data/ax/scyther.h"
#endif
#endif
#ifndef SKY_DROP_ax_jynx
#include "data/ax/jynx.h"
#endif
#ifndef SKY_DROP_ax_electabuzz
#include "data/ax/electabuzz.h"
#endif
#ifndef SKY_DROP_ax_magmar
#include "data/ax/magmar.h"
#endif
#ifndef SKY_DROP_ax_pinsir
#include "data/ax/pinsir.h"
#endif
#ifndef SKY_DROP_ax_tauros
#include "data/ax/tauros.h"
#endif
#ifndef SKY_DROP_ax_magikarp
#include "data/ax/magikarp.h"
#endif
#ifndef SKY_DROP_ax_gyarados
#include "data/ax/gyarados.h"
#endif
