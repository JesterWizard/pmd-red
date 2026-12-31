//#ifndef GUARD_DATA_SCRIPT_H
//#define GUARD_DATA_SCRIPT_H

#include "constants/bg_music.h"
#include "constants/cutscenes.h"
#include "constants/direction.h"
#include "constants/emotions.h"
#include "constants/event_flag.h"
#include "constants/ground_map.h"
#include "constants/item.h"
#include "constants/palette_util.h"
#include "constants/rescue_dungeon_id.h"
#include "constants/script_dungeon_id.h"
#include "constants/script_cmd.h"
#include "constants/script_id.h"
#include "constants/ground_script_params.h"
#include "structs/str_ground_script.h"
#include "ground_place.h"
#include "portrait_placement.h"

#define LPARRAY(x) (ARRAY_COUNT(x)), x

#define CPOS_HALFTILE 0x2
#define CPOS_CURRENT  0x4

// 01..07: complex map/dungeon selection/check commands

// TODO: CMD_BYTE_01

// Seems to be a general command for setting up which dungeon to enter next.
// u: Unknown.
// d: enum "ScriptDungeonId".
#define NEXT_DUNGEON(u, d)              { CMD_BYTE_02, 0, u, d, 0, NULL }

// TODO: CMD_BYTE_03

// TODO: CMD_BYTE_04

// TODO: CMD_BYTE_05

// TODO: CMD_BYTE_06

// TODO: CMD_BYTE_07
#ifdef SKY_STORY
// Enter the dungeon in DUNGEON_ENTER (Red's maze command with -1), after f frames.
// A COND_EQUAL(-1, label) after it catches a dungeon that cannot be entered.
#define DUNGEON_ENTER_VAR(f)            { CMD_BYTE_07, 0, f, -1, 0, NULL }
#endif

// m: enum "GroundMapID".
#define SELECT_MAP(m)                   { CMD_BYTE_08, 0, 0, m, 0, NULL }

#define SELECT_GROUND(m)                { CMD_BYTE_09, 0, 0, m, 0, NULL }

#define SELECT_DUNGEON(m, d, f, b)      { CMD_BYTE_0A, b, f, d, m, NULL }

#define SELECT_WEATHER(w)               { CMD_BYTE_0B, 0, 0, w, 0, NULL }

// Uses the map from SELECT_MAP.
// Does GroundLives_Select(), GroundObject_Select(), GroundEffect_Select(), and GroundEvent_Select().
// g: Group. -1 will use the ScriptInfo group.
// s: Sector. -1 will use the ScriptInfo sector.
#define SELECT_ENTITIES(g, s)           { CMD_BYTE_0C, s, g, 0, 0, NULL }

#define SELECT_LIVES(g,s)               { CMD_BYTE_0D, s, g, 0, 0, NULL }

#define SELECT_OBJECTS(g,s)             { CMD_BYTE_0E, s, g, 0, 0, NULL }

#define SELECT_EFFECTS(g,s)             { CMD_BYTE_0F, s, g, 0, 0, NULL }

#define SELECT_EVENTS(g,s)              { CMD_BYTE_10, s, g, 0, 0, NULL }

#define CANCEL_ENTITIES(g,s)            { CMD_BYTE_11, s, g, 0, 0, NULL }

#define CANCEL_LIVES(g,s)               { CMD_BYTE_12, s, g, 0, 0, NULL }

#define CANCEL_OBJECTS(g,s)             { CMD_BYTE_13, s, g, 0, 0, NULL }

#define CANCEL_EFFECTS(g,s)             { CMD_BYTE_14, s, g, 0, 0, NULL }

#define CANCEL_EVENTS(g,s)              { CMD_BYTE_15, s, g, 0, 0, NULL }

#define CANCEL_OFFSCREEN_LIVES          { CMD_BYTE_16, 0, 0, 0, 0, NULL }

#define CANCEL_OFFSCREEN_OBJECTS        { CMD_BYTE_17, 0, 0, 0, 0, NULL }

#define CANCEL_OFFSCREEN_EFFECTS        { CMD_BYTE_18, 0, 0, 0, 0, NULL }

#define SPAWN_OBJECT(k,d,g,s)           { CMD_BYTE_19, s, g, d, k, NULL }

#define SPAWN_EFFECT(k,d,g,s)           { CMD_BYTE_1A, s, g, d, k, NULL }

// f: enum "ScriptID".
#define EXECUTE_FUNCTION(f)             { CMD_BYTE_1B, 0, f, 0, 0, NULL }

// f: enum "ScriptID".
#define EXECUTE_SUBROUTINE(f)           { CMD_BYTE_1C, 0, f, 0, 0, NULL }

#define EXECUTE_STATION(m,g,s)          { CMD_BYTE_1D, s, g, m, 0, NULL }

#define EXECUTE_SUBSTATION(m,g,s)       { CMD_BYTE_1E, s, g, m, 0, NULL }

#define RESCUE_SELECT                   { CMD_BYTE_1F, 0, 0, 0, 0, NULL }

// TODO: CMD_BYTE_20: execute script as parented object, maybe? Unused in ROM

// TODO: CMD_BYTE_21: follow object/make object follow/get parented?

// Fade primary screen brightness in/out over f frames.
// wait: if nonzero, script waits until the fade finishes.
#define FADE_IN(wait, f)                { CMD_BYTE_22, wait, f, 0, 0, NULL }
#define FADE_OUT(wait, f)               { CMD_BYTE_23, wait, f, 0, 0, NULL }

// TODO: CMD_BYTE_24: fade between two brightness levels

// Same as FADE_IN/OUT for the secondary palette fade channel.
#define FADE2_IN(wait, f)               { CMD_BYTE_25, wait, f, 0, 0, NULL }
#define FADE2_OUT(wait, f)              { CMD_BYTE_26, wait, f, 0, 0, NULL }

// a0: Some bool — if nonzero, script waits for the flash to finish.
// kind: PaletteUtilUnk0Kind (PALUTIL_KIND_*)
// a2: Duration / related frames
// rgb: (R << 16) | (G << 8) | (B)  (use RGB_U32)
#define FLASH_FROM(a0, kind, a2, rgb)   { CMD_BYTE_27, a0, kind, a2, rgb, NULL }

// a0: Some bool — if nonzero, script waits for the flash to finish.
// kind: PaletteUtilUnk0Kind (PALUTIL_KIND_*)
// a2: Duration / related frames
// rgb: (R << 16) | (G << 8) | (B)  (use RGB_U32)
#define FLASH_TO(a0, kind, a2, rgb)     { CMD_BYTE_28, a0, kind, a2, rgb, NULL }

// TODO: CMD_BYTE_29

// TODO: CMD_BYTE_2A

// Auto-advances textboxes after the given frame counts (end / mid message).
// Pass -1 to disable.
#define TEXTBOX_AUTO_PRESS(endF, midF)  { CMD_BYTE_2B, 0, 0, endF, midF, NULL }

// TODO: CMD_BYTE_2C

// Bind dialogue substitution buffers gFormatBuffer_Names / gFormatBuffer_Monsters[slot].
// kind: UpdateNameKind (UPDATE_NAME_*).
// slot: format buffer index ({NAME_0} …).
// id: lives type id for UPDATE_NAME_*_TYPE kinds; unused (0) otherwise.
#define UPDATE_NAME(kind, slot, id)     { CMD_BYTE_2D, kind, slot, id, 0, NULL }

