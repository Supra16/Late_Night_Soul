# Starters and Mega Electivire

The lab choices are now **Cubchoo / Elekid / Trapinch**, still received at
level 10 through the existing preview/confirmation flow. The Route 103 rival
uses the updated trio as well. Existing Pokémon are not replaced or edited.
Older Grubbin/Sandile saves remain recognized by the starter-recovery helper;
the new level-100 scientist gift is excluded from that recovery.

## Custom Mega

- Species: `SPECIES_ELECTIVIRE_MEGA = 1575`, appended after Icebeard (1573)
  and Glaciarr (1574). Existing actual species IDs are unchanged.
- Stone: `ITEM_ELECTIVIRITE = 879`, appended after the existing custom items.
- Type: Electric. Base Electivire retains Motor Drive (and its existing hidden
  ability). Mega Electivire now has **Dreamer's Courage**.
- HP / Attack / Defense / Sp. Atk / Sp. Def / Speed:
  **75 / 167 / 100 / 85 / 85 / 128**, BST **640**, a +100 total over
  Electivire with unchanged HP.
- The ordinary held-stone Mega Evolution path is used. The form reverts to
  Electivire upon fainting or battle end; it is not a permanent evolution.
- Existing icon, footprint and follower art are reused.
- Evolutions: **Elekid** evolves into Electabuzz at **Lv. 16** and
  **Electabuzz** evolves into Electivire at **Lv. 36**, both with no other
  conditions. Electivire learns **Rest** as an evolution move
  (`LEVEL_UP_MOVE(0, MOVE_REST)` in `gen_9.h`).
- Scientist gift: level-100 Electivire holding Electivirite with
  **Thunder Punch / Ice Punch / Earthquake / Rest**.

### Electivire-line balance and Dreamer's Courage

Stats in HP / Attack / Defense / Sp. Atk / Sp. Def / Speed order:

| Species | Stats | BST |
| --- | --- | --- |
| Elekid | 27 / 63 / 18 / 65 / 37 / 95 | 305 |
| Electabuzz | 40 / 58 / 32 / 95 / 85 / 105 | 415 |
| Electivire | 75 / 123 / 67 / 95 / 85 / 95 | 540 |
| Mega Electivire | 75 / 167 / 100 / 85 / 85 / 128 | 640 |

Electivire was already 540, so its base stats were not increased. Electabuzz's
three lowest stats (HP/Attack/Defense) each lose 25. Elekid requires removing
55 points, which cannot be split into three equal integers; the user approved
HP -18, Defense -19, Sp. Defense -18. Mega gains Attack +34, Defense +33 and
Speed +33, then transfers 10 Sp. Attack to Attack, for a net Attack +44.

`ABILITY_DREAMERS_COURAGE = 320` is appended after existing ability 319.
All three Mega ability slots use it; earlier forms retain their abilities.
The full 17-character name is supported by `ABILITY_NAME_LENGTH = 17`.

While **actually asleep**, Dreamer's Courage applies **1.5× Attack and Speed**
and allows ordinary moves. These are conditional calculation modifiers, not
stat-stage changes. Sleep counts down normally and waking/cures remove the
bonuses immediately. Rest can activate it, but the ability does not put the
Pokémon to sleep itself or make it permanently asleep. Special Attack is not
boosted. Sleep Talk/Snore keep their own normal restrictions and behavior.
Multi-hit attacks and ongoing multi-turn moves remain usable while asleep.

Effective ability checks respect suppression (including Neutralizing Gas);
suppression removes both bonuses and restores normal sleep prevention.
Other status conditions do not activate the ability. The AI recognizes usable
normal moves while the ability is active. No move immunity, guaranteed hit,
priority bonus, immunity to flinching, or other status protection is granted.

Relevant runtime files: `src/battle_main.c`, `src/battle_util.c`,
`src/battle_move_resolution.c`, `src/battle_ai_util.c`, and
`src/data/abilities.h`. Tests live in `test/lns/lns_dreamers_courage.c` and
`tools/lns/test_dreamers_courage.py`. Existing stored Elekid/Electabuzz stats
use normal game stat-recalculation events; no save data or party members are
rewritten by this balance change.

This balance update is built separately in
`/root/nihaal-dreamers-courage-build`, using published checkpoint `2e476bd291`
plus only its 13 source/test/documentation files. Concurrent monitor-room work
in the Windows workspace/shared build tree is preserved and is not part of
this feature ROM. The dedicated snapshot helper is
`C:\Users\supra\AppData\Local\Temp\opencode\sync_dreamers_courage.py`;
do not broadly resync or delete another feature's build files to resolve a
temporary mismatch. Logs use `/root/dreamers-courage-isolated-*.log`.

The user-provided `mega_elec_front.png` and `mega_elec_back.png` remain
untouched in `Desktop/Pokemon Late Night Soul`. Their hashes are recorded in
`mega-electivire-assets.json`. `tools/lns/build_mega_electivire.py` removes
the warm-gray background and converts copies to 64×64 indexed native battle
sprites with one shared 16-entry palette and transparent index 0. This
necessarily reduces detail from the large source images.

