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
- Type: Electric. Ability: Motor Drive. Both deliberately retain the base
  Pokémon's identity rather than introducing unspecified typing/abilities.
- HP / Attack / Defense / Sp. Atk / Sp. Def / Speed:
  **75 / 153 / 87 / 115 / 105 / 105**, a standard +100 total over Electivire
  with unchanged HP.
- The ordinary held-stone Mega Evolution path is used. The form reverts to
  Electivire upon fainting or battle end; it is not a permanent evolution.
- Existing moves/learnsets, icon, footprint and follower art are reused.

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
