#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

/* Explorers of Sky demake: Gen 4 monster sprites (tools/convert_eos_wan_to_ax.py). */
#ifdef SKY_STORY
#ifndef SKY_DROP_ax_munchlaxsky
#include "data/ax/munchlaxsky.h" /* EoS Munchlax (Red's ax420 is a placeholder) */
#endif
/* EoS Zubat / Koffing: Red's art plus EoS's ground-only nod and "beaten" poses as
 * groups 13 and 15 (convert ... --ground-groups 13,15 --max-tiles 0); script animations
 * 22 (0x100D, nod) and 24 (0x100F) show them, as in EoS. Red's own copies are left out of the sky build. */
#ifndef SKY_DROP_ax_zubatsky
#include "data/ax/zubatsky.h"
#endif
#ifndef SKY_DROP_ax_koffingsky
#include "data/ax/koffingsky.h"
#endif
/* Chapter 2's guild crew and townsfolk (Red species): EoS sprites with every EoS
 * ground-only group appended at its EoS index (convert ... --ground-groups all), so
 * EoS's SetAnimation ids pick the same poses. Red's own copies are left out of the
 * sky build. See documentation/Features/SkyChapter2.md. */
#ifndef SKY_DROP_ax_pidgeysky
#include "data/ax/pidgeysky.h"
#endif
#ifndef SKY_DROP_ax_wigglytuffsky
#include "data/ax/wigglytuffsky.h"
#endif
#ifndef SKY_DROP_ax_diglettsky
#include "data/ax/diglettsky.h"
#endif
#ifndef SKY_DROP_ax_dugtriosky
#include "data/ax/dugtriosky.h"
#endif
#ifndef SKY_DROP_ax_ledybasky
#include "data/ax/ledybasky.h"
#endif
#ifndef SKY_DROP_ax_sunflorasky
#include "data/ax/sunflorasky.h"
#endif
#ifndef SKY_DROP_ax_wurmplesky
#include "data/ax/wurmplesky.h"
#endif
#ifndef SKY_DROP_ax_seedotsky
#include "data/ax/seedotsky.h"
#endif
#ifndef SKY_DROP_ax_swellowsky
#include "data/ax/swellowsky.h"
#endif
#ifndef SKY_DROP_ax_loudredsky
#include "data/ax/loudredsky.h"
#endif
#ifndef SKY_DROP_ax_spoinksky
#include "data/ax/spoinksky.h"
#endif
#ifndef SKY_DROP_ax_corphishsky
#include "data/ax/corphishsky.h"
#endif
#ifndef SKY_DROP_ax_chimechosky
#include "data/ax/chimechosky.h"
#endif
/* The hero / partner choices (Red species): Red's own 13 groups (dungeon frames
 * unchanged) and then EoS's ground groups 13-34 (convert ... --colours-from <red>
 * --keep-red --ground-groups all), so EoS's SetAnimation ids pick EoS's cutscene poses.
 * Red's own copies are left out of the sky build. See documentation/Features/SkyChapter2.md. */
#ifndef SKY_DROP_ax_bulbasaursky
#include "data/ax/bulbasaursky.h"
#endif
#ifndef SKY_DROP_ax_charmandersky
#include "data/ax/charmandersky.h"
#endif
#ifndef SKY_DROP_ax_squirtlesky
#include "data/ax/squirtlesky.h"
#endif
#ifndef SKY_DROP_ax_pikachusky
#include "data/ax/pikachusky.h"
#endif
#ifndef SKY_DROP_ax_meowthsky
#include "data/ax/meowthsky.h"
#endif
#ifndef SKY_DROP_ax_eeveesky
#include "data/ax/eeveesky.h"
#endif
#ifndef SKY_DROP_ax_chikoritasky
#include "data/ax/chikoritasky.h"
#endif
#ifndef SKY_DROP_ax_cyndaquilsky
#include "data/ax/cyndaquilsky.h"
#endif
#ifndef SKY_DROP_ax_totodilesky
#include "data/ax/totodilesky.h"
#endif
#ifndef SKY_DROP_ax_treeckosky
#include "data/ax/treeckosky.h"
#endif
#ifndef SKY_DROP_ax_torchicsky
#include "data/ax/torchicsky.h"
#endif
#ifndef SKY_DROP_ax_mudkipsky
#include "data/ax/mudkipsky.h"
#endif
#ifndef SKY_DROP_ax_skittysky
#include "data/ax/skittysky.h"
#endif
#ifndef SKY_DROP_ax_vulpixsky
#include "data/ax/vulpixsky.h"
#endif
#ifndef SKY_DROP_ax_phanpysky
#include "data/ax/phanpysky.h"
#endif
/* Chapter 3's actors and the Treasure Town, guild and crossroads folk of its free
 * roam (Red species), the same way. Grovyle is on Red palette 8, not Red's 12 (see
 * documentation/Features/SkyChapter3.md). */