// Sets up portrait data for the specified speaker.
// place: PortraitPlacementID, or PLACEMENT_KEEP to keep the speaker's last placement/flip.
// id: speaker/lives script id
// emotion: EMOTION_* (first 4 bits are the face; a 0x40 flag sometimes appears but is unused)
#define PORTRAIT(place, id, emotion)    { CMD_BYTE_2E, place, id, emotion, 0, NULL }

// Deprecated alias: prefer PORTRAIT(PLACEMENT_KEEP, id, emotion).
#define PORTRAIT_REP(id, emotion)       PORTRAIT(PLACEMENT_KEEP, id, emotion)

// Sets portrait delta position, which modifies the portrait's position on the screen.
#define PORTRAIT_POS(id, x, y)          { CMD_BYTE_2F, 0, id, x, y, NULL }

#define TEXTBOX_CLEAR                   { CMD_BYTE_30, 0, 0, 0, 0, NULL }

// Used rarely. I don't think there's a functional difference from TEXTBOX_CLEAR.
#define TEXTBOX_CLEAR2                  { CMD_BYTE_31, 0, 0, 0, 0, NULL }

#define MSG_INSTANT(msg)                { CMD_BYTE_32, 0, -1, 0, 0, msg }

// Used for messages that don't make a sound while printing characters.
// The player hero, Munchlax munching, and the voice in Murky Cave use this.
// id: Speaker ID. -1 for no portrait.
#define MSG_QUIET(id, msg)              { CMD_BYTE_33, 0, id, 0, 0, msg }

// id: Speaker ID. -1 for no portrait.
#define MSG_NPC(id, msg)                { CMD_BYTE_34, 0, id, 0, 0, msg }

#define MSG_LETTER(msg)                 { CMD_BYTE_35, 0, -1, 0, 0, msg }

// Used for sounds or dialogue the player hears from the background such as flapping, boss cries, and NPCs conversing.
#define MSG_OVERHEARD(msg)              { CMD_BYTE_36, 0, -1, 0, 0, msg }

// Prints raw text on bg without any windows.
// Used for the intro portal messages.
// To advance the text, the player needs to press a button.
#define MSG_ON_BG(msg)                  { CMD_BYTE_37, 0, -1, 0, 0, msg }

// Identical to the above, used literally once for just a newline.
#define MSG_ON_BG2(msg)                 { CMD_BYTE_38, 0, -1, 0, 0, msg }

// Similar to the above, but the message appears and fades automatically, without any player's input.
// Used for narration text.
// The short argument isn't really used, but needs to be greater than 0.
#define MSG_ON_BG_AUTO(u, msg)          { CMD_BYTE_39, 0, u, 0, 0, msg }

// TODO: CMD_BYTE_3A: yes/no choice (only used for saving)

// Multi-purpose special process / conditional jump. kind selects the subroutine in
// sub_80A14E8(). Return value can jump to a label (ResolveJump). Some kinds only
// run side effects (return 0). Prefer the named macros below over raw forms.
#define SPECIAL_PROCESS_EX(kind, a, b)  { CMD_BYTE_3B, kind, a, b, 0, NULL }
#define SPECIAL_PROCESS(kind, a)        SPECIAL_PROCESS_EX(kind, a, 0)
// Explorers of Sky demake (SKY_STORY): full-screen cutaway, see sky_story.h.
#define SKY_CUTAWAY(id, frames)         SPECIAL_PROCESS_EX(0x60, id, frames)
#define SKY_BUBBLES(mode)               SPECIAL_PROCESS_EX(0x61, mode, 0)
#define SKY_SAVE_GAME                   SPECIAL_PROCESS(0x62, 0)
#define SKY_DEMO_TO_TITLE               SPECIAL_PROCESS(0x63, 0)
/* Hide (0) or show (1) the ground map and its sprites; text boxes stay. */
#define SKY_SHOW_MAP(on)                SPECIAL_PROCESS(0x64, on)
/* SKY_SHOW_MAP(SKY_MAP_ONLY_HIDDEN): hide the map but not the sprites */
#define SKY_MAP_ONLY_HIDDEN             2
/* Move the fixed camera dy pixels at spd/256 pixels a frame (no wait). */
#define SKY_CAMERA_MOVE(dy, spd)        SPECIAL_PROCESS_EX(0x65, dy, spd)
/* Put the fixed camera's view (top-left) at map pixel (x, y) at once. */
#define SKY_CAMERA_SET(x, y)            SPECIAL_PROCESS_EX(0x66, x, y)
/* Pan the camera from where it is to view top-left (x, y), 2.5 pixels a frame
 * (no wait). */
#define SKY_CAMERA_PAN_TO(x, y)         SPECIAL_PROCESS_EX(0x88, x, y)
/* Move the fixed camera dx pixels at spd/256 pixels a frame (no wait). */
#define SKY_CAMERA_MOVE_X(dx, spd)      SPECIAL_PROCESS_EX(0x67, dx, spd)
/* EoS's second BGM player (bgm2_*): an ambience under the music. Start song
 * with a fade in of frames (0: at once; no-op if it is already playing). */
#define SKY_AMBIENCE(song, frames)      SPECIAL_PROCESS_EX(0x70, song, frames)
/* Fade the ambience out over frames (0: stop at once). */
#define SKY_AMBIENCE_FADEOUT(frames)    SPECIAL_PROCESS_EX(0x71, frames, 0)
/* The stormy sea: EoS's lit clouds and lightning bolt, once (no wait). */
#define SKY_STORM_BOLT                  SPECIAL_PROCESS(0x72, 0)
#define SKY_STORM_BOLT_CLOUDS           SPECIAL_PROCESS(0x72, 1) /* over MAP_SKY_STORM_CLOUDS */
/* Restart the map's palette animations from their first frame. */
#define SKY_MAP_PAL_RESTART             SPECIAL_PROCESS(0x73, 0)
/* Give an item (ITEM_*): into the bag, or the storage when the bag is full
 * (EoS item_Set + message_Menu(MENU_GIVE_ITEM): the Exploration Team kit). */
#define SKY_GIVE_ITEM(item)             SPECIAL_PROCESS(0x74, item)
/* EoS back_ChangeGround: show another map's picture under the actors and
 * objects on the map (SELECT_MAP deletes them); the camera stays. */
#define SKY_CHANGE_GROUND(map)          SPECIAL_PROCESS(0x75, map)
/* EoS worldmap_ChangeLevel(level): the clouds of the world map's level - 1
 * dissolve (40 frames); after SKY_CHANGE_GROUND to the level's panel the
 * changed edges form (40 frames). Keep the camera still. No wait. */
#define SKY_CLOUDS_PART(level)          SPECIAL_PROCESS(0x87, level)
/* EoS back_SetBanner2: queue chapter n's card (src/chapter_titles.c); the next
 * map load (SELECT_MAP) shows it, as EVENT_DIVIDE's (N, 0) -> (N, 1) does. */
