#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_mantine
#include "data/ax/mantine.h"
#endif
#ifndef SKY_DROP_ax_skarmory
#include "data/ax/skarmory.h"
#endif
#ifndef SKY_DROP_ax_houndour
#include "data/ax/houndour.h"
#endif
#ifndef SKY_DROP_ax_houndoom
#include "data/ax/houndoom.h"
#endif
#ifndef SKY_DROP_ax_kingdra
#include "data/ax/kingdra.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxPhanpysky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_phanpy
#include "data/ax/phanpy.h"
#endif
#endif
#ifndef SKY_DROP_ax_donphan
#include "data/ax/donphan.h"
#endif
#ifndef SKY_DROP_ax_porygon2
#include "data/ax/porygon2.h"
#endif
#ifndef SKY_DROP_ax_stantler
#include "data/ax/stantler.h"
#endif
#ifndef SKY_DROP_ax_smeargle
#include "data/ax/smeargle.h"
#endif