#ifndef SKY_DROP_ax_marillsky
#include "data/ax/marillsky.h"
#endif
#ifndef SKY_DROP_ax_azurillsky
#include "data/ax/azurillsky.h"
#endif
#ifndef SKY_DROP_ax_drowzeesky
#include "data/ax/drowzeesky.h"
#endif
#ifndef SKY_DROP_ax_kecleonsky
#include "data/ax/kecleonsky.h"
#endif
#ifndef SKY_DROP_ax_magnemitesky
#include "data/ax/magnemitesky.h"
#endif
#ifndef SKY_DROP_ax_grovylesky
#include "data/ax/grovylesky.h"
#endif
#ifndef SKY_DROP_ax_sableyesky
#include "data/ax/sableyesky.h"
#endif
#ifndef SKY_DROP_ax_celebisky
#include "data/ax/celebisky.h"
#endif
#ifndef SKY_DROP_ax_duskullsky
#include "data/ax/duskullsky.h"
#endif
#ifndef SKY_DROP_ax_kangaskhansky
#include "data/ax/kangaskhansky.h"
#endif
#ifndef SKY_DROP_ax_marowaksky
#include "data/ax/marowaksky.h"
#endif
#ifndef SKY_DROP_ax_ursaringsky
#include "data/ax/ursaringsky.h"
#endif
#ifndef SKY_DROP_ax_teddiursasky
#include "data/ax/teddiursasky.h"
#endif
#ifndef SKY_DROP_ax_vigorothsky
#include "data/ax/vigorothsky.h"
#endif
#ifndef SKY_DROP_ax_shuppetsky
#include "data/ax/shuppetsky.h"
#endif
#ifndef SKY_DROP_ax_murkrowsky
#include "data/ax/murkrowsky.h"
#endif
#ifndef SKY_DROP_ax_togepisky
#include "data/ax/togepisky.h"
#endif
#ifndef SKY_DROP_ax_politoedsky
#include "data/ax/politoedsky.h"
#endif
#ifndef SKY_DROP_ax_poochyenasky
#include "data/ax/poochyenasky.h"
#endif
#ifndef SKY_DROP_ax_bellossomsky
#include "data/ax/bellossomsky.h"
#endif
#ifndef SKY_DROP_ax_ludicolosky
#include "data/ax/ludicolosky.h"
#endif
#ifndef SKY_DROP_ax_spindasky
#include "data/ax/spindasky.h"
#endif
/* Chapter 4's free-roam folk (Red species), the same way: Arbok is converted
 * uncropped (--max-tiles 0) and drawn in a body-size-2 ground slot
 * (ground_sprite_monster.c); Wobbuffet is EoS's female (md 829), the one
 * the crossroads shows. Weavile and Drapion (Gen 4) are regenerated in place. */
#ifndef SKY_DROP_ax_arboksky
#include "data/ax/arboksky.h"
#endif
#ifndef SKY_DROP_ax_wynautsky
#include "data/ax/wynautsky.h"
#endif
#ifndef SKY_DROP_ax_wobbuffetsky
#include "data/ax/wobbuffetsky.h"
/* Chapter 5's actors (documentation/Features/SkyChapter5.md): Red species on EoS
 * sprites with every ground group; Camerupt and Ponyta are EoS's females (the
 * ones its scripts place); the angry Wigglytuff (EoS NPC_DARK_PUKURIN, md 555)
 * is its own file, axw40 (ground_sprite_monster.c). Electivire and Gallade
 * (Gen 4) are regenerated in place. */