#define SKY_CHAPTER_CARD(n)             SPECIAL_PROCESS(0x76, n)
/* EoS back_SetBackEffect (src/sky_back_effect.c): 3 the lightning in the crew
 * room at night (one run of EoS's g01p07c palette animation), 1 the plain
 * map again, 2 v03p09a's glow alone, its grey swirl (BG2) hidden (with back_SetEffect(5, 0)). */
#define SKY_BACK_EFFECT(n)              SPECIAL_PROCESS(0x77, n)
/* EoS back_SetBackScrollSpeed: scroll the map's background by (dx, dy)/256
 * pixels a frame until it is set to (0, 0) or the map changes. */
#define SKY_BACK_SCROLL(dx, dy)         SPECIAL_PROCESS_EX(0x78, dx, dy)
/* EoS bgm2_ChangeVolume: the ambience's volume (0-255) over frames. */
#define SKY_AMBIENCE_VOLUME(frames, volume) SPECIAL_PROCESS_EX(0x79, frames, volume)
/* EoS screen_FadeChange to a brightness under 256 on a map that is not dark itself:
 * the map and sprites darkened by level/16 (BLDY), the text layers not; with the rain */
#define SKY_DIM(level)                  SPECIAL_PROCESS_EX(0x7A, level, 0)
/* The dimensional scream (src/sky_scream.c, EoS effects 621 / 635): 1 the line,
 * the sparkle and the burst to white (60 frames), 2 from white back to black
 * (24 frames), 0 stop. No wait. */
#define SKY_SCREAM(mode)                SPECIAL_PROCESS(0x7B, mode)
/* The Time Gear taken (EoS SpecialActing(17) / (18), m14a0802 / m14a0803;
 * src/sky_scream.c): a lightning bolt sweeps across the screen, 1 leftwards,
 * 2 rightwards, and the picture turns to stone (grey) behind it; 0 stops it
 * and the grey (EoS SpecialActing(3)). No wait. */
#define SKY_TIME_STOP(dir)              SPECIAL_PROCESS(0x7B, (dir) ? 2 + (dir) : 0)
/* EoS screen_FlushOut / FlushIn in a scream's vision: the map and sprites
 * tinted (TRUE: violet, or one of the SKY_VISION_TINT_* below), or not
 * (FALSE); text windows untouched. */
#define SKY_VISION_TINT(on)             SPECIAL_PROCESS(0x7C, on)
#define SKY_VISION_TINT_VIOLET          1   /* chapters 3 and 5 (D03P41A) */
#define SKY_VISION_TINT_WARM            2   /* every screen_FlushOut(.., 8, 0, 0, 0): R, G x3/4, B x1/2 */
#define SKY_VISION_TINT_BLUE            3   /* m15b0904's vision: R x1/2, G x9/16, B */
/* Chapter 5's flood (src/sky_flood.c, EoS SpecialActing(7)): the band's crest
 * `top` px down the screen, rushing in from the right; 0 stops it. No wait. */
#define SKY_FLOOD(top)                  SPECIAL_PROCESS(0x7F, top)
#define SKY_PORTAL_GLOW(top)            SPECIAL_PROCESS(0x8A, top)
/* Sky Peak's summit haze (src/sky_fog.c, EoS back_SetWeather(11) and
 * supervision_SpecialActing(34) on the fouled summit): drifting fog banks
 * over the map; 2 is Foggy Forest's white mist; FALSE stops. No wait. */
#define SKY_FOG(on)                     SPECIAL_PROCESS(0x8B, on)
/* The starburst over the restored sky (src/sky_fog.c, EoS
 * supervision_SpecialActing(16, 20, 120)): shines for `frames` frames;
 * 0 stops it (EoS SpecialActing(3)). No wait. */
#define SKY_STAR(frames)                SPECIAL_PROCESS(0x8C, frames)
/* The sludge dissolving at the cleansing (src/sky_fog.c, EoS
 * back_SetEffect(17, 180)): twinkling sparkles for `frames` frames;
 * 0 stops. No wait. */
#define SKY_SLUDGE_SPARKLE(frames)       SPECIAL_PROCESS(0x8D, frames)
/* The geyser under the team (src/sky_geyser.c, EoS SpecialActing(8)): in the
 * hero's script, SKY_GEYSER_RIDE (the cap follows this actor), _LET_GO (the
 * cap sinks), _OFF. No wait. */
#define SKY_GEYSER(mode)                SPECIAL_PROCESS(0x89, mode)
/* The hero and the partner where the player left them: 1 keep their places
 * (free roam, before a scene / the end of a scene), 2 put them back (the
 * actors of this map), 3 put them back and centre the view on the hero
 * (EoS camera_SetMyPosition<PLAYER>). */
#define SKY_TEAM_POS(mode)              SPECIAL_PROCESS(0x81, mode)
/* Put the hero (who 0) or the partner (who 1) at tile (x, y) (halves allowed,
 * e.g. 28.5), facing dir (DIRECTION_*): EoS SetPositionMark<actor>. */
#define SKY_SET_LIVES_POS(who, x, y, dir) SPECIAL_PROCESS_EX(0x86, (who) | ((dir) << 8), \
    ((int)((x) * 2)) | (((int)((y) * 2)) << 16))
/* EoS's world map marks (src/sky_world_map.c): 1 the mark, 2 the arrow at map
 * pixel (x, y) of MAP_SKY_WORLD_MAP; 3 the arrow off; 0 all off. */
#define SKY_WORLD_MARK(what, x, y)      SPECIAL_PROCESS_EX(0x80, what, (x) | ((y) << 16))
// EoS EFFECT_CONFETTI: a burst of confetti at map pixel (x, y) (src/sky_confetti.c)
#define SKY_CONFETTI(x, y)              SPECIAL_PROCESS_EX(0x82, x, y)
/* The expedition is the hero and partner's: other members go home. */
#define SKY_SEND_EXTRA_HOME()           SPECIAL_PROCESS(0x8F, 0)
#define SKY_GAS(x, y)                   SPECIAL_PROCESS_EX(0x83, x, y)
#define SKY_GAS_MOVE(dx, dy)            SPECIAL_PROCESS_EX(0x84, dx, dy)
/* Test hook (SKY_JOB_REWARD_DEBUG_EVENT): two jobs done in Drenched Bluff,
 * an outlaw and a rescue (SkyJobs_DebugDone, src/code_80958E8.c). */
#define SKY_DEBUG_JOBS_DONE()           SPECIAL_PROCESS(0x85, 0)
/* Shaymin's Delivery Service (sky_delivery.h's ops): the result picks a COND */
#define SKY_GIFT(op)                    SPECIAL_PROCESS(0x8E, op)
/* In an actor's script: loop EoS's effect (SKY_EFFECT_*) over this actor, its
 * attach point dy pixels above the actor's centre; SKY_EFFECT_NONE stops it
 * (EoS SetEffect<actor>(EFFECT_..., 3)). No wait. */
#define SKY_ACTOR_EFFECT(effect, dy)    SPECIAL_PROCESS_EX(0x7D, effect, dy)
/* EoS QUIZ01 (src/sky_sentry_duty.c): the sentry-duty mini-game; sets
 * EVENT_LOCAL to the result (0 failed, 1 decent, 2 good, 3 perfect). mode 0:
 * chapter 4's first sentry duty, 1: a later one (Loudred's offer). */
