# Rotom Saksham: SAKSHAM's final PokAcmon

## Scope

SAKSHAM's gym-4 lab battle (`TRAINER_FLANNERY_1`, `data/maps/SakshamLabProto`)
now ends with his signature PokAcmon, **ROTOM SAKSHAM**, and the post-battle
scene tells the rest of his story:

- ROTOM SAKSHAM is a standalone custom species (`SPECIES_ROTOM_SAKSHAM = 1576`)
  built from the user's art `rotom_saksham.webp`.
- It is the sixth and final member of SAKSHAM's party, and SAKSHAM now fields
  his whole six-mon team in the lab instead of only his first PokAcmon.
- When he sends it out he says: "This is my masterpiece! Now I can finally
  automate my entire life with AI."
- After losing he admits AI optimally trained and maximized his team, begs to
  know the player's agents/setup, hears that there is no setup and that the
  player's bond with their PokAcmon gave them strength to reach their goals,
  admits he overestimated AI and that there is no substitute for human
  connections, cancels the Claude Max subscription behind every agent in town,
  and reveals that the Gallery approached him too: he refused a $100 bribe
  from an admin named SAI, who mentioned a group benefactor.

Dialogue is tracked in `DIALOGUE.md` under **"Saksham's lab (prototype)" ->
"SAKSHAM"**. This feature does not commit, reset saves, or overwrite existing
ROMs.

## Species and assets

| Item | Value |
| --- | --- |
| Species ID | `SPECIES_ROTOM_SAKSHAM = 1576` (`include/constants/species.h`, before `SPECIES_CUSTOM_END`) |
| Info entry | `src/data/pokemon/species_info/gen_4_families.h`, inside `#if P_FAMILY_ROTOM`, after `SPECIES_ROTOM_MOW` |
| Type / Ability | Electric/Ghost, Levitate |
| Base stats | 50 HP / 65 Atk / 107 Def / 86 Spe / 105 SpA / 107 SpD (Rotom appliance spread) |
| Name / category | `RotomSaksham` / `Plasma`, National Dex `ROTOM`, cry `CRY_ROTOM` |
| Learnsets | Reuses `sRotomLevelUpLearnset` / `sRotomTeachableLearnset` |
| Form tables | None: standalone species, so it never changes form in battle or saves |
| Graphics | `src/data/graphics/pokemon.h`: `gMonFrontPic_RotomSaksham`, `gMonBackPic_RotomSaksham`, `gMonPalette_RotomSaksham`, `gMonIcon_RotomSaksham` |
| Follower | Reuses Rotom's overworld pic table and palettes |

### Source art and build pipeline

User source (not modified): `C:\Users\supra\Desktop\Pokemon Late Night Soul\rotom_saksham.webp`
(1024x1024 RGBA WEBP, SHA-256 `dce04cbc26fc27cc2919c884aa2b21fa024a9e7a295adcb78274ced10fe2055e`).

`python tools/lns/build_rotom_saksham.py` regenerates every output from that
source and rewrites the manifest `docs/rotom-saksham-assets.json`:

| Output in `graphics/pokemon/rotom/saksham/` | Format | Notes |
| --- | --- | --- |
| `anim_front.png` | 64x128 indexed PNG, 16-color palette, index 0 transparent | Two stacked 64x64 idle frames; frame 1 is frame 0 shifted up 1 px (hover bob). Opaque bbox `(5,1)-(58,63)` |
| `back.png` | 64x64 indexed PNG, same shared palette | Back view derived from the same art: the face is replaced with helmet texture reflected across the dome, with a dark outline ring; cyan arms and plume stay intact |
| `normal.pal` | JASC-PAL, 16 entries | Shared front/back palette; index 0 transparent; every channel is a GBA 5-bit value |
| `icon.png` | 32x64 indexed PNG | Two 32x32 frames (frame 1 shifted up 1 px) for shared icon palette 0 (`graphics/pokemon/icon_palettes/pal0.pal`), `.iconPalIndex = 0` |

Conversion: Lanczos downscale from the opaque source crop `(153,77)-(883,934)`,
mild unsharp mask (radius 0.6, 90%, threshold 2), alpha threshold 112, nearest
color in a role-based 15-color palette plus transparent, no dithering, fitted to
62 px tall (53x62). The manifest records the source hash, palette, framing and
the SHA-256 of every output.

## Trainer and lab shortcut

`src/data/trainers.party`, `=== TRAINER_FLANNERY_1 ===`:

| Slot | PokAcmon | Level | Notes |
| --- | --- | --- | --- |
| 1 | Klefki | 28 | unchanged |
| 2 | Beheeyem | 29 | unchanged |
| 3 | Dachsbun | 29 | unchanged |
| 4 | Bisharp | 30 | unchanged |
| 5 | Dusknoir | 30 | unchanged |
| 6 | Rotom Saksham @ Sitrus Berry | 33 | replaces Bouffalant; IVs 30 across; Thunderbolt / Shadow Ball / Will O Wisp / Hex |