#include "data/ax/bellsproutsky.h"
#include "data/ax/mankeysky.h"
#include "data/ax/primeapesky.h"
#include "data/ax/ponytasky.h"
#include "data/ax/sandslashsky.h"
/* Spinda's Café's patrons (documentation/Features/SkyChapter6b.md, "Free
 * roam"): Red species on EoS sprites with every ground group; Pachirisu
 * (Gen 4) is regenerated in place. */
#include "data/ax/mrmimesky.h"
#include "data/ax/heracrosssky.h"
#include "data/ax/octillerysky.h"
#include "data/ax/zigzagoonsky.h"
#include "data/ax/scythersky.h"
#include "data/ax/slowpokesky.h"
#include "data/ax/slakothsky.h"
#include "data/ax/torkoalsky.h"
#include "data/ax/zangoosesky.h"
#include "data/ax/cameruptsky.h"
#include "data/ax/wigglytuffangrysky.h"
#include "data/ax/shayminsky.h"
#endif
#ifndef SKY_DROP_ax_turtwig
#include "data/ax/turtwig.h"
#endif
#ifndef SKY_DROP_ax_grotle
#include "data/ax/grotle.h"
#endif
#ifndef SKY_DROP_ax_torterra
#include "data/ax/torterra.h"
#endif
#ifndef SKY_DROP_ax_chimchar
#include "data/ax/chimchar.h"
#endif
#ifndef SKY_DROP_ax_monferno
#include "data/ax/monferno.h"
#endif
#ifndef SKY_DROP_ax_infernape
#include "data/ax/infernape.h"
#endif
#ifndef SKY_DROP_ax_piplup
#include "data/ax/piplup.h"
#endif
#ifndef SKY_DROP_ax_prinplup
#include "data/ax/prinplup.h"
#endif
#ifndef SKY_DROP_ax_empoleon
#include "data/ax/empoleon.h"
#endif
#ifndef SKY_DROP_ax_starly
#include "data/ax/starly.h"
#endif
#ifndef SKY_DROP_ax_staravia
#include "data/ax/staravia.h"
#endif
#ifndef SKY_DROP_ax_staraptor
#include "data/ax/staraptor.h"
#endif
#ifndef SKY_DROP_ax_bidoof
#include "data/ax/bidoof.h"
#endif
#ifndef SKY_DROP_ax_bibarel
#include "data/ax/bibarel.h"
#endif
#ifndef SKY_DROP_ax_kricketot
#include "data/ax/kricketot.h"
#endif
#ifndef SKY_DROP_ax_kricketune
#include "data/ax/kricketune.h"
#endif
#ifndef SKY_DROP_ax_shinx
#include "data/ax/shinx.h"
#endif
#ifndef SKY_DROP_ax_luxio
#include "data/ax/luxio.h"
#endif
#ifndef SKY_DROP_ax_luxray
#include "data/ax/luxray.h"
#endif
#ifndef SKY_DROP_ax_budew
#include "data/ax/budew.h"
#endif
#ifndef SKY_DROP_ax_roserade
#include "data/ax/roserade.h"
#endif
#ifndef SKY_DROP_ax_cranidos
#include "data/ax/cranidos.h"
#endif
#ifndef SKY_DROP_ax_rampardos
#include "data/ax/rampardos.h"
#endif
#ifndef SKY_DROP_ax_shieldon
#include "data/ax/shieldon.h"
#endif
#ifndef SKY_DROP_ax_bastiodon
#include "data/ax/bastiodon.h"
#endif
#ifndef SKY_DROP_ax_burmy
#include "data/ax/burmy.h"
#endif
#ifndef SKY_DROP_ax_wormadam
#include "data/ax/wormadam.h"
#endif
#ifndef SKY_DROP_ax_mothim
#include "data/ax/mothim.h"
#endif
#ifndef SKY_DROP_ax_combee
#include "data/ax/combee.h"
#endif
#ifndef SKY_DROP_ax_vespiquen
#include "data/ax/vespiquen.h"
#endif
#ifndef SKY_DROP_ax_pachirisu
#include "data/ax/pachirisu.h"
#endif
#ifndef SKY_DROP_ax_buizel
#include "data/ax/buizel.h"
#endif
#ifndef SKY_DROP_ax_floatzel
#include "data/ax/floatzel.h"
#endif
#ifndef SKY_DROP_ax_cherubi
#include "data/ax/cherubi.h"
#endif
#ifndef SKY_DROP_ax_cherrim
#include "data/ax/cherrim.h"
#endif
#ifndef SKY_DROP_ax_shellos
#include "data/ax/shellos.h"
#endif
#ifndef SKY_DROP_ax_gastrodon
#include "data/ax/gastrodon.h"
#endif
#ifndef SKY_DROP_ax_ambipom
#include "data/ax/ambipom.h"
#endif
#ifndef SKY_DROP_ax_drifloon
#include "data/ax/drifloon.h"
#endif
#ifndef SKY_DROP_ax_drifblim
#include "data/ax/drifblim.h"
#endif
#ifndef SKY_DROP_ax_buneary
#include "data/ax/buneary.h"
#endif
#ifndef SKY_DROP_ax_lopunny
#include "data/ax/lopunny.h"
#endif
#ifndef SKY_DROP_ax_mismagius
#include "data/ax/mismagius.h"
#endif
#ifndef SKY_DROP_ax_honchkrow
#include "data/ax/honchkrow.h"
#endif
#ifndef SKY_DROP_ax_glameow
#include "data/ax/glameow.h"
#endif
#ifndef SKY_DROP_ax_purugly
#include "data/ax/purugly.h"
#endif
#ifndef SKY_DROP_ax_chingling
#include "data/ax/chingling.h"
#endif
#ifndef SKY_DROP_ax_stunky
#include "data/ax/stunky.h"
#endif
#ifndef SKY_DROP_ax_skuntank
#include "data/ax/skuntank.h"
#endif
#ifndef SKY_DROP_ax_bronzor
#include "data/ax/bronzor.h"
#endif
#ifndef SKY_DROP_ax_bronzong
#include "data/ax/bronzong.h"
#endif
#ifndef SKY_DROP_ax_bonsly
#include "data/ax/bonsly.h"
#endif
#ifndef SKY_DROP_ax_mime_jr
#include "data/ax/mime_jr.h"
#endif
#ifndef SKY_DROP_ax_happiny
#include "data/ax/happiny.h"
#endif
#ifndef SKY_DROP_ax_chatot
#include "data/ax/chatot.h"
#endif
#ifndef SKY_DROP_ax_spiritomb
#include "data/ax/spiritomb.h"
#endif
#ifndef SKY_DROP_ax_gible
#include "data/ax/gible.h"
#endif
#ifndef SKY_DROP_ax_gabite
#include "data/ax/gabite.h"
#endif
#ifndef SKY_DROP_ax_garchomp
#include "data/ax/garchomp.h"
#endif
#ifndef SKY_DROP_ax_riolu
#include "data/ax/riolu.h"
#endif
#ifndef SKY_DROP_ax_lucario
#include "data/ax/lucario.h"
#endif
#ifndef SKY_DROP_ax_hippopotas
#include "data/ax/hippopotas.h"
#endif
#ifndef SKY_DROP_ax_hippowdon
#include "data/ax/hippowdon.h"
#endif
#ifndef SKY_DROP_ax_skorupi
#include "data/ax/skorupi.h"
#endif
#ifndef SKY_DROP_ax_drapion
#include "data/ax/drapion.h"
#endif
#ifndef SKY_DROP_ax_croagunk
#include "data/ax/croagunk.h"
#endif
#ifndef SKY_DROP_ax_toxicroak
#include "data/ax/toxicroak.h"
#endif
#ifndef SKY_DROP_ax_carnivine
#include "data/ax/carnivine.h"
#endif
#ifndef SKY_DROP_ax_finneon
#include "data/ax/finneon.h"
#endif
#ifndef SKY_DROP_ax_lumineon
#include "data/ax/lumineon.h"
#endif
#ifndef SKY_DROP_ax_mantyke
#include "data/ax/mantyke.h"
#endif
#ifndef SKY_DROP_ax_snover
#include "data/ax/snover.h"
#endif
#ifndef SKY_DROP_ax_abomasnow
#include "data/ax/abomasnow.h"
#endif
#ifndef SKY_DROP_ax_weavile
#include "data/ax/weavile.h"
#endif
#ifndef SKY_DROP_ax_magnezone
#include "data/ax/magnezone.h"
#endif
#ifndef SKY_DROP_ax_lickilicky
#include "data/ax/lickilicky.h"
#endif
#ifndef SKY_DROP_ax_rhyperior
#include "data/ax/rhyperior.h"
#endif
#ifndef SKY_DROP_ax_tangrowth
#include "data/ax/tangrowth.h"
#endif
#ifndef SKY_DROP_ax_electivire
#include "data/ax/electivire.h"
#endif
#ifndef SKY_DROP_ax_magmortar
#include "data/ax/magmortar.h"
#endif
#ifndef SKY_DROP_ax_togekiss
#include "data/ax/togekiss.h"
#endif
#ifndef SKY_DROP_ax_yanmega
#include "data/ax/yanmega.h"
#endif
#ifndef SKY_DROP_ax_leafeon
#include "data/ax/leafeon.h"
#endif
#ifndef SKY_DROP_ax_glaceon
#include "data/ax/glaceon.h"
#endif
#ifndef SKY_DROP_ax_gliscor
#include "data/ax/gliscor.h"
#endif
#ifndef SKY_DROP_ax_mamoswine
#include "data/ax/mamoswine.h"
#endif
#ifndef SKY_DROP_ax_porygon_z
#include "data/ax/porygon_z.h"
#endif
#ifndef SKY_DROP_ax_gallade
#include "data/ax/gallade.h"
#endif
#ifndef SKY_DROP_ax_probopass
#include "data/ax/probopass.h"
#endif
#ifndef SKY_DROP_ax_dusknoir
#include "data/ax/dusknoir.h"
#endif
#ifndef SKY_DROP_ax_froslass
#include "data/ax/froslass.h"
#endif
#ifndef SKY_DROP_ax_rotom
#include "data/ax/rotom.h"
#endif
#ifndef SKY_DROP_ax_uxie
#include "data/ax/uxie.h"
#endif
#ifndef SKY_DROP_ax_mesprit
#include "data/ax/mesprit.h"
#endif
#ifndef SKY_DROP_ax_azelf
#include "data/ax/azelf.h"
#endif
#ifndef SKY_DROP_ax_dialga
#include "data/ax/dialga.h"
#endif
#ifndef SKY_DROP_ax_palkia
#include "data/ax/palkia.h"
#endif
#ifndef SKY_DROP_ax_heatran
#include "data/ax/heatran.h"
#endif
#ifndef SKY_DROP_ax_regigigas
#include "data/ax/regigigas.h"
#endif
#ifndef SKY_DROP_ax_giratina
#include "data/ax/giratina.h"
#endif
#ifndef SKY_DROP_ax_cresselia
#include "data/ax/cresselia.h"
#endif
#ifndef SKY_DROP_ax_phione
#include "data/ax/phione.h"
#endif
#ifndef SKY_DROP_ax_manaphy
#include "data/ax/manaphy.h"
#endif
#ifndef SKY_DROP_ax_darkrai
#include "data/ax/darkrai.h"
#endif
#ifndef SKY_DROP_ax_shaymin
#include "data/ax/shaymin.h"
#endif
#ifndef SKY_DROP_ax_groudonsky
#include "data/ax/groudonsky.h"
#endif
#endif