#define SKY_SENTRY_DUTY(mode)           SPECIAL_PROCESS(0x7E, mode)
/* The Aegis Cave arc (documentation/Features/SkyAegisCave.md). The door's
 * stone marker (door 0..2): if the bag holds its Unown Stones they are taken,
 * the door stays open and EVENT_LOCAL is 1, else 0. */
#define SKY_AEGIS_SUBMIT(door)          SPECIAL_PROCESS(0x90, door)
/* Which of the arc's dungeons (SKY_AEGIS_*) the next run plays. */
#define SKY_AEGIS_SELECT(dungeon)       SPECIAL_PROCESS(0x91, dungeon)
/* EVENT_LOCAL: is Regice (0), Regirock (1), Registeel (2) or Regigigas (3)
 * already in the team's ranks? */
#define SKY_AEGIS_HAVE(who)             SPECIAL_PROCESS(0x92, who)
/* Recruit it (EoS MENU_ACCEPT_TEAM_MEMBER, after "Yes"). */
#define SKY_AEGIS_RECRUIT(who)          SPECIAL_PROCESS(0x93, who)
/* EVENT_LOCAL = 1 with EoS's even odds (random(100) < 50), else 0. */
#define SKY_AEGIS_COIN                  SPECIAL_PROCESS(0x94, 0)
/* Go to another ground map (CMD_BYTE_01, Red's "ground select": the walk off
 * a map's edge): the map's enter script then runs with GROUND_ENTER = map,
 * GROUND_GETOUT = the map left and GROUND_ENTER_LINK = link (the entry). */
#define SKY_GOTO_MAP(map, link)         { CMD_BYTE_01, link, -1, map, 0, NULL }

/* --- SPECIAL_PROCESS kinds (CMD_BYTE_3B) --- */

