# Sky demake: Sky Peak

EoS's Sky Peak story, its S31 scripts (`EVENT_S31_01` ..): Spinda's Café hears
of the mountain, Mr. Mime's road, Shaymin Village, the station clearings with
Shaymin and the other teams, the fouled summit and its flower field.

A Continue after the graduation exam starts it (scenario (29, 5),
`src/ground_main.c`); the cleansing sets (29, 31), and Continue from there
goes to the 5th Station Clearing's free roam. Also
`make DEBUG_BOOT_EVENT=SKY_PEAK_START DEBUG_BOOT_SCENARIO=29,5`.

## Pieces

| Piece | Where |
|---|---|
| Scenes (51, station gs208, in play order) | `events/sky/scenes/sky_d13p02_scenes.scene` (`tools/event_editor/skypeak/station.py`) |
| Event flow | `src/data/ground/sky/sky_peak_events.h`: `SKY_PEAK_START` (the café to the village, then Continue by scenario), `SKY_PEAK_CLIMB` (a way on), `SKY_PEAK_RETURN` (a way back answered Yes), `SKY_PEAK_GONDOLA` (Drifblim's rides and the assembly post) |
| Free roams (gs208 groups 53-63) | the village, the eight station clearings, the summit way and the crossroads: walking, the `us31`/`enterNN` talks by scenario, the Kangaskhan Rock, the station props, the gondola, the village's signs (`skypeak/station.py`'s `add_roams`) |
| Prompt scenes stripped of their questions (65-75) | the GETOUT scripts in the roams ask (over black, as EoS); "No" stays in the roam, "Yes" plays the stripped scene |
| The world map (group 52) | s31a0104's mark moment as its own group on `MAP_SKY_WORLD_MAP_PEAK`: the marked map with the message over it (`SKY_WORLD_MARK`, mark 176 at (371, 163) from EoS's arm9 placements) |
| Maps (16) | `MAP_SKY_SHAYMIN_*`, `MAP_SKY_PEAK_STATION_1` .. `_8`, `MAP_SKY_PEAK_SUMMIT_*`, `MAP_SKY_WORLD_MAP_PEAK`; the station clearings are drawn from EoS's dungeon tilesets (`convert_eos_ground_map.py --dungeon`) |
| Actors | lives kinds 257 on (`include/sky_story.h`): Shaymin, Breloom, Machoke, Mawile, Ampharos, the Carnivine, Grimer and Muk |
| Effects | `src/sky_fog.c`: `SKY_STAR` (the restored sky's starburst) and `SKY_SLUDGE_SPARKLE` (the cleansing), drawn from code (`tools/make_sky_fog_fx.py`) |
| Summit haze | `SKY_FOG` puts EoS's cloud-bank weather layer (MAP_BG/w03a, `tools/make_sky_haze.py` → map files `EHAZE1A`) on the ground mode's weather BG (`SKY_WEATHER_HAZE`, `src/ground_weather.c`), blended over the map and the actors (`ground_sprite.c` puts them under it on the sludge map). The weather BG leaves the map's tile streamer alone (`ground_bg.c`, `IS_WEATHER_BG`) |
| Climbs | EoS 111..120: ten dungeons on Red's Unown Relic, the climb picked by a bit of `EVENT_T01P02` (`SKY_PEAK_CLIMB_FLAG`); floors `src/data/sky_peak_climb_N_floors.h` (3,3,3,3,4,4,4,4,5,5), tilesets `sky_peak_tsN_tileset.h`, names and table `src/sky_story.c` |
| Fights | the 5th Station Clearing (Carnivines) and the fouled summit (Muk, Grimers), with Mawile and Machoke or Breloom as guests: fixed floors `src/data/sky_peak_{station,summit}_floors.h`, tilesets `..._tileset.h` |
| Shaymin Sky Forme | sprite `src/data/ax/shayminsky.h` (`axw52`) and face `graphics/portraits/shaymin/Special2` |
| Music | the Sky Jukebox's songs (1012..1018, 1035) |
| Sound effects | eleven, in Red story ids 490..506 (`tools/eos_music/sky_red_se_map.py`; 506 the Sky Gift box opening, 0x2B0D) |
| Debug menu scenes | `tools/make_sky_debug_scenes.py`'s Sky Peak lists (chapters 19-21's lists and the rest of chapter 19's are there too) |

## Free roam and prompts

Each clearing's arrival scene ends in its free roam (group 53 the village,
54-61 the 1st-8th Station Clearings, 62 the summit way, 63 the crossroads).
The upper exit asks "Would you like to go on?" (EoS's enter01; the village's
north exit asks s31a0401's "Climb Sky Peak?"); "Yes" goes into the climb
(EoS's dungeon between the two clearings) and, won, plays the next
clearing's arrival scenes; lost, the team is back where it set out. "No"
stays. The lower exit asks the return scene's question; "Yes" plays it
(stripped) and s31a0501 at the village, "No" stays. The village's south exit
goes to the crossroads roam (north back to the village, south on to Treasure
Town's square). Drifblim's gondola (the village and the 2nd/4th/6th
clearings) rides to the village and the unlocked gondola clearings, playing
their arrival scenes; the village's assembly-post sign plays s31a4001.

## The epilogue (EoS's S32)

Once the summit is cleansed (29, 31), climbing plays no arrival scenes (they
set the story back) and no boss fights:

* reaching the 8th Station Clearing the first time plays the campfire with
  Ampharos (s32a0101, group 76), who hands over a Sky Gift;
* the climb to the summit shows the view at night (s32a0201, group 77), then
  the team is home in the village.

The groups are made by `tools/event_editor/skypeak/epilogue.py`. Left out:
s32a0401 (Heracross's gift exchange, as the other exchanges), s32a0301 (a
"Return to the village?" question; the team just returns), the campfire's two
silent adventurers, and its Sky Gift box animation. Not compared with the DS.

## Not ported

* The beaten-back-in-a-dungeon scenes at the clearings (a lost climb goes to
  the departure clearing's free roam).
* In the climbs the Foe-Hold Orb is the Petrify Orb (the lookalike items and
  the Sky Gift are on the floors: EosItems.md).
* The third member of Team Frontier in the fights: the party holds four.
* EoS's special poses of the new actors (animation 13 on): their sprites do
  not have them (selecting one reads past the table), so they stand idle.
* EoS's extra party members and two adventurers on the first station (no
  lines; the demake's team is two), and Chimecho's team assembly menu itself
  (the team stays the hero and partner; the sign plays s31a4001 with the
  menu stubbed).
* The station Pokémon's item exchanges (EoS's item tables): the talks play up
  to the exchange, then "This service is not in this demo." (chapter 3's
  swap-shop precedent). Nothing is given or taken. (Sky Gifts can be sent:
  [EosItems.md](EosItems.md).)
* The summit's cleansing objects (`GROUND/d73p41a1`-`6`, `v37p03a1`): they
  reset the game when selected on the GBA, so they are left out.
* A free roam on the fouled summit and the cleansed summit ground (scene
  maps only), and the crossroads' west and east exits.
* The top screen's white-outs in s31a3701 (as in every chapter).

## Tests

* `skypeak` plays from the debug boot (29, 5): the café (the world map group
  among them), up every clearing by walking to its upper exit and through its
  climb (all floors, the stairs moved beside the leader), the fouled
  summit twice (both fights, one of them lost first), the cleansing, to the
  5th Station Clearing at (29, 31); then up again for the epilogue
  (`peak_epilogue`).
* `peakroam` (boot (29, 11), the village roam): the climb question answered
  No (stays, (29, 11) kept) and Yes (on to the 1st Station), Happiny's talk,
  the rock's save.
* `peakgondola` (boot (29, 15), the 2nd Station Clearing): Drifblim's
  gondola to Shaymin Village.
* `skypeak_sprites_linked`, `peakroam_sprites_linked`,
  `peakgondola_sprites_linked` (no left-out sprite opened).

## Demake's own

* The summit star and cleansing sparkles, drawn from code (`src/sky_fog.c`);
  station cameras keep the team above the text box
  (`clear_of_text`).

## Compared with the DS

Each of EoS's 40 events (`EVENT_S31_01`-`40`) was captured on both
(`scripts/cloud/melonds/eos_skip.py --scenario 29 5 --event EVENT_S31_NN`, a
GBA ROM playing only that event's groups, `side_by_side.py --only`).

Fixed from it (`skypeak/station.py`, `eos_import.py`):

* First visits now take EoS's first-visit branch ("have we climbed past
  here?" is a real scenario test), with Shaymin's "You're all ready?".
* The hero and partner stand with Shaymin at the stations (the DS gets them
  from the free roam).
* "Return to ...?" and "Climb Sky Peak?" are asked over black.
* The stations' free-roam Pokémon, Kangaskhan Rock, stalls and the 8th
  station's campfire stand where EoS has them (`station_details`: `enter.sse`
  layers 0 and 10, and on arrival the `us31.sss` layers the script loads).
* The odd stations' stall keepers and the summit way's Delibird are in the
  free roams only, as on the DS (`ROAM_ONLY`); the 4th station's arrival
  after the 1701 scene brings Zigzagoon and Octillery.
* The café keeps its crowd up to the world map and brings it back after it
  (`split_worldmap` cuts each actor's script at the same moment as the
  station's). Without the actors' half the café scene hung.

Still different:

* The haze is a smaller tile of EoS's cloud layer (120x64, one palette), tinted
  in the palette.