The Mega back uses only the upper 56% of the supplied artwork. Its original
aspect ratio is retained: a 62×30 upper body sits in a 64×64 native texture.
During battle, the Mega Electivire back is rendered at a
uniform 2× scale, producing a **124×60** back view instead of squeezing the wide
body into a square. Both sides remain visible and its apparent height stays
close to the previous 62-pixel version. The shifted texture placement retains
the same battle baseline. The full-body front uses a modest **1.25×** scale
(approximately **79×70**), preserving its natural proportions. Its render
origin shifts up 8 pixels to compensate for enlargement beneath the center,
keeping its feet on the normal opponent circle within one pixel of rounding.
The previous oversized 2× front and downward offset are removed.
The cleanup pass retains this framing, scale and placement.

### Reference cleanup

Both generated textures now use area-aware Lanczos reduction rather than
nearest-neighbor sampling from the 2048-pixel reference. Mild post-reduction
sharpening keeps edges readable without dithering; alpha is binary and only
detached one/two-pixel islands are removed. Connected one-pixel spikes and
highlights are retained.

The shared native palette now deliberately reserves dark outline, gold/orange,
silver-gray and white roles. The earlier unconstrained color reduction assigned
all 15 opaque colors to warm shades, muddying metal, claws, teeth and studs.
The original reference files are unchanged; new generated output hashes and
conversion settings are recorded in `mega-electivire-assets.json`.
The hardware still uses a 64×64, 15-opaque-color texture per view, so the full
detail of the large reference cannot be reproduced at native battle resolution.

The renderer uses a double-size affine OAM bounding box and a frame-local,
otherwise unused matrix. It composes the scale with current animation
rotation/flips without changing live sprites or animation matrices. The
substitutes, other species, field sprites and menus are unaffected.
If every affine matrix is occupied, that frame falls back to
the standard renderer rather than overwriting another effect's matrix.

Rendering keys off `BattleSpriteInfo.loadedSpecies`, not the logical battle
species: the latter changes before the normal-form artwork is replaced.
The Electivire-specific Mega animation retains the particles, flash and
symbol but avoids `monbg` and its native-size background copy. A hidden tile
swap reveals the Mega directly at its final size, with no enlarged normal
form or temporary small Mega. Other species retain the standard animation.

There is one valid front frame (no reference to a missing second frame).
No separate shiny artwork was supplied, so the Mega form uses the same battle
palette for normal/shiny rather than inventing another design.

## Scientist

The teleport scientist gives:

- Level-100 **Electivire**, holding **Electivirite**.
- Thunder Punch, Ice Punch, Earthquake and Drain Punch.
- A **Mega Ring** if the player does not already have one.

`FLAG_LNS_ELECTIVIRE_GIFT_RECEIVED` uses previously unused `0x27D`. It is
separate from the old Mewtwo gift marker, so existing saves can collect the
new gift once without losing their old Pokémon. The marker is only set after
successful party/PC delivery. Mega Ring bag space is checked before delivery.
A full party sends Electivire to the PC with its held stone intact; fully
unavailable storage leaves the gift unclaimed. The scientist's teleport menu
and the separate secret-fridge Mewtwo are unchanged.

## Home front-sprite preview trainer

The **existing Tech Girl in the bedroom where the player spawns** now also
has exactly one Pokémon: level-100 Electivire holding Electivirite, with only
Celebrate. Her existing sprite/position and trainer ID 863 are unchanged.
The same update applies to the mirrored bedroom. Her AI Mega Evolves on turn
one, and her original interaction now explicitly binds local ID 20 or 18
as appropriate, with repeated battles enabled. The Tech Guy's team is untouched.
This is the primary preview route: no new NPC needs to be found.

A repeatable trainer downstairs in the starting house at `(7,6)` uses a single
level-100 Electivire holding Electivirite. Its AI Mega Evolves on turn one;
its only move is Celebrate, so this is an inspection battle rather than a
story challenge. The player must confirm and have a usable non-egg Pokémon.
No items or story/gym flags are awarded or reset.

Trainer slot 853 was an unused Brendan placeholder, so it is reclaimed as
`TRAINER_ELECTIVIRE_TESTER` without growing the already full 864-slot trainer
flag allocation. Its NPC is appended as local ID 9; existing house actors and
warps retain their IDs. Battle binding explicitly uses that object ID, and
force-repeat is enabled. A one-shot live-field check copies only appended
template slot 9 for older saves; resume itself allocates no sprites.

For easy access, a second copy now stands **upstairs beside the scientists at
`(6,3)`**, just below-left of the stairs. This is appended local ID 21, with
an explicitly bound bedroom battle entry. It shares trainer slot 853 and
the same repeatable battle. Only the appended bedroom template is refreshed
for old saves, on a live field frame; existing scientists, tech trainers and
room events remain unchanged.

## Verification

Source/asset regressions verify the new choices, legacy recognition, stable
IDs, gift guards, front/back palette compatibility, frame bounds and original
source hashes. Engine tests cover the real gift helper for party and PC,
held item/moves/level, the Mega form-change and reversion paths, stat budget,
starter recovery, and a battle that actually performs Mega Evolution.
The rendering battle runs both sides' real Mega animations (including in
headless tests), verifies both large views and checks that logical form
changes cannot enlarge the still-loaded normal artwork.

These checks do not constitute manual emulator playtesting.