// Clear GROUND_LOCAL / EVENT_LOCAL / item script vars; rotate FLAG_KIND; tick EVENT_GONBE; refresh shops/jobs.
#define CLEAR_LOCAL_SCRIPT_STATE        SPECIAL_PROCESS(0x01, 0)
// Seed RNG if needed, init team from personality results, related setup (new-game path).
#define INIT_TEAM_FROM_PERSONALITY      SPECIAL_PROCESS(0x02, 0)
// Refresh Kecleon inventory, Pelipper jobs, related daily town services.
#define REFRESH_TOWN_SERVICES           SPECIAL_PROCESS(0x03, 0)
// Try to deliver a mailbox letter/job; returns 1 if something was delivered.
#define CHECK_MAILBOX_DELIVERY          SPECIAL_PROCESS(0x04, 0)
#define RESET_MAILBOX                   SPECIAL_PROCESS(0x05, 0)
// Clear non-news mailbox slots and force the tutorial Pidgey rescue mail.
#define SETUP_TUTORIAL_MAIL             SPECIAL_PROCESS(0x06, 0)
// Advance/cleanup remaining mailbox slots (post-tutorial).
#define ADVANCE_MAILBOX                 SPECIAL_PROCESS(0x07, 0)
// Returns whether a specific mailbox condition/check succeeds.
#define CHECK_MAILBOX_STATE             SPECIAL_PROCESS(0x08, 0)
// Can the player change leader? (returns bool; refreshes party UI stub).
#define CHECK_CAN_CHANGE_LEADER         SPECIAL_PROCESS(0x09, 0)
// Show friend-area dungeon dialogue for the interacting friend; returns 1/2 on success.
#define TRY_FRIEND_AREA_DIALOGUE        SPECIAL_PROCESS(0x0A, 0)
// True if the current dungeon enter index has jobs.
#define CHECK_DUNGEON_HAS_JOBS          SPECIAL_PROCESS(0x0B, 0)
// True if the current SOS/rescue mail still allows rescues.
#define CHECK_RESCUES_ALLOWED           SPECIAL_PROCESS(0x0C, 0)
// True if a waiting Wonder Mail / related check passes.
#define CHECK_WONDER_MAIL_PENDING       SPECIAL_PROCESS(0x0D, 0)
// Mark next unclaimed maze present and return its index offset (or 0).
#define CLAIM_NEXT_MAZE_PRESENT         SPECIAL_PROCESS(0x0E, 0)
// Related mailbox/news readiness check.
#define CHECK_MAILBOX_NEWS              SPECIAL_PROCESS(0x0F, 0)
// True if the acting object can interact with the current friend live.
#define CHECK_CAN_TALK_TO_FRIEND        SPECIAL_PROCESS(0x10, 0)
// True if a partner mon exists for scripts.
#define CHECK_HAS_PARTNER               SPECIAL_PROCESS(0x11, 0)
// True while L or R is held.
#define CHECK_LR_HELD                   SPECIAL_PROCESS(0x12, 0)
// True if ally `id` is currently on the team.
#define CHECK_ALLY_ON_TEAM(id)          SPECIAL_PROCESS(0x13, id)
// True if the acting live can move.
#define CHECK_ACTOR_CAN_MOVE            SPECIAL_PROCESS(0x14, 0)
// True if actor is within `dist` tiles of ally index `ally`.
#define CHECK_NEAR_ALLY(ally, dist)     SPECIAL_PROCESS_EX(0x15, ally, dist)
// Zero the hero's nickname (ally id 1) so RENAME_ALLY starts blank.
#define CLEAR_HERO_NAME                 SPECIAL_PROCESS(0x16, 0)
// Unlock Wild Plains + Mist-Rise Forest (early friend areas).
#define UNLOCK_STARTER_FRIEND_AREAS     SPECIAL_PROCESS(0x17, 0)
// Copy Magnemite display/story name into the poke-name buffer.
#define PREPARE_MAGNEMITE_NAME          SPECIAL_PROCESS(0x18, 0)
// Recruit story Magnemite; `nameBuf` is gFormatBuffer_Names index. Returns 1 on failure.
#define RECRUIT_MAGNEMITE(nameBuf)      SPECIAL_PROCESS(0x19, nameBuf)
#define PREPARE_ABSOL_NAME              SPECIAL_PROCESS(0x1A, 0)
#define RECRUIT_ABSOL                   SPECIAL_PROCESS(0x1B, 0)
#define PUT_ABSOL_ON_TEAM               SPECIAL_PROCESS(0x1C, 0)
// Returns 1 if Smeargle cannot join (friend area full / blocked).
#define CHECK_SMEARGLE_JOIN_BLOCKED     SPECIAL_PROCESS(0x1D, 0)
#define PREPARE_SMEARGLE_NAME           SPECIAL_PROCESS(0x1E, 0)
#define RECRUIT_SMEARGLE(nameBuf)       SPECIAL_PROCESS(0x1F, nameBuf)
// Unlock Legendary Island and add missing legendary birds if needed.
#define UNLOCK_LEGENDARY_BIRDS          SPECIAL_PROCESS(0x20, 0)
#define CHECK_HAS_LEGENDARY_BIRDS       SPECIAL_PROCESS(0x21, 0)
// Returns 1 if the leader is not one of the legendary birds.
#define CHECK_LEADER_NOT_LEGENDARY_BIRD SPECIAL_PROCESS(0x22, 0)
// 2 if leader is Ho-Oh, 1 if Ho-Oh has been seen, else 0.
#define CHECK_HO_OH_STATUS              SPECIAL_PROCESS(0x23, 0)
#define PREPARE_LATIOS_NAME             SPECIAL_PROCESS(0x24, 0)
#define RECRUIT_LATIOS                  SPECIAL_PROCESS(0x25, 0)
#define PREPARE_LATIAS_NAME             SPECIAL_PROCESS(0x26, 0)
#define RECRUIT_LATIAS                  SPECIAL_PROCESS(0x27, 0)
#define GIVE_WISH_STONE                 SPECIAL_PROCESS(0x28, 0)
// Pick a random recruitable species into NEW_FRIEND_KIND; returns area state.
#define PICK_RANDOM_NEW_FRIEND          SPECIAL_PROCESS(0x29, 0)
// Inspect NEW_FRIEND_KIND friend-area state (0/1/2).
#define CHECK_NEW_FRIEND_AREA           SPECIAL_PROCESS(0x2A, 0)
#define PREPARE_NEW_FRIEND_NAME         SPECIAL_PROCESS(0x2B, 0)
// doRecruit!=0 recruits NEW_FRIEND_KIND; 0 clears NEW_FRIEND_KIND.
#define RECRUIT_OR_CLEAR_NEW_FRIEND(doRecruit) SPECIAL_PROCESS(0x2C, doRecruit)
#define CHECK_RANK_CAN_INCREASE         SPECIAL_PROCESS(0x2D, 0)
// Spend points to raise rescue rank and show the rank-up message.
#define PERFORM_RANK_UP                 SPECIAL_PROCESS(0x2E, 0)
#define GIVE_TEAM_MONEY_10000           SPECIAL_PROCESS(0x2F, 0)
// Returns 1 if Gardevoir cannot join (no friend-area space).
#define CHECK_GARDEVOIR_JOIN_BLOCKED    SPECIAL_PROCESS(0x30, 0)
#define PREPARE_GARDEVOIR_NAME          SPECIAL_PROCESS(0x31, 0)
#define RECRUIT_GARDEVOIR               SPECIAL_PROCESS(0x32, 0)
// Maybe start the Spinda “Gonbe” side event; returns 1 if it triggered.
#define TRY_TRIGGER_GONBE_EVENT         SPECIAL_PROCESS(0x33, 0)
#define GIVE_THREE_APPLES               SPECIAL_PROCESS(0x34, 0)
// 2 if leader is Chansey, 1 if Chansey seen, else 0.
#define CHECK_CHANSEY_STATUS            SPECIAL_PROCESS(0x35, 0)
// Set map camera offset (pixel units stored as raw script ints).
#define SET_CAMERA_OFFSET(x, y)         SPECIAL_PROCESS_EX(0x36, x, y)
#define SET_CAMERA_TARGET_OFFSET(x, y)  SPECIAL_PROCESS_EX(0x37, x, y)
// Nudge/refresh ground map camera layer params.
#define REFRESH_MAP_CAMERA              SPECIAL_PROCESS(0x38, 0)
// Dual-screen place-name display mode (stubbed / no visible effect on GBA).
// Common values: 1 = suppress for cutscenes, 4 = normal/enabled.
#define SET_PLACE_MODE(mode)            SPECIAL_PROCESS(0x39, mode)
// Apply default place-mode from game options / dungeon context.
#define APPLY_DEFAULT_PLACE_MODE        SPECIAL_PROCESS(0x3A, 0)
#define CLEAR_PLACE_MODE                SPECIAL_PROCESS(0x3B, 0)
// Cancel movement on all lives/objects/effects (freeze scene actors).
#define FREEZE_ALL_ACTORS               SPECIAL_PROCESS(0x3C, 0)
#define SET_DEBUG_CAMERA_POS(x, y)      SPECIAL_PROCESS_EX(0x3D, x, y)
// Spawn the debug camera effect attached to the current actor.
#define SPAWN_DEBUG_CAMERA              SPECIAL_PROCESS(0x3E, 0)
// Debug free-cam control loop; returns -1 while active.
#define RUN_DEBUG_CAMERA_CONTROL        SPECIAL_PROCESS(0x3F, 0)
// Enable/disable a ground-main debug/presentation flag.
#define SET_GROUND_DEBUG_FLAG(on)       SPECIAL_PROCESS(0x40, on)
// Request returning to the title/menu with a music fade of `frames`.
#define REQUEST_GAME_END(frames)        SPECIAL_PROCESS(0x41, frames)
// Same as REQUEST_GAME_END but also forces script-var init via sub_8011C28.
#define REQUEST_GAME_END_RESET(frames)  SPECIAL_PROCESS(0x42, frames)
// Remember current BGM so it can be restored; returns 1 if song was playing.
#define SAVE_CURRENT_BGM                SPECIAL_PROCESS(0x43, 0)
#define RESTORE_SAVED_BGM               SPECIAL_PROCESS(0x44, 0)
#define FADE_IN_SAVED_BGM(frames)       SPECIAL_PROCESS(0x45, frames)
#define QUEUE_SAVED_BGM                 SPECIAL_PROCESS(0x46, 0)
#define PLAY_CUTSCENE_EFFECT(a, b)      SPECIAL_PROCESS_EX(0x47, a, b)
// Play cutscene effect variant with fixed first arg 30.
#define PLAY_CUTSCENE_EFFECT_30(a)      SPECIAL_PROCESS(0x48, a)
#define EXTEND_SPRITE_PALETTE(id)       SPECIAL_PROCESS(0x49, id)
#define CLEAR_EXTENDED_SPRITE_PALETTE   SPECIAL_PROCESS(0x4A, 0)
// Prefill ally #1 (hero) nickname with "Trielo" for the rename prompt.
#define PRESET_HERO_NAME_TRIELO         SPECIAL_PROCESS(0x4B, 0)

// k: See enum "SpecialTextKind"
// i: ???
// t: ???
#define SPECIAL_TEXT(k, i, t)           { CMD_BYTE_3C, k, 0, i, t, NULL }

#define RENAME_ALLY(id)                 { CMD_BYTE_3D, 0, 0, id, 0, NULL }

#define RENAME_TEAM                     { CMD_BYTE_3E, 0, 0, 0, 0, NULL }

// TODO: CMD_BYTE_3F: input box?

// TODO: CMD_BYTE_40: unused?

#define REMOVE_ITEMSTACK(i)             { CMD_BYTE_41, 0, i, 0, 0, NULL }

#define MUSIC_STOP_ALL                  { CMD_BYTE_42, 0, 0, 0, 0, NULL }

#define MUSIC_FADEOUT_ALL(f)            { CMD_BYTE_43, 0, f, 0, 0, NULL }

#define BGM_SWITCH(i)                   { CMD_BYTE_44, 0, 0, i, 0, NULL }

#define BGM_FADEIN(f,i)                 { CMD_BYTE_45, 0, f, i, 0, NULL }

#define BGM_QUEUE(i)                    { CMD_BYTE_46, 0, 0, i, 0, NULL }

#define BGM_STOP                        { CMD_BYTE_47, 0, 0, 0, 0, NULL }

#define BGM_FADEOUT(f)                  { CMD_BYTE_48, 0, f, 0, 0, NULL }

