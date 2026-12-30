# Late Night Soul — comprehensive agent handoff

Prepared: **2026-12-27**

Purpose: let another agent begin a different game feature without losing the
current story, assets, save compatibility, or local work.

**Published checkpoint:** the original game work through the Petalburg car
approach was committed as
`9ac0aa1c558ae4f1253d1b355514a774a8e26e4d` and pushed to
`integrate-teerth-main`. Pull request
[#16](https://github.com/Supra16/Late_Night_Soul/pull/16) is open against `main`.
The published handoff update is included on the same branch. The PR has not
been merged. Later Electivire balance notes in section 5.9 describe subsequent
work; check current HEAD/status before assuming those changes are in a clone.

## 1. Read this first

**The Petalburg checkpoint source is committed and available on GitHub's
`integrate-teerth-main` branch. A fresh clone can obtain the complete checkpoint
by checking out that branch; `main` does not include this PR until it is merged.
Check the actual HEAD and working-tree status before editing.**

The game is a work-in-progress Pokémon Emerald GBA ROM hack based on
`pokeemerald-expansion`. Many internal Emerald names remain deliberately:
Scenic Town is `OldaleTown`, Surya uses `TRAINER_ROXANNE_1`, and so on. Do not
rename inherited identifiers merely for consistency.

The latest requested feature is implemented and delivered:

- Teerth's red car blocks the **left** Petalburg parking entrance.
- A visible striped barrier blocks the **right** entrance.
- Approaching the area automatically walks the player up to the car.
- Dialogue starts after movement finishes.
- Teerth says hi, his girlfriend interrupts, and he says to come back later.
- Talking to him does **not** unlock the gym.
- Nihaal's earlier handoff now says **save Sid**, not stop Sid.
- Wally's catching tutorial and the Norman introduction no longer run.

There is no outstanding user instruction to continue that scene or reopen
the gym. The next agent should work on the **new aspect the user specifies**,
not invent the next chapter or change these decisions.

### Immediate startup checklist

1. Open `C:\Users\supra\workspace\nihaal-pokemon-demo`.
2. Read this document and the feature-specific documents relevant to the new task.
3. Inspect `git status --short --branch` and the actual files before editing.
4. Treat existing modifications AND untracked files as valuable current work.
5. Run the baseline checks if changing code, scripts, maps, or assets.
6. Make narrowly scoped changes; preserve unrelated quests and saves.
7. Build and deliver a uniquely named ROM when the task calls for a playable build.
8. Do not commit, push, merge, install packages, close the emulator, or reset
   story progress unless the user authorizes that action.

## 2. Environment and important paths

| Purpose | Path |
| --- | --- |
| Authoritative editable source | `C:\Users\supra\workspace\nihaal-pokemon-demo` |
| Windows shell | PowerShell |
| WSL distribution used | Ubuntu |
| Existing Linux build tree | `/root/nihaal-pokemon-demo-build` |
| Same build tree from Windows | `\\wsl.localhost\Ubuntu\root\nihaal-pokemon-demo-build` |
| Original supplied artwork/reference folder | `C:\Users\supra\Desktop\Pokemon Late Night Soul` |
| Delivered ROM/save folder | `C:\Users\supra\Desktop\Late Night roms` |
| Older ROM/save archive | `C:\Users\supra\Desktop\Late Night roms\old` |
| Approved working/temp directory | `C:\Users\supra\AppData\Local\Temp\opencode` |
| Current source-overlay sync helper | `C:\Users\supra\AppData\Local\Temp\opencode\sync_teerth_integration.py` |
| Archive helper | `C:\Users\supra\AppData\Local\Temp\opencode\archive_old_roms_20261225.py` |

Windows Python has Pillow and NumPy available for the asset tools. Some older
experiments used additional packages, but current builders should not require
installing new dependencies just to continue this work.

The WSL environment already has `make`, `arm-none-eabi-gcc`, Python, and the
configured GBA test tooling. Build in the Linux tree rather than under `/mnt/c/`
for speed. Check the existing environment before attempting installation.

### Documentation precedence

Start with `COLLABORATING.md` for general conventions, then use this handoff
and current `docs/` feature files for the actual local game state.

`README.md` and parts of `COLLABORATING.md` contain older demo descriptions:
for example, their Grubbin/Sandile starter descriptions are stale. The current
starters are **Cubchoo / Elekid / Trapinch**. Their clean-branch Git examples
are not instructions to discard local edits or replace this integration branch.

No `AGENTS.md` was found during the current work; recheck if one is later added.

## 3. Git, integration, and collaboration status

Published integration state and historical reference points:

| Item | Value |
| --- | --- |
| Current branch | `integrate-teerth-main` |
| Published game checkpoint | `9ac0aa1c558ae4f1253d1b355514a774a8e26e4d` |
| Published checkpoint subject | `Checkpoint Surya quests, Gallery story, and Petalburg car staging` |
| Open PR into `main` | [#16](https://github.com/Supra16/Late_Night_Soul/pull/16) |
| Pre-checkpoint HEAD | `78adafdcb606d630c527f1d5d3b200b6a9366687` |
| Pre-checkpoint HEAD subject | `Merge main into Teerth integration and resolve shared IDs` |
| Tracking branch | `late-night-soul/integrate-teerth-main` |
| Tracking status | Game checkpoint pushed; this documentation update follows on the same branch |
| Earlier pushed Teerth checkpoint | `0d5b613ffe280e5af9d18257ac4febd32bec5214` |
| Locally cached `late-night-soul/main` | `1b0f5288a4eecfb9af20aa07edbd9203fa1f46c2` |

The checkpoint push and PR creation were confirmed. The cached `main` hash
is a historical local-ref observation, not a claim that remote `main` has
been freshly fetched. Review the PR's current status before integration.

Historical integration context:

- Repository: `https://github.com/Supra16/Late_Night_Soul`.
- PR #11 (`https://github.com/Supra16/Late_Night_Soul/pull/11`) was closed unmerged.
- The last known main snapshot contains Nipun's PR #12.
- Nipun's main-only chapter is **not integrated into this working tree**.
  Do not assume otherwise or merge it as part of an unrelated task.

### Published checkpoint scope

Surya's café/recruitment/puzzles, roadblock removals, the Gallery chapter,
custom starters/Mega Electivire, bedroom preview changes, battle rendering,
and the Petalburg car scene are all included in the committed and pushed
checkpoint. Generated assets, tests and the handoff are included as well.
They can be obtained from the integration branch on GitHub.

Important areas included in the checkpoint:

- `data/maps/`, `data/layouts/`, `data/scripts/`, `data/tilesets/`
- `src/data/`, `src/overworld.c`, `src/sprite.c`, battle graphics/animation code
- `include/constants/`, new feature headers, special declarations
- `graphics/pokemon/electivire/mega/`, custom object/trainer art
- `test/lns/`, `tools/lns/`, `docs/`, `DIALOGUE.md`

**Never discard changes using `git reset --hard` or `git checkout --`.**
A clone or worktree at the old base commit omits the checkpoint.
A worktree at the published checkpoint includes committed assets, but still omits
any subsequent uncommitted changes. If isolation is required, verify the exact
commit and arrange a complete, reviewed snapshot of any additional local work.

Do not stage everything indiscriminately. Source-only commits should be
reviewed and authorized; ROMs, emulator saves, credentials and private files
must stay out of GitHub.

## 4. Latest delivered build and verification

Latest ROM:

```text
C:\Users\supra\Desktop\Late Night roms\late-night-petalburg-car-approach.gba
```

- Size: **33,554,432 bytes** (32 MiB padded ROM).
- SHA-256:
  `468a2ecc86eb222bdd75ebcf4625df642f35931b0ce219463d973c1b768d8471`
- Python source/asset regressions: **133 passed**.
- `tools/lns/check_scripts.py`: passed.
- Compiled `LNS:` engine tests: **67 passed**.
- Build succeeded.

Latest Linux logs:

```text
/root/petalburg-car-approach-build.log
/root/petalburg-car-approach-tests.log
```

Build memory report:

- EWRAM: 230,816 B / 256 KiB, about 88.05%.
- IWRAM: 28,372 B / 32 KiB, about 86.58%.
- ROM: about 26,557 KiB / 32 MiB, about 81.05%.

Keep these limits in mind before adding large buffers, effects or assets.

### Verification limits

All reported checks here are automated. Generated map/sprite previews were
inspected, but **no manual emulator playtesting was performed by this agent**.
Do not describe a generated preview as an emulator screenshot or imply that
all visual transitions have been manually confirmed.

Some older missing-NPC/blue-screen reports were not manually reproduced and
their precise cause was not established. Do not claim a complete diagnosis.

## 5. Current story and feature state

### 5.1 Opening, starters, and testing bedroom

- The demo opening/group chat leads to the bedroom.
- The lab now offers level-10 **Cubchoo / Elekid / Trapinch**.
- Route 103 rival choices were updated consistently.
- Legacy Grubbin/Sandile starter recognition remains supported.
- Existing Pokémon in old saves are not replaced or converted.
- Internal filenames and inherited trainer IDs often retain Emerald names.

Relevant files:

```text
data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc
data/maps/Route103/scripts.inc
src/field_specials.c
data/scripts/gym_tester.inc
src/data/trainers.party
```

### 5.2 Surya café and recruitment quest

The Littleroot right-hand house entrance at `(14,8)` leads to `SuryaCafe`.
The café is a supplied-art, compact 19×17 interior. It contains an assistant,
Ria, a bookshelf passage, a soccer-room door and a meditation-room door.

Quest flow:

1. Speak to Surya in the meditation room.
2. Get the actual appointment-slip key item from the café assistant.
3. Revisit Surya and hear his **perfect focus** excuse.
4. Recruit Ria, Simi, and Steph.
5. With all three recruited and a usable party, enter the meditation viewing
   aisle at row seven.
6. Their confrontation, Surya's cushion animation, approach and battle play.
7. Losses can be retried without replaying recruitment.
8. After victory, the assistant can book a rematch.

**Both** the appointment slip and the focus-excuse flag are required to unlock
the soccer and calendar challenges. Native code and scripts share this gate.

Surya retains `TRAINER_ROXANNE_1`, his existing team, the **Stone Badge**, and
**Rock Tomb**. Do not move him to a different gym slot or change his team as
part of unrelated work.

Important files:

```text
data/maps/SuryaCafe/
data/maps/SuryaMeditation/
data/scripts/surya_quest.inc
include/surya_quest.h
tools/lns/build_surya_cafe.py
tools/lns/build_meditation_room.py
docs/surya-cafe.md
docs/surya-meditation.md
```

Flavor interactions already implemented: dusty guitar, cookie case, laptop
with `DEEP WORK: DAY ONE`/Beli, and the customer's matcha/Beli story. Preserve
the furniture footprints, reachable interaction edges, and closed staff area.
Ria is the current provisional spelling.

### 5.3 Simi's soccer tryout

- Access: café lower-left side door.
- Push one ball with A into goals 1, 2, 3 **in order within two minutes**.
- No HUD; a one-time “60 seconds left!” textbox appears halfway through.
- No relocation after the first two goals.
- Expiry/reset restarts the entire attempt safely using a same-map warp.
- Leaving, re-entry, or loading ends unfinished attempts.
- Completion/recruitment persist; completed saves can practice again.

The timer uses elapsed VBlank frames, including menus. Resets wait until it is
safe. Do not restore the old custom timer HUD/VRAM overlay or live player
teleports; those approaches caused visual/camera problems.

Files: `src/surya_tryout.c`, `include/surya_tryout*.h`,
`data/maps/SuryaTryout/`, `tools/lns/build_surya_tryout.py`,
`docs/surya-tryout.md`.

### 5.4 Steph/Nihaal shared-calendar study

- Access: café upper-left bookcase, inspected from below.
- Agreeing reveals a permanent real passage; declining changes nothing.
- Steph and Nihaal are inside.
- FOLLOW/WAIT is local to this room, not a global follower setting.
- Nihaal uses a bounded breadcrumb trail of the player's departed tiles,
  normal walking speed, and carefully scoped reversal/swap collision rules.

Puzzle:

1. Player and waiting Nihaal hold the two red plates.
2. Nihaal holds the blue plate `(11,11)` to keep a temporary crossing open.
3. Player crosses and operates lever `(20,3)` for a permanent reunion route.
4. Player, Nihaal, and crate occupy the three final gold plates:
   `(26,6)`, `(30,9)`, `(26,13)`.
5. **All six assignments are accepted.** No plate belongs exclusively to the crate.
6. Collect the calendar at `(28,2)` and bring it to Steph.

The calendar's prom-night entry is **“Strategic solitude.”**

Guidance was intentionally reduced. Nihaal gives a one-time observation:
“Three plates? We'll need something else here for the third.”
Do not restore step-by-step solution dialogue.

Earned gates/calendar/recruitment persist through resets and older-save
migration. WAIT/reset/exit clear pending follower movement. The crate and
Nihaal remain loaded offscreen in this room only.

Files: `src/surya_calendar.c`, `include/surya_calendar*.h`,
`data/scripts/surya_calendar.inc`, `data/maps/SuryaCalendar/`,
`tools/lns/build_surya_calendar.py`, `tools/lns/render_surya_study.py`,
`docs/surya-calendar.md`.

### 5.5 Roadblocks already retired

- Oldale/Scenic Town's sketching/footprints NPC and west-exit pushback are removed.
- Petalburg's forced gym-tour boy is hidden; its old trigger behavior is retired.
- Existing object slots are retained rather than renumbered.
- These removals do not bypass unrelated gym/story progression.

See `docs/oldale-west-exit.md`, `docs/petalburg-west-exit.md`,
the corresponding Python/C tests, and the cleanup helpers in
`src/field_specials.c`.

The deliberately **closed parking entrance** is a newer story-specific block,
not a reason to reinstate the old Petalburg gym-tour boy.

### 5.6 Nihaal and the Gallery chapter

The post-Nihaal chapter takes place in **Scenic Town / `OldaleTown`**, outside
his existing house. There is **no separate yard map**.

Staging and dialogue decisions:

- Nihaal reports a text from Mahika; Mahika is a mutual, not a friend-group member.
- There is no separate “MAHIKA: come outside” textbox.
- The player's interrupted line stays readable and requires acknowledgement.
- Nihaal visibly runs the entire house-exit route; the camera follows him.
- “This idiot” requires acknowledgement before the player runs after him.
- A Magma-grunt placeholder Gallery operative approaches with Dugtrio.
- Earthquake shakes the screen and breaks the fence; both attackers flee.
- The camera returns to the player/Nihaal **before** JT's exposition.
- Player and Nihaal face JT when he speaks.
- JT is an external operative hunting the Gallery; that is background author
  context, not an explicit role explanation in his dialogue.
- JT does not drive in, scare dogs, repair the fence or call the group's plans
  “our plans.”
- Nihaal stays to repair the fence and offers remote support.
- His handoff now says: **“Head to DEWFORD. You've got to save SID.
  Get to him first.”**
- Sullivan/Peeko remain the lead for passage across the water.
- The scene does not grant sailing progress.

Ordinary interaction cannot replay a completed chapter. The scientist's
**NIHAAL STORY SCENE** checkpoint can replay it, resetting only that chapter
and the relevant Nihaal encounter checkpoint, not unrelated quests.

Files:

```text
data/scripts/nihaal_gallery.inc
src/nihaal_gallery.c
include/nihaal_gallery.h
data/maps/OldaleTown/
data/maps/LittlerootTown_MaysHouse_1F/
tools/lns/build_nihaal_gallery.py
docs/nihaal-gallery-scenic.md
```

**Critical map-ID warning:** the removed yard used `(group 1, map 14)`.
Continue/header lookup migration aliases it to Scenic Town. **Do not reuse
that slot or blindly append a new map to that group.**

### 5.7 Petalburg car scene — latest feature

Current geometry:

| Element | Coordinates / behavior |
| --- | --- |
| Car object | local ID 10, anchor `(13,9)`, facing up |
| Reused graphics | `OBJ_EVENT_GFX_TEERTH_DRIVING_RED`, exactly the existing gym sprite |
| Actual car footprint | columns 13–14, rows 7–9 |
| Right lane | columns 16–17, rows 7–9 blocked |
| Visible right barrier | row 9, metatiles `0x2C0`, `0x2C1` |
| Legacy center tiles | `(15,8)` and `(15,9)` blocked |
| Final player position | `(14,10)`, facing north |
| Automatic trigger perimeter | `(11..19,12)`, plus `(11,10..11)` and `(19,10..11)` |
| Intro completion | `FLAG_TEERTH_PETALBURG_INTRO_DONE = 0x29D` |

There are **13** approach triggers. Scripts lock control, invoke a bounded
native path planner, wait for the movement to finish, face the car, and only
then open the dialogue. Planning uses actual collision and active NPC
occupancy. Failure aborts safely without consuming the intro.

Dialogue:

> TEERTH: Oh, hey, {PLAYER}! What's up?
>
> GIRLFRIEND: TEERTH! You're supposed to focus on me!
>
> TEERTH: Right! Sorry!
>
> I can't talk right now, {PLAYER}. Come back later, okay?

Afterward, talking to the car gives a shorter “Not right now / come back
later” reply. Automatic dialogue is one-time. **Previously completed saves
retain completion and do not automatically replay the new approach staging.**

Normal gym access remains closed:

- Old parking coordinate-warp triggers are removed.
- The old `PetalburgCity_EventScript_ParkingArch` compatibility label no longer warps.
- The legacy exterior warp entry remains in its slot but its tile is blocked.
- Neither dialogue completion nor repeated interaction opens either entrance.
- The scientist's explicit gym-testing shortcut remains available.
- Gym-five team, rewards and errands are unchanged.

Save handling:

- Only the car's appended cached template is refreshed.
- A live car still at its older location `(16,12)` is repositioned.
- An outdoor save standing on newly blocked entrance cells recovers to `(14,10)`.
- The parking gym exit now returns to `(14,10)`, not the car-covered `(14,9)`.
- A legacy save inside Norman's old gym exits to `(14,10)` without its old scenes.
- Wally tutorial city states 2/4 are retired; gym introduction states 0/1
  normalize to 2. The preparation helper does not reset later gym states.
- An inherited city transition still maps gym state 8 to 7; do not confuse
  helper-level state-preservation tests with a claim about every legacy hook.

Primary files:

```text
data/maps/PetalburgCity/map.json
data/maps/PetalburgCity/scripts.inc
data/layouts/PetalburgCity/map.bin
data/maps/PetalburgCity_Gym/scripts.inc
data/maps/TeerthParking/scripts.inc
src/petalburg_intro.c
include/petalburg_intro.h
tools/lns/build_petalburg_intro.py
docs/petalburg-teerth-intro.md
```

Barrier allocation:

- Eight previously unreferenced secondary local tiles **320–327**,
  global tile IDs **832–839**, in the existing 128×256 tilesheet.
- Two appended secondary metatiles, global IDs **`0x2C0` / `0x2C1`**.
- Existing primary palette **1**; no extra palette or VRAM growth.
- The builder checks that the original first 192 metatiles do not reference
  those tile IDs.
- It also clears the previous car footprint at columns 16–17, rows 10–12.
  Do not repurpose those cells or reserved graphics without updating the builder.
- The builder is repeat-safe, but its size/allocation assertions must be
  reviewed if another feature expands this shared tileset.

### 5.8 Teerth gym and scientist shortcuts

Teerth remains **gym five**, associated with Petalburg's parking/cinema/pizza/
Kumon quest maps and the Leash Badge icon. Mauville's original gym exterior
and interior warp were restored; the old Mauville parking arch is retired.
Do not reintroduce that arch.

The bedroom scientist's current menu indices are:

| Index | Menu option | Effect |
| --- | --- | --- |
| 0 | PETALBURG CITY | Warp to Petalburg `(14,10)` |
| 1 | TEERTH'S CAR | Complete gym-testing prerequisites, heal, warp to parking `(23,15)` |
| 2 | NIHAAL STORY SCENE | Prepare/replay the Nihaal Gallery checkpoint |
| 3 | PETALBURG ENTRANCE | Warp to Route 102 `(0,8)`, facing left |
| 4 | Cancel | No warp |

**PETALBURG ENTRANCE** is on the route side: one step left enters the city at
`(29,18)`. It does not complete quests or reset the car-intro flag.

The direct Teerth shortcut intentionally sets his testing prerequisites and
trainer flags. Do not mistake that option for normal story progression.
The other teleport options must not inherit those prerequisite modifications.

Files: `data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc`,
`src/data/script_menu.h`, `docs/teerth-flags.md`.

### 5.9 Mega Electivire

Current custom form:

- `SPECIES_ELECTIVIRE_MEGA = 1575`.
- `ITEM_ELECTIVIRITE = 879`.
- Electric type; base Electivire retains Motor Drive. Mega Electivire now uses
  **Dreamer's Courage** (ability 320).
- Stats in HP / Atk / Def / SpA / SpD / Speed order:
  **75 / 167 / 100 / 85 / 85 / 128**, BST **640**.
- Standard held-stone Mega Evolution; reverts on fainting/battle end.
- No separate shiny artwork; same palette for normal/shiny Mega.
- Existing icon, footprint, learnset and follower art reused.

Later balance update: Elekid is **27/63/18/65/37/95** (BST 305);
Electabuzz is **40/58/32/95/85/105** (415); Electivire remains
**75/123/67/95/85/95** (540). Elekid uses the user-approved 18/19/18 rounding
for reductions to HP/Defense/Sp. Defense. Dreamer's Courage gives Mega
Electivire **1.5× Attack and Speed while actually asleep**, lets it use moves,
and loses those conditional bonuses on waking, cure, or ability suppression.
It does not add permanent stat stages or force sleep. See
`docs/mega-electivire.md` for details and new ability tests.

The scientist independently gives a **level-100 Electivire with Electivirite**,
Thunder Punch / Ice Punch / Earthquake / Drain Punch, and a Mega Ring if needed.
Its gift flag is separate from the old Mewtwo flag. Existing received Pokémon
and the secret-fridge Mewtwo are not replaced.

#### Current accepted sprite framing

- Native textures remain 64×64 indexed images, 15 opaque colors + transparent 0.
- Back: upper **56%** of the supplied reference, aspect-correct 62×30 texture
  area at `(1,18,63,48)`, rendered uniformly at **2×**.
- Back metadata: `MON_COORDS_SIZE(64,64)`, Y offset 0.
- Front: full body, approximately **1.25×** runtime scaling, not 2×.
- Front rendering shifts up **8 px** to keep feet on the opponent's circle.
- The user rejected a tiny back, a square-squished back, and the huge 2× front
  that stood below the normal circle. Do not revert to those approaches.

#### Current cleanup and Mega transition

- Lanczos downsampling from the supplied 2048×2048 references.
- Mild edge sharpening; no dithering.
- Binary alpha; detached one/two-pixel islands removed.
- Explicit dark/gold/orange/silver/white palette roles.
- The earlier all-warm palette and nearest-neighbor conversion were superseded.
- Renderer keys off **`BattleSpriteInfo.loadedSpecies`**, not logical species:
  the latter changes before normal-form tiles are replaced.
- An Electivire-specific Mega animation avoids `monbg` native-size copies.
- The old form does not expand prematurely; the Mega is revealed at its final
  rendered size rather than showing an intermediate small Mega.
- Frame-local affine matrices are composed without mutating live animation
  matrices. If all matrices are busy, standard rendering is the safe fallback.

Files:

```text
tools/lns/build_mega_electivire.py
graphics/pokemon/electivire/mega/{front.png,back.png,normal.pal}
docs/mega-electivire-assets.json
docs/mega-electivire.md
src/data/pokemon/species_info/gen_1_families.h
src/data/pokemon/form_change_tables.h
src/data/pokemon/form_species_tables.h
src/electivire_back_render.c
include/electivire_back_render.h
src/sprite.c
src/battle_gfx_sfx_util.c
src/battle_anim.c
include/battle.h
data/battle_anim_scripts.s
```

Original supplied `mega_elec_front.png` and `mega_elec_back.png` remain untouched
on the Desktop. Current source/output hashes are in the JSON manifest.
Earlier front/palette hashes from before cleanup are no longer current.

#### Front-sprite preview opponent

The **already-visible bedroom Tech Girl** is the primary preview route:

- Trainer ID **863**, same sprite and location.
- Main bedroom local ID **20**, `(7,6)`.
- Mirrored May bedroom local ID **18**, `(1,6)`.
- One level-100 Electivire holding Electivirite, only Celebrate.
- AI Mega Evolves on turn one.
- Repeatable battle; Tech Guy's team is untouched.

Additional preview trainers:

- Reclaimed unused trainer slot **853**, `TRAINER_ELECTIVIRE_TESTER`.
- Trainer capacity remains **864**; do not append beyond the allocation.
- Downstairs local ID **9**, `(7,6)`.
- Upstairs local ID **21**, `(6,3)`, beside the scientists.
- `src/electivire_tester.c` handles safe appended-template refresh.

Earlier newly added preview NPCs were not reliably found by the user. Do not
claim their old issue was fully diagnosed; the existing Tech Girl was changed
specifically to make previewing reliable.

## 6. IDs, flags and save-compatibility reservations

Use `include/constants/flags.h` and the owning tests as the source of truth.
The table below is a navigation aid, **not permission to allocate the next number**.

| Allocation | Owner |
| --- | --- |
| `0x031–0x03F` | Existing Saksham lab assignments; do not reuse |
| `0x040–0x04F` | Existing Sid/gym-two assignments; do not reuse |
| `0x27D` | New scientist Electivire gift |
| `0x27E` | Hide retired Oldale girl |
| `0x27F` | Gallery cast hide flag |
| `0x280–0x29F` | Reserved Teerth range |
| `0x280–0x29C` | Existing Teerth quest/reward/return flags |
| `0x29D` | Petalburg car intro done |
| `0x29E–0x29F` | Still reserved for Teerth, not general free flags |
| `0x2A0–0x2AB` | Surya appointment/recruitment/confrontation/rematch |
| `0x2AC–0x2AF` | Soccer legacy completion/ball visibility |
| `0x2B0–0x2B5` | Bookshelf/calendar gates, collection, intro |
| `0x2B6` | Hide Oldale footprints man |
| `0x2B7` | Nihaal's one-time final-room observation |
| `0x2B8` | Hide Petalburg gym-tour boy |
| `0x2B9 / 0x2BA / 0x2BB` | Gallery pending / done / checkpoint |
| `0x2BC` onward | Existing engine/event allocations; NOT automatically free |

Additional stable IDs:

| ID | Meaning |
| --- | --- |
| Item 877 | Appointment slip |
| Item 878 | Shared calendar |
| Item 879 | Electivirite |
| Species 1573 / 1574 | Icebeard / Glaciarr, pre-existing custom species |
| Species 1575 | Mega Electivire |
| Ability 320 | Dreamer's Courage; earlier ability IDs are unchanged |
| Trainer 853 | Reclaimed Electivire tester placeholder slot |
| Trainer 863 | Existing Tech Girl |

Current indoor Littleroot map group **1**:

```text
0 Brendan house 1F       1 Brendan house 2F
2 May house 1F           3 May house 2F
4 Birch lab
5 TeerthParking          6 TeerthCinema
7 TeerthPizza            8 TeerthKumon
9 TeerthProjector
10 SuryaCafe             11 SuryaMeditation
12 SuryaTryout           13 SuryaCalendar
14 RETIRED YARD SLOT — intercepted by save migration; do not reuse
```

Map-local IDs are local, not global:

- Oldale original actors 1–4 retained; Gallery Nihaal/operative/Dugtrio/JT are 5–8.
- Petalburg original actors 1–9 retained; car is 10.
- Use distinct `LOCALID_...` names and let map generation produce constants.
- Never use the player's or camera's special IDs as ordinary NPC IDs.

Append new specials to `data/specials.inc` rather than inserting at the start.
Keep script labels distinct from C function symbols: a prior shared-name
collision made the CPU execute script bytes as a native function.

## 7. Technical conventions and known failure modes

### Object lookup and battles

- Check actor lookup/allocation results before movement or camera commands.
- `TryGetObjectEventIdByLocalIdAndMap` reports failure with a true return.
- `ScriptMovement_StartObjectMovementScript` also returns true on failure.
- Movement buffers used asynchronously must remain alive until completion;
  do not pass a stack-local movement array to a running script.
- Coordinate-triggered trainer battles must explicitly bind the correct NPC.
- Avoid stale `VAR_LAST_TALKED`, removed actors, and local ID 0.
- Respect trainer capacity and the trainer-flag allocation.

### Field initialization and camera safety

- `ON_RESUME` / early transition may run before sprites are reconstructed.
- Set flags/arm initialization there; spawn actors on a verified live field frame.
- Refresh only the intended appended cached templates, not the whole NPC array.
- Check map group, map number and, where appropriate, layout before native work.
- Use safe normal warps for resets/recovery instead of moving live player and
  camera independently.
- Restore player camera follow before removing a camera target.
- Indoor study shadow exceptions must not become global graphics changes.

### Maps and graphics

- Preserve map/trainer/item/species IDs and local object ordering.
- Large sprites contain transparent margins: collision should cover the visible
  object, not blindly its entire canvas.
- Emerald graphics budgets include 512 primary + 512 secondary tiles and
  16-color palette banks. The existing tilesheet can be full-sized while having
  unused tiles; prove a tile is unreferenced before reusing it.
- Source map coordinates exclude the engine's `MAP_OFFSET` border.
- Binary map/tileset files cannot be safely merged as ordinary text.
- Coordinate shared-file edits with other agents; no delegation or parallel
  agents were requested for this handoff.

### Saves and repeatability

- Preserve earned flags, badges, inventory, Pokémon and unrelated state.
- Do not globally reset flags just to preview a scene.
- Use an in-game save, not an old emulator save state, for compatibility testing.
- Old Teerth-only flag IDs overlap main's lab/Sid IDs; automatic blanket flag
  migration would corrupt unrelated progress. Do not reintroduce old aliases.
- One-time scenes stay completed on old saves unless an explicit replay
  checkpoint is selected.

## 8. Source/asset navigation and regeneration

Normal ROM builds use generated assets already in the repository; original
Desktop reference files are not needed unless regenerating art.

Run only the builder relevant to the requested feature. Do not run every builder
blindly: generators own maps, collision, palettes, placements and reserved IDs.

| Feature | Builder / source |
| --- | --- |
| Café | `tools/lns/build_surya_cafe.py`, Desktop `cafe_assets` |
| Meditation | `tools/lns/build_meditation_room.py`, Desktop `med-room` |
| Soccer | `tools/lns/build_surya_tryout.py` |
| Study | `tools/lns/build_surya_calendar.py`, `render_surya_study.py` |
| Gallery town scene | `tools/lns/build_nihaal_gallery.py` |
| Closed Petalburg car entrance | `tools/lns/build_petalburg_intro.py` |
| Mega Electivire | `tools/lns/build_mega_electivire.py`, original Desktop Mega PNGs |
| Tech trainer graphics | `tools/lns/build_tech_trainers.py` |

Check each script's CLI/default source path before use. Preserve the original
supplied reference assets; edit generated copies, not the originals.

Current dialogue overview: `DIALOGUE.md`. Update it when changing authored
story dialogue, alongside the actual script and owning feature documentation.

Useful temp previews exist, but are not authoritative build inputs:

```text
C:\Users\supra\AppData\Local\Temp\opencode\preview_petalburg.py
C:\Users\supra\AppData\Local\Temp\opencode\petalburg-car-placement.png
C:\Users\supra\AppData\Local\Temp\opencode\electivire-after-cleanup.png
```

These are generated previews, not emulator captures. Some older preview scripts
reflect superseded prototypes; prefer the current source builder/manifest.

## 9. Tested build and regression workflow

### Step A — inspect and validate Windows source

PowerShell:

```powershell
Set-Location "C:\Users\supra\workspace\nihaal-pokemon-demo"
git status --short --branch
python -m unittest discover -s tools/lns -p "test_*.py"
python tools/lns/check_scripts.py
```

Current expected baseline: **133 Python tests**. Counts may increase as new
features add tests. `check_scripts.py --release` is a stricter release-only
placeholder check; do not confuse it with the normal demo check.

### Step B — sync changed/untracked source into the existing WSL build tree

```powershell
python "C:\Users\supra\AppData\Local\Temp\opencode\sync_teerth_integration.py"
```

The helper must run from the Windows repository root. It writes:

```text
C:\Users\supra\AppData\Local\Temp\opencode\teerth-integration-sources.tar
```

It includes modified tracked files and untracked files and checks for conflict
markers in common source formats.

**This is an overlay, not a complete repository backup.** It assumes a compatible
existing Linux build tree. It does not propagate deletions, and it does not
include unchanged tracked files. On a different machine, clone and check out
the published `integrate-teerth-main` branch to obtain the complete committed
source, then overlay any additional local edits if needed. A clone left on
`main` will not contain this PR's features until the PR is merged.
If deleting/renaming files, review stale WSL files explicitly; do not broadly
delete either tree.

### Step C — extract, build and run compiled tests

Use a new descriptive log stem for the next feature. Example PowerShell:

```powershell
wsl -e bash -lc 'tar -xf /mnt/c/Users/supra/AppData/Local/Temp/opencode/teerth-integration-sources.tar -C /root/nihaal-pokemon-demo-build && cd /root/nihaal-pokemon-demo-build && make -j8 > /root/next-feature-build.log 2>&1 && make check -j8 TESTS=LNS: > /root/next-feature-tests.log 2>&1'
```

Or, directly inside WSL:

```bash
tar -xf /mnt/c/Users/supra/AppData/Local/Temp/opencode/teerth-integration-sources.tar \
    -C /root/nihaal-pokemon-demo-build
cd /root/nihaal-pokemon-demo-build
make -j8 > /root/next-feature-build.log 2>&1
make check -j8 TESTS="LNS:" > /root/next-feature-tests.log 2>&1
```

In the separate-command version, stop if the build fails; do not test or deliver
a stale previous ROM. Inspect both exit codes and the final test summary.

Current baseline: **67 compiled `LNS:` tests**. They include real battle/form
behavior, forced Mega animations, gift delivery, map/planner data and special
linkage. They do not replace manual testing of the new gameplay.

The build can exceed a tool's timeout and continue in the background. Wait for
its completion notification; do not start another concurrent copy or poll
repeatedly. Do independent work while waiting.

### Step D — deliver without overwriting anything

The successful build is:

```text
/root/nihaal-pokemon-demo-build/pokeemerald.gba
```

Copy to a **new** descriptive filename in `Desktop\Late Night roms`.
Use exclusive creation (`open("xb")` in Python) or an equivalent no-overwrite
operation, and verify the copied bytes/hash. Never overwrite a loaded ROM
or existing save to make the new build appear current.

Then archive older unlocked ROM/save families:

```powershell
python "C:\Users\supra\AppData\Local\Temp\opencode\archive_old_roms_20261225.py" "NEW-ROM-NAME.gba"
```

The newest ROM must exist before using this helper. It groups matching
`ROM-stem.*` files, moves them transactionally, rolls back incomplete families
on a lock error, and uses a new archive subfolder if a destination collides.

At latest delivery, the previous `late-night-petalburg-teerth-intro.sav` was
locked and its ROM/save pair was left in place. Since then the latest
`late-night-petalburg-car-approach.sav` also exists. **Current lock status is
unknown**; inspect safely and let the helper handle locks.

Never force-close the emulator or discard a locked save. If carrying progress
to a new ROM name, arrange a non-overwriting save copy with the user; preserve
the original. The emulator may retain an old ROM in memory until explicitly
opened/reloaded by the user.

## 10. Tests and documentation by subsystem

| Subsystem | Python checks | Compiled checks |
| --- | --- | --- |
| Surya quest | `test_surya_quest.py` | `lns_surya_quest.c` |
| Café / meditation | `test_surya_cafe.py`, `test_meditation_room.py` | relevant quest/data checks |
| Soccer | `test_surya_tryout.py` | `lns_surya_tryout.c` |
| Calendar | `test_surya_calendar.py` | `lns_surya_calendar.c` |
| Gallery | `test_nihaal_gallery_scenic.py` | `lns_nihaal_gallery.c` |
| Roadblocks | `test_oldale_exit.py`, `test_petalburg_exit.py` | `lns_oldale_exit.c`, `lns_petalburg_exit.c` |
| Petalburg staging | `test_petalburg_intro.py`, `test_teerth_entrances.py` | `lns_petalburg_intro.c` |
| Flag allocations | `test_teerth_flags.py`, `check_scripts.py` | `lns_merge_ids.c` |
| Mega/gift/starters | `test_mega_electivire.py` | `lns_electivire.c`, `lns_electivire_back_render.c` |
| Preview trainers | `test_electivire_tester.py`, `test_tech_girl_electivire.py` | `lns_electivire_tester.c` |
| Tech trainer art | `test_tech_trainers.py` | `lns_tech_trainers.c` |

Python files are under `tools/lns/`; compiled test files are under `test/lns/`.
Keep tests meaningful when requirements intentionally change: update stale
expectations, but do not weaken unrelated save/ID/collision regressions.

## 11. Suggested manual acceptance checks for future work

These are recommended checks, **not claims that they have already been played**:

1. Open the exact newly named ROM, not a previously loaded copy.
2. Verify new-game opening and all three starter choices if touching that area.
3. Check a compatible in-game save, especially if adding map actors or flags.
4. For Petalburg: use PETALBURG ENTRANCE, step left, approach the car from
   multiple directions, confirm the automatic walk completes before dialogue.
5. Confirm car interaction works, neither entrance opens, the right barrier
   is visible, and ordinary town movement still works.
6. Remember the one-time intro remains completed on saves that already saw it;
   use a pre-intro save or a user-authorized targeted replay mechanism.
7. Check the scientist's gym-debug shortcut and safe return if editing warps.
8. If touching battle graphics, Mega Evolve both player and Tech Girl's
   Electivire, check normal-to-Mega transition, platform alignment, substitutes,
   and that other species remain unaffected.
9. If touching shared overworld movement, revisit the study's FOLLOW/WAIT,
   running corners, backtracking, crate pushes, resets and re-entry.
10. Report which checks were actually performed and any remaining uncertainty.

## 12. Copy-paste briefing for the next agent

> Work in `C:\Users\supra\workspace\nihaal-pokemon-demo` and read
> `docs/AGENT-HANDOFF-2026-12-27.md` before editing. The branch is
> `integrate-teerth-main`. All inventoried game work is committed and pushed as
> `9ac0aa1c558ae4f1253d1b355514a774a8e26e4d`; the branch also contains this
> documentation update. PR #16 is open into `main`:
> https://github.com/Supra16/Late_Night_Soul/pull/16 .
> A fresh clone can obtain the game by checking out the integration branch.
> Inspect the actual HEAD/status and preserve any later edits. Latest ROM is
> `Desktop\Late Night roms\late-night-petalburg-car-approach.gba`; the baseline
> is 133 Python checks and 67 compiled LNS tests. Petalburg's car now blocks
> the left entrance, a striped gate blocks the right, and the player
> automatically approaches before the one-time conversation. Neither side
> unlocks afterward. Do not reuse retired map slot `(1,14)`, renumber existing
> IDs, reset saves, or undo other quests. Ask for/use the user's next feature
> scope. Build in `/root/nihaal-pokemon-demo-build` after syncing Windows source,
> deliver uniquely named ROMs, preserve locked saves, and do not push/merge or
> install packages without authorization.
