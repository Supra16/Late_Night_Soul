# Teerth integration decisions

Integration branch: `integrate-teerth-main`. The pre-merge gym checkpoint is
`0d5b613ffe`; main being integrated is `b88f90bbe7`.

- Preserve main's flag assignments. Teerth uses `0x280–0x29B`; see
  [teerth-flags.md](teerth-flags.md) for allocation and save compatibility.
- Preserve `ITEM_BINOCULARS = 874` and `ITEM_ICEBEARDITE = 875`.
  Assign `ITEM_TEERTH_CAR_KEYS = 876`.
- Preserve main's overworld graphics enum order and append Teerth's seven
  graphics. Preserve main's trainer portraits and append the combined
  Teerth/partner portrait. Keep both branches' graphics and lookup entries.
- Preserve main's overworld palette tags, including Yart at `0x1139`.
  Assign Teerth car, leader, partner, and brown driving car to
  `0x1147–0x114A`, respectively.
- Keep main's custom trainer classes and append Coach.
- Keep the four active Teerth faint-dialogue strings and Peg's limp string.
  Remove the unused faint-3 ID; do not restore its removed dialogue.
  Keep main's Nihaal battle-hook implementation, without the obsolete,
  unreferenced Nihaal ankles string.
- Preserve main's layout order, including Saksham Lab Prototype, then append
  all five Teerth layouts. Regenerate map/layout/trainer outputs during build.
- Keep both Sid's Mega Evolution slide and Teerth's opening battle slide.
  Keep both the named-wild-Pokemon helper and Mewtwo gift move helper.
- Mauville's map edits do not overlap. Combine Teerth's 106 changed cells
  with main's 40 changed cells. Keep Teerth's existing metatiles and append
  main's new storefront metatiles `0x3FE–0x3FF`.
- Preserve main's General graphics and Mauville palette 12 for storefronts.
  One arch character formerly used the old palette 12: move its colors to
  unused indices 1, 7, and 8 of Mauville palette 8, and remap that character.
  Those indices are unused by every other palette-8 tile and by all Mauville
  flower animation frames. This preserves its RGB555 colors and transparency.

No save files are rewritten. Pre-merge Teerth-only saves are not automatically
compatible: their car-key ID now means Binoculars, their flags overlap main's
quests, and their sprite IDs differ. Keep the original saves and review any
migration separately on copies.