#define FANFARE_PLAY(i)                 { CMD_BYTE_49, 0, 0, i, 0, NULL }

#define FANFARE_STOP(i)                 { CMD_BYTE_4A, 0, 0, i, 0, NULL }

#define FANFARE_FADEOUT(f,i)            { CMD_BYTE_4B, 0, f, i, 0, NULL }

#define FANFARE_PLAY2(i)                { CMD_BYTE_4C, 0, 0, i, 0, NULL }

#define FANFARE_STOP2(i)                { CMD_BYTE_4D, 0, 0, i, 0, NULL }

#define FANFARE_FADEOUT2(f,i)           { CMD_BYTE_4E, 0, f, i, 0, NULL }

// Clears the running object's hitbox (setHitboxPos null) and cancels a nested scriptData2.
#define CLEAR_HITBOX                    { CMD_BYTE_4F, 0, 0, 0, 0, NULL }

// TODO: CMD_BYTE_50: snap position/direction to partner object

// Restrict movement to GroundLink area id (see GroundLink_GetArea).
// link: area / link index.
#define SET_POSITION_BOUNDS(link)       { CMD_BYTE_51, 0, link, 0, 0, NULL }

// Set bits on the parent object/lives flags (callbacks->setFlags).
// f: OBJ_FLAG_* bitmask (see constants/ground_script_params.h).
#define SET_OBJ_FLAGS(f)                { CMD_BYTE_52, 0, 0, f, 0, NULL }

// Clear bits on the parent object/lives flags (callbacks->clearFlags).
// Also cancels nested scriptData2 when f includes OBJ_FLAG_CANCEL_SCRIPT2.
#define CLEAR_OBJ_FLAGS(f)              { CMD_BYTE_53, 0, 0, f, 0, NULL }

#define SELECT_ANIMATION(id)            { CMD_BYTE_54, 0, id, 0, 0, NULL } // id: GROUND_ANIM_*

// TODO: CMD_BYTE_55

// Attach (or clear with EMOTION_EFFECT_NONE) an over-head emotion effect on the running lives.
// id: EMOTION_EFFECT_* (NOTICE / QUESTION / SHOCK / SWEAT / SMILE / ANGRY).
// Pair with WAIT_EFFECT to block until the effect finishes.
// unk: secondary arg passed to lives callback (usually 0; rarely 3).
#define EMOTION_EFFECT(id)              { CMD_BYTE_56, 0, 0, id, 0, NULL }
#define EMOTION_EFFECT_EX(unk, id)      { CMD_BYTE_56, 0, unk, id, 0, NULL }

// TODO: CMD_BYTE_57

// TODO: CMD_BYTE_58

// Instantly offset position by (h, v) pixels (stored << 8). wait: pause frames after.
#define MOVE_RELATIVE_POS(wait, h, v)   { CMD_BYTE_59, wait, h, v, 0, NULL }

// TODO: CMD_BYTE_5A

// For WARP/WALK, every map has a list of predefined locations.
#define WARP_WAYPOINT(u,w)              { CMD_BYTE_5B, u, 0, w, 0, NULL }

// TODO: CMD_BYTE_5C

// TODO: CMD_BYTE_5D

// TODO: CMD_BYTE_5E

// TODO: CMD_BYTE_5F

// Instantly set sprite height above ground (pixels; engine stores h<<8).
// wait: frames to pause after (usually 0).
#define SET_HEIGHT(h)                   { CMD_BYTE_60, 0, 0, h, 0, NULL }
#define SET_HEIGHT_WAIT(wait, h)        { CMD_BYTE_60, wait, 0, h, 0, NULL }

// TODO: CMD_BYTE_61

// Walk toward a relative (h, v) pixel offset at speed spd without updating facing.
// (Pair of WALK_RELATIVE / CMD_BYTE_6A, which does update facing.)
#define MOVE_RELATIVE(spd, h, v)        { CMD_BYTE_62, 0, spd, h, v, NULL }

// TODO: CMD_BYTE_63

// TODO: CMD_BYTE_64

// TODO: CMD_BYTE_65

// TODO: CMD_BYTE_66

// TODO: CMD_BYTE_67

// Animate sprite height to h (pixels) at up to spd units/frame. Same behavior as HEIGHT_TO.
#define HEIGHT_TO_2(spd, h)             { CMD_BYTE_68, 0, spd, h, 0, NULL }

// TODO: CMD_BYTE_69

#define WALK_RELATIVE(spd,h,v)          { CMD_BYTE_6A, 0, spd, h, v, NULL }

#define WALK_GRID(spd,w)                { CMD_BYTE_6B, 0, spd, w, 0, NULL }

// TODO: CMD_BYTE_6C

// TODO: CMD_BYTE_6D

// TODO: CMD_BYTE_6E

// TODO: CMD_BYTE_6F

// Animate sprite height to h (pixels) at up to spd units/frame (Data Crystal: Change Sprite Z Position).
#define HEIGHT_TO(spd, h)               { CMD_BYTE_70, 0, spd, h, 0, NULL }

// TODO: CMD_BYTE_71

// TODO: CMD_BYTE_72

// TODO: CMD_BYTE_73

// TODO: CMD_BYTE_74

// TODO: CMD_BYTE_75

// TODO: CMD_BYTE_76

// TODO: CMD_BYTE_77

// TODO: CMD_BYTE_78

// TODO: CMD_BYTE_79

#define WALK_DIRECT(spd,w)              { CMD_BYTE_7A, 0, spd, w, 0, NULL }

// TODO: CMD_BYTE_7B

// TODO: CMD_BYTE_7C

// TODO: CMD_BYTE_7D

// TODO: CMD_BYTE_7E

// TODO: CMD_BYTE_7F

// TODO: CMD_BYTE_80

// TODO: CMD_BYTE_81

// TODO: CMD_BYTE_82

// TODO: CMD_BYTE_83

// Interpolate to relative (h, v) pixel offset; duration = hypot(delta)/spd (min 1). Updates facing.
#define WALK_RELATIVE_DIST(spd, h, v)   { CMD_BYTE_84, 0, spd, h, v, NULL }

// TODO: CMD_BYTE_85

#define CAMERA_PAN(u1,u2)               { CMD_BYTE_86, 0, u1, u2, 0, NULL }

// TODO: CMD_BYTE_87

// TODO: CMD_BYTE_88

// Face dir, then walk forward at spd for f frames (updates walk anim).
#define WALK_DIRECTION(f, spd, dir)     { CMD_BYTE_89, f, spd, dir, 0, NULL }

#define CMD_UNK_8A(a,b,t)               { CMD_BYTE_8A, a, b, t, 0, NULL }

// Sets the parent object's direction then waits the specified number of frames.
// d: Direction to set. Can be -1 also, which doesn't set the object's direction, but is still stored in the action script data.
// f: Amount of frames to wait afterwards.
#define SET_DIR_WAIT(d, f)              { CMD_BYTE_8B, f, d, 0, 0, NULL }

#define CMD_UNK_8C(a,t,c)               { CMD_BYTE_8C, a, t, c, 0, NULL }

#define CMD_UNK_8D(a,t)                 { CMD_BYTE_8D, a, t, 0, 0, NULL }

