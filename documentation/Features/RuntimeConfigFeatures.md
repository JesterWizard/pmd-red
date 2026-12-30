# Runtime-config features

Single-toggle gameplay features, each gated by a `gRuntimeConfig` field in
[`include/runtime.h`](../../include/runtime.h) /
[`configs/runtime.c`](../../configs/runtime.c) (default shown in the table;
set the field to `FALSE`/`TRUE` in `runtime.c` or at runtime from the debug
menu / RescueTemple for vanilla behaviour unless noted). Consolidated from
the former per-feature docs.

| Feature | Toggle | Default | Effect |
|---|---|---|---|
| Gummis in Town | `gummis_in_town` | `TRUE` | Town Team list gets the Friend Area **Give Gummi** flow (IQ + stat boosts) |
| PMD2 Send Home | `pmd2_send_home` | `TRUE` | Recruits can be sent to their Friend Area mid-dungeon; full-party recruits offer Send Home |
| Status Condition EXP | `status_condition_exp` | `TRUE` | Enemies fainting to residual status damage grant team EXP |
| Refresh Bulletin on Exit | `refresh_bulletin_on_exit` | `TRUE` | Opening the bulletin board rerolls unused slots (field name kept for save compat; regen runs on open) |
| Multi-Select Selling | `multi_select_selling` | `TRUE` | Kecleon sell supports L/R multi-select + bulk confirm |
| Expanded Job Slots | `expanded_job_slots` | `TRUE` | Accept up to 16 jobs (board still lists 8; grows the mail save chunk — older saves incompatible) |
| Unrestricted Bulletin Jobs | `unrestricted_bulletin_jobs` | `TRUE` | New jobs may reuse dungeon/floors already in the Job List |
| Starter Confirm Preview | `starter_confirm_preview` | `TRUE` | A on a starter/partner opens a stats/features/moves/info preview + Yes/No confirm |
| Evolution Stat Boost | `evolution_stat_boost` | `TRUE` | Each evolution multiplies current stats ×1.10 (level-up caps) |
| PMD2 Dungeon Gummi Stats | `pmd2_gummi_stats` | `TRUE` | Dungeon gummis can roll permanent basic-stat gains (team only) |
| Damage Preview | `damage_preview` | `TRUE` | Move submenu shows dry-run damage range + accuracy vs first target |
| Dungeon HP Bars | `dungeon_hp_bars` | `TRUE` | Floating HP bar over every visible Pokémon (hidden at full HP / KO / while moving) |
| Keep Allies Overnight | `keep_allies` | `TRUE` | Recruited allies stay on the team across days/dungeon returns (except the fugitive arc) |
| Excess-Damage EXP Bonus | `overkill_exp_bonus` | `TRUE` | One-shot from full HP: +25% EXP per extra max-HP chunk of overkill |
| Softlock Recovery | `softlock_recovery` | `TRUE` | VBlank watchdog soft-resets after 300 missed frame updates (saves untouched) |
| Boss Recruit | `boss_recruit` | `FALSE` | Postgame bosses always offer to join after defeat |

## Details

### Gummis in Town (`gummis_in_town`, default TRUE)
Town Team members get the same Give Gummi flow as Friend Areas
(`GetGummiItemStatBoost`); the option is greyed with no gummis in the
Toolbox. Town list only; dungeon eating unchanged (see PMD2 Dungeon Gummi
Stats). Code: `src/friend_list_menu.c`, `src/code_80227B8.c`.

### PMD2 Send Home (`pmd2_send_home`, default TRUE)
New recruits show **Send Home** on the dungeon Team menu instead of
Farewell; a recruit who cannot fit (4-member / 6-body-size limit) lets you
send a member or the recruit home and continue. Friend Area capacity is
checked immediately. No save-layout change. Code:
`src/dungeon_mon_recruit.c`, `src/dungeon_action_handler.c`,
`src/dungeon_menu_team.c`.

### Status Condition EXP (`status_condition_exp`, default TRUE)
Status KOs (burn, poison, constriction, wrap, curse, leech seed, perish
song, nightmare) award the normal team EXP share (multipliers honoured).
Does not enable recruitment on status KOs; enemies only. Code:
`src/dungeon_damage.c` (`DealDamageToEntity_Async`).

### Refresh Bulletin on Exit (`refresh_bulletin_on_exit`, default TRUE)
Opening the board regenerates unused `pelipperBoardJobs` slots; accepted
jobs are untouched. Regen runs on open (`sub_802E864`), not on teardown
(regenerating during teardown stuck the menu cursor in OAM). Code:
`src/pelipper_board.c`, `src/code_80958E8.c`.

### Multi-Select Selling (`multi_select_selling`, default TRUE)
L/R marks shoppable bag items (refused if the total would exceed the money
cap; unmarked price hides while marked); A confirms one bulk sale at the
combined price using the Sell All dialogue. Sell All unchanged. Code:
`src/kecleon_bros4.c`, `src/kecleon_bros1.c`.