`LNS_TryShortenTestParty` in `src/lns_trainer_custom.c` still zeroes every slot
after the first for trainers in `MAP_SAKSHAM_LAB_PROTO`, so every other lab
battle stays a quick test, but `TRAINER_FLANNERY_1` is excluded: SAKSHAM sends
out all six, and ROTOM SAKSHAM is always the last one. The shortcut for SID's
Gym Tester team is untouched.

## Battle send-out line

- String: `STRINGID_SAKSHAM_ROTOM_SENDOUT` in
  `include/constants/battle_string_ids.h` (before `STRINGID_COUNT`) and
  `src/battle_message.c`:

  `SAKSHAM: This is my masterpiece!\pNow I can finally automate my entire\nlife with AI.`

- Script: `BattleScript_SakshamRotomSendOut` in `data/battle_scripts_1.s`
  (`printstring STRINGID_SAKSHAM_ROTOM_SENDOUT`, `waitmessage B_WAIT_TIME_LONG`,
  `return`).
- Switch-in hook: `src/battle_switch_in.c`, new first event block
  `FIRST_EVENT_BLOCK_SAKSHAM_ROTOM` (`include/constants/battle_switch_in.h`),
  evaluated before `FIRST_EVENT_BLOCK_NIHAAL_GYM`. It fires only when the
  switching-in battler is SAKSHAM's (`TRAINER_FLANNERY_1`) and its species is
  `SPECIES_ROTOM_SAKSHAM` (`LNS_IsSakshamRotomSendOut` in
  `src/lns_trainer_custom.c`, declared in `include/lns_trainer_custom.h`).
  `gBattleStruct->sakshamRotomSendOutShown` (`include/battle.h`, zeroed with
  each battle) makes the line play once per battle.

## Post-battle scene

`SakshamLabProto_EventScript_SakshamDefeated` plays five msgboxes in order and
then falls through to the unchanged prototype-end flow:

1. `SakshamLabProto_Text_SakshamAfter` - it shouldn't be possible; AI optimally
   trained and maximized his whole team; asks what agents and setup the player
   runs; begs to be told.
2. `SakshamLabProto_Text_SakshamPlayerBond` - `{PLAYER}`: no setup, no agents,
   no prompts; just the player and their PokAcmon; their bond gave them the
   strength to reach their goals.
3. `SakshamLabProto_Text_SakshamAI` - maybe he overestimated AI; there is no
   substitute for human connections.
4. `SakshamLabProto_Text_SakshamClaudeMax` - every agent in town runs on his
   Claude Max subscription; he is cancelling it today.
5. `SakshamLabProto_Text_SakshamGallery` - the Gallery approached him too; he
   refused a 100-dollar bribe; the admin was named SAI, who mentioned a group
   benefactor.

`SakshamLabProto_EventScript_ProtoOver` remains the shared end point: the
prototype-end message, "Warp back to your bedroom?" YES/NO prompt, warp to
`MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F` (7, 2), and the stay-here branch are
all preserved. The intro, defeat line ("Checkmate... for me."), and every
other lab room, trainer, tile, bottle, robot and door script are untouched.

## Preserved behavior

- Other lab trainers still send out only their first PokAcmon
  (`LNS_TryShortenTestParty`), and ALYSSA/NICOLE infighting is unchanged.
- The `FIRST_EVENT_BLOCK_NIHAAL_GYM` switch-in hook is unchanged and now runs
  one block later in the same loop.
- Rotom's vanilla species and appliance forms are unchanged; ROTOM SAKSHAM is a
  new ID appended after all existing custom species.
- The prototype-end prompt, warp and stay-here branches are unchanged.
- No save, ROM, flag, variable, item or unrelated quest was modified.

## Files

- `include/constants/species.h` - `SPECIES_ROTOM_SAKSHAM = 1576`
- `src/data/pokemon/species_info/gen_4_families.h` - species entry
- `src/data/graphics/pokemon.h` - asset declarations
- `graphics/pokemon/rotom/saksham/{anim_front.png,back.png,icon.png,normal.pal}`
- `tools/lns/build_rotom_saksham.py`, `docs/rotom-saksham-assets.json`
- `src/data/trainers.party` - `TRAINER_FLANNERY_1` final slot
- `src/lns_trainer_custom.c`, `include/lns_trainer_custom.h` - party-shortcut
  exclusion and `LNS_IsSakshamRotomSendOut`
- `include/constants/battle_switch_in.h`, `include/battle.h`,
  `src/battle_switch_in.c` - switch-in hook and once-per-battle flag
- `include/constants/battle_string_ids.h`, `src/battle_message.c`,
  `data/battle_scripts_1.s` - send-out string and script
- `data/maps/SakshamLabProto/scripts.inc` - post-battle scene
- `DIALOGUE.md`, `docs/rotom-saksham.md` - dialogue record and this document
- `tools/lns/test_rotom_saksham.py`, `test/lns/lns_rotom_saksham.c` - tests

## Verification

Pending build, test and delivery results (filled in below after running).

- No manual emulator playtesting was performed for this delivery.