#define CMD_UNK_8E(a,t,c)               { CMD_BYTE_8E, a, t, c, 0, NULL }

#define CMD_UNK_8F(a,t,c)               { CMD_BYTE_8F, a, t, c, 0, NULL }

#define CMD_UNK_90(a,t,c)               { CMD_BYTE_90, a, t, c, 0, NULL }

// o: Final orientation
#define ROTATE_TO(spd,t,o)              { CMD_BYTE_91, spd, t, o, 0, NULL }

// Like ROTATE_TO, but target facing is relative to the current direction (TransformDirection1).
#define ROTATE_RELATIVE(spd, t, turn)   { CMD_BYTE_92, spd, t, turn, 0, NULL }
#define CMD_UNK_92(a,b,t)               ROTATE_RELATIVE(a, b, t)

// Rotate to face another lives actor (by lives id). spd/t as ROTATE_TO; id is lives type/index.
#define ROTATE_TO_LIVES(spd, t, id)     { CMD_BYTE_93, spd, t, id, 0, NULL }
#define CMD_UNK_93(a,t,c)               ROTATE_TO_LIVES(a, t, c)

// Rotate to face another lives actor (variant without size offset).
#define ROTATE_TO_LIVES2(spd, t, id)    { CMD_BYTE_94, spd, t, id, 0, NULL }
#define CMD_UNK_94(a,t,c)               ROTATE_TO_LIVES2(a, t, c)

// Rotate to face a GroundLink waypoint.
#define ROTATE_TO_WAYPOINT(spd, t, w)   { CMD_BYTE_95, spd, t, w, 0, NULL }
#define CMD_UNK_95(a,t,c)               ROTATE_TO_WAYPOINT(a, t, c)

// TODO: CMD_BYTE_96

// Camera shake overlay (code_809D148.c). mode: CAMERA_SHAKE_* .
// Soft (1): fixed period/amplitude. Custom (2): amp=intensity, period=frames between jitters.
// Off (0): stop. Common pattern: CAMERA_SHAKE(CAMERA_SHAKE_CUSTOM, 1, 3) … CAMERA_SHAKE(CAMERA_SHAKE_OFF, 0, 0).
#define CAMERA_SHAKE(mode, amp, period) { CMD_BYTE_97, 0, mode, amp, period, NULL }

#define CAMERA_INIT_PAN                 { CMD_BYTE_98, 0, 0, 0, 0, NULL }

#define CAMERA_END_PAN                  { CMD_BYTE_99, 0, 0, 0, 0, NULL }

// Focus camera on lives index 0 (player) without waiting.
#define CAMERA_FOCUS_PLAYER             { CMD_BYTE_9A, 0, 0, 0, 0, NULL }

// Start camera tracking the running object at speed spd; waits until settled.
#define CAMERA_FOLLOW(spd)              { CMD_BYTE_9B, 0, spd, 0, 0, NULL }

// TODO: CMD_BYTE_9C

// Glide the camera to lives index 0 (the player) at spd/256 pixels a frame and
// follow it; waits until it is there (EoS camera_MoveDefault). Sky build: the
// next SELECT_MAP of the map on screen then keeps it (EoS CORO_EVENT_END_MAPIN).
#define CAMERA_MOVE_TO_PLAYER(spd)      { CMD_BYTE_9D, 0, spd, 0, 0, NULL }

// TODO: CMD_BYTE_9E

// TODO: CMD_BYTE_9F

// TODO: CMD_BYTE_A0

// TODO: CMD_BYTE_A1

// TODO: CMD_BYTE_A2

// TODO: CMD_BYTE_A3

#define RESET_ARRAY(v)                  { CMD_BYTE_A4, 0, v, 0, 0, NULL }

#define CLEAR_ARRAY(v)                  { CMD_BYTE_A5, 0, v, 0, 0, NULL }

#define UPDATE_VARINT(o,v,i)            { CMD_BYTE_A6, o, v, i, 0, NULL }

#define UPDATE_VARVAR(o,a,b)            { CMD_BYTE_A7, o, a, b, 0, NULL }

#define SET_ARRAYVAL(v,i,x)             { CMD_BYTE_A8, 0, v, i, x, NULL }

#define SCENARIO_CALC(v,a,b)            { CMD_BYTE_A9, 0, v, a, b, NULL }

#define SCENARIO_ADVANCE(v,a)           { CMD_BYTE_AA, 0, v, a, 0, NULL }

// r is the value to put in DUNGEON_RESULT.
// e is the value to put in DUNGEON_ENTER.
#define SET_DUNGEON_RES(r,e)            { CMD_BYTE_AB, 0, r, e, 0, NULL }

#define SET_PLAYER_KIND(k)              { CMD_BYTE_AC, 0, k, 0, 0, NULL }

#define UNLOCK_FRIEND_AREA(a)           { CMD_BYTE_AD, TRUE, a, 0, 0, NULL }

#define CMD_UNK_AE(r)                   { CMD_BYTE_AE, TRUE, r, 0, 0, NULL }

#define CMD_UNK_AF(r, b)                { CMD_BYTE_AF, b, r, 0, 0, NULL }

#define SET_RESCUE_CONQUERED(s)         { CMD_BYTE_B0, TRUE, s, 0, 0, NULL }

// TODO: CMD_BYTE_B1

// TODO: CMD_BYTE_B2

#define JUMPIF_EQUAL(v,i,l)             { CMD_BYTE_B3, l, v, i, 0, NULL }

#define JUMPIF(o,v,i,l)                 { CMD_BYTE_B4, o, l, v, i, NULL }

#define JUMPIF_2(o,a,b,l)               { CMD_BYTE_B5, o, l, a, b, NULL }

#define JUMPIF_ARRAY(v,i,l)             { CMD_BYTE_B6, 0, l, v, i, NULL }

#define JUMPIF_SUM(o,v,i,l)             { CMD_BYTE_B7, o, l, v, i, NULL }

#define JUMPIF_SCENE_LT(v,a,b,l)        { CMD_BYTE_B8, l, v, a, b, NULL }

#define JUMPIF_SCENE_EQ(v,a,b,l)        { CMD_BYTE_B9, l, v, a, b, NULL }

// Many JUMPIF_SCENE_EQ on one variable in a single command: `t` is an array of
// struct SceneCase, tried in order. tools/event_editor/scenes.py emits it.
#define JUMPIF_SCENE_TABLE(v,t)         { CMD_BYTE_B9, 0, v, ARRAY_COUNT(t), 0, (const u8 *)(t) }

#define JUMPIF_SCENE_GT(v,a,b,l)        { CMD_BYTE_BA, l, v, a, b, NULL }

// Jumps to a label if `CheckQuest(i)` returns TRUE.
// i: The quest to check. See enum "MainQuest".
// l: The label to jump to.
#define JUMPIF_SCENARIOCHECK(i,l)       { CMD_BYTE_BB, l, i, 0, 0, NULL }

#define JUMPIF_CUTSCENE_FLAG(f,l)       { CMD_BYTE_BC, l, f, 0, 0, NULL }

#define JUMPIF_UNK_BD(i,l)              { CMD_BYTE_BD, l, 0, i, 0, NULL }

#define JUMPIF_UNK_BE(l)                { CMD_BYTE_BE, l, 0, 0, 0, NULL }