### Expanded Job Slots (`expanded_job_slots`, default TRUE)
Accept cap 16 instead of 8; the board still lists 8. **Save-incompatible:**
the mail chunk grew (`MAIL_INFO_SAVE_SIZE 0x221 → 0x280`) — start a New Game
or use a save written with this layout. Holding >8 jobs with the toggle off
keeps them but blocks new accepts. Code: `include/constants/mailbox.h`,
`src/code_80958E8.c`, `src/pelipper_board.c`, `src/mailbox.c`, `src/save.c`.

### Unrestricted Bulletin Jobs (`unrestricted_bulletin_jobs`, default TRUE)
Skips the accepted-job floor collision check in job generation (board/board
and mailbox/mailbox uniqueness unchanged), so boards keep filling to 4–8
listings. Code: `src/code_80958E8.c` (`GenerateMailJobDungeonInfo`).

### Starter Confirm Preview (`starter_confirm_preview`, default TRUE)
A on a direct starter pick or partner opens a summary (Stats at level 5 /
Features / Moves / Info tabs) then a Yes/No confirm; B/No returns to the
list. Quiz-assigned heroes skip it. Code: `src/starter_confirm_menu.c`,
`src/personality_test1.c`.

### Evolution Stat Boost (`evolution_stat_boost`, default TRUE)
Each evolution multiplies current HP/Atk/Sp.Atk/Def/Sp.Def by 110%
(integer math, level-up caps; compounds ×1.21 over two evolutions; low
stats may round to +0). Overworld and in-dungeon enemy evolutions; not
retroactive. Code: `src/pokemon_evolution.c`, `src/dungeon_leveling.c`.

### PMD2 Dungeon Gummi Stats (`pmd2_gummi_stats`, default TRUE)
Eligible team members (best type IQ affinity ≥3, or IQ already 999) roll
after the IQ/Belly effects: 1% +1 to all four stats, 24% +1 to one random
stat. Approximate Explorers rates, not byte-accurate. Code:
`src/dungeon_item_action.c` (`HandleGummiItemAction`).

### Damage Preview (`damage_preview`, default TRUE)
Opening a move's submenu shows dry-run `CalcDamage` min/max and combined
accuracy against the first target in range; read-only (no RNG advance).
Only from the moves list (not free-aim); linked moves show the selected
slot only; fixed/OHKO handlers show `--`. Code:
`src/dungeon_damage_preview.c`, `src/dungeon_menu_moves.c`,
`src/dungeon_move_util.c`, `src/dungeon_damage.c`.

### Dungeon HP Bars (`dungeon_hp_bars`, default TRUE)
12-frame fill bars (green→red) above visible Pokémon, hidden at full HP,
≤0 HP, or while moving. Art `graphics/custom/hp_bars.png` at OBJ tile base
`0x232`, palette bank 13 — **not** `0x380` (type-3 effects live at `0x370`
and would corrupt). One OAM entry per Pokémon. Code:
`src/dungeon_hp_bars.c`, `src/dungeon_mon_sprite_render.c`.

### Keep Allies Overnight (`keep_allies`, default TRUE)
Skips auto Stand By on dungeon return / day end and the disperse popup.
Explicit Stand By/Farewell still dismiss; during the fugitive arc
(`QUEST_SQUARE_ASLEEP`) vanilla dismissal runs. Code: `src/pokemon.c`.

### Excess-Damage EXP Bonus (`overkill_exp_bonus`, default TRUE)
One-shotting a full-HP foe (not the OHKO sentinel): +25% EXP per additional
max-HP chunk of damage past 0, applied after the exp multiplier and shared
with the team. Partial-HP KOs never qualify. Code: `src/dungeon_damage.c`
(defeat path in `HandleDealingDamageInternal_Async`).

### Softlock Recovery (`softlock_recovery`, default TRUE)
A VBlank watchdog stops the game when the main loop misses its frame update
for 300 VBlanks (~5 s); save data untouched. Only catches hard hangs (frames
stopping), not script waits; flash writes pause the watchdog so a save is
never interrupted. Old saves zero this byte — re-enable from the debug menu
once. Code: `src/reg_control.c`, `src/flash.c`.

In the sky build the watchdog and `FatalError` draw a report first
(`src/sky_crash_screen.c`): the reason (a fatal error's message, file and
line), the interrupted address and the return addresses on the stack. A
restarts. Look the addresses up with `arm-none-eabi-addr2line -f -e
pmd_red.elf` on the ELF of the same build. Other builds still reset at once.

### Boss Recruit (`boss_recruit`, default FALSE)
Postgame only (leader switching unlocked): a defeated boss always asks to
join — any team member's KO counts, at any distance/sight; full team gets
the Send Home choice. Never-recruitable species (rate −999) and one-time
legendaries unchanged; Celebi's cutscene unchanged. Vanilla rates per 1000
range from 30% (birds) / 50% (Kyogre) / 99.9% (Mewtwo…) down to 0.1%
(dogs/Regis) and negative (Groudon/Rayquaza/Deoxys, needing level bonus).
Save record is v4 (0x4C bytes; static assert catches overflow). Code:
`src/dungeon_mon_recruit.c`, `src/dungeon_damage.c`, `src/runtime_config.c`.