#define JUMPIF_HASITEM(i,l)             { CMD_BYTE_BF, l, i, 0, 0, NULL }

#define CJUMP_VAR(v)                    { CMD_BYTE_C0, 0, v, 0, 0, NULL }

#define CJUMP_CALC_VI(o,v,i)            { CMD_BYTE_C1, o, v, i, 0, NULL }

#define CJUMP_CALC_VV(o,a,b)            { CMD_BYTE_C2, o, a, b, 0, NULL }

#define CJUMP_RANDOM(h)                 { CMD_BYTE_C3, 0, h, 0, 0, NULL }

#define CJUMP_SCENARIO_0(v)             { CMD_BYTE_C4, 0, v, 0, 0, NULL }

#define CJUMP_SCENARIO_1(v)             { CMD_BYTE_C5, 0, v, 0, 0, NULL }

#define CJUMP_UNK_C6(a)                 { CMD_BYTE_C6, 0, 0, a, 0, NULL }

#define CJUMP_DIRECTION                 { CMD_BYTE_C7, 0, 0, 0, 0, NULL }

// C8: distance calculation with that weird 80A7AE8
#define CJUMP_UNK_C8(a)                 { CMD_BYTE_C8, 0, 0, a, 0, NULL }

// C9: ditto, but with one hardcoded pos of four
#define CJUMP_UNK_C9(a)                 { CMD_BYTE_C9, 0, 0, a, 0, NULL }

#define CJUMP_DIR_TO_LINK(l)            { CMD_BYTE_CA, 0, 0, l, 0, NULL }

#define CJUMP_UNK_CB(h)                 { CMD_BYTE_CB, 0, h, 0, 0, NULL }

#define COND_EQUAL(v,t)                 { CMD_BYTE_CC, 0, t, v, 0, NULL }

#define COND(o,v,t)                     { CMD_BYTE_CD, o, t, v, 0, NULL }

#define COND_VAR(o,v,t)                 { CMD_BYTE_CE, o, t, v, 0, NULL }

#define MSG_VAR(b,v,a)                  { CMD_BYTE_CF, b, v, a, 0, NULL }

#define VARIANT(c,s)                    { CMD_BYTE_D0, 0, c, 0, 0, s    }

#define VARIANT_DEFAULT(s)              { CMD_BYTE_D1, 0, 0, 0, 0, s    }

#define ASK_DEBUG(b,h,a,s)              { CMD_BYTE_D2, b, h, a, 0, s    }

#define ASK1(b,h,a,s)                   { CMD_BYTE_D3, b, h, a, 0, s    }

#define ASK2(b,h,a,s)                   { CMD_BYTE_D4, b, h, a, 0, s    }

#define ASK3(b,h,a,s)                   { CMD_BYTE_D5, b, h, a, 0, s    }

#define ASK1_VAR(b,h,a,v)               { CMD_BYTE_D6, b, h, a, v, NULL }

#define ASK2_VAR(b,h,a,v)               { CMD_BYTE_D7, b, h, a, v, NULL }

#define ASK3_VAR(b,h,a,v)               { CMD_BYTE_D8, b, h, a, v, NULL }

#define CHOICE(h,s)                     { CMD_BYTE_D9, 0, h, 0, 0, s    }

// TODO: CMD_BYTE_DA

#define WAIT(f)                         { CMD_BYTE_DB, 0, f, 0, 0, NULL }

#define WAIT_RANDOM(a,b)                { CMD_BYTE_DC, 0, a, b, 0, NULL }

#define STOP_ANIMATION_ON_CURRENT_FRAME { CMD_BYTE_DD, 0, 0, 0, 0, NULL }

// Wait until the lives emotion/sprite effect from EMOTION_EFFECT finishes.
#define WAIT_EFFECT                     { CMD_BYTE_DE, 0, 0, 0, 0, NULL }

// Wait until the current screen fade finishes (same waiter as FADE_IN/OUT).
#define WAIT_FADE                       { CMD_BYTE_DF, 0, 0, 0, 0, NULL }

// Wait until the current BGM is no longer the given track (timeout ~180s).
#define WAIT_BGM(id)                    { CMD_BYTE_E0, 0, id, 0, 0, NULL }

#define WAIT_FANFARE1(id)               { CMD_BYTE_E1, 0, id, 0, 0, NULL }

#define WAIT_FANFARE2(id)               { CMD_BYTE_E2, 0, id, 0, 0, NULL }

#define AWAIT_CUE(id)                   { CMD_BYTE_E3, 0, id, 0, 0, NULL }

#define ALERT_CUE(id)                   { CMD_BYTE_E4, 0, id, 0, 0, NULL }

// Await cue id, then require GroundScriptLockCond(id, cond) before continuing.
// a: cue / branchDiscriminant. b: condition value stored in gUnlockBranchLabels[a].
#define AWAIT_CUE_COND(a, b)            { CMD_BYTE_E5, b, a, 0, 0, NULL }
#define CMD_UNK_E5(a, b)                AWAIT_CUE_COND(a, b)

#define CALL_LABEL(x)                   { CMD_BYTE_E6, 0, x, 0, 0, NULL }

#define JUMP_LABEL(x)                   { CMD_BYTE_E7, 0, x, 0, 0, NULL }

#define CALL_SCRIPT(x)                  { CMD_BYTE_E8, 0, x, 0, 0, NULL }

#define JUMP_SCRIPT(x)                  { CMD_BYTE_E9, 0, x, 0, 0, NULL }

#define CALL_STATION(g,s)               { CMD_BYTE_EA, s, g,-1, 0, NULL }

#define JUMP_STATION(g,s)               { CMD_BYTE_EB, s, g,-1, 0, NULL }

#define EXECUTE_MAP_VAR(v)              { CMD_BYTE_EC, 0, v, 0, 0, NULL }

#define RESET_CALLER                    { CMD_BYTE_ED, 0, 0, 0, 0, NULL }

#define RET_DIRECT                      { CMD_BYTE_EE, 0, 0, 0, 0, NULL }

#define RET                             { CMD_BYTE_EF, 0, 0, 0, 0, NULL }

#define HALT                            { CMD_BYTE_F0, 0, 0, 0, 0, NULL }

#define END_DELETE                      { CMD_BYTE_F1, 0, 0, 0, 0, NULL }

// Unused
#define CMD_F2                          { CMD_BYTE_F2, 0, 0, 0, 0, NULL }

// Unused
#define CMD_F3                          { CMD_BYTE_F3, 0, 0, 0, 0, NULL }

// Serves as an offset which the script can reference for jumps.
#define LABEL(x)                        { CMD_BYTE_F4, 0, x, 0, 0, NULL }

// Unused
#define CMD_F5                          { CMD_BYTE_F5, 0, 0, 0, 0, NULL }

#ifdef NONMATCHING
#define DEBUGINFO                       { CMD_BYTE_F6, 0, __LINE__, 0, 0, __FILE__ }
#define DEBUGINFO_O(originalLineNum)    DEBUGINFO
#else
#define DEBUGINFO_O(originalLineNum)    { CMD_BYTE_F6, 0, originalLineNum, 0, 0, FAKE_FILENAME }
#endif

//#endif // GUARD_DATA_SCRIPT_H
