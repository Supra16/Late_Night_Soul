# Lavaridge Town: SAKSHAM's automated hot springs

## Scope

Lavaridge Town is the neon synth district belonging to SAKSHAM. This feature
replaces the inherited Emerald dialogue of the people reachable in Lavaridge
Town and its buildings so that:

- every **human** NPC cheerfully praises SAKSHAM as a hero for automating
  essential parts of their life (family calls, health, training, chores, work);
- the **robots** in town speak like generic, overly eager AI assistants trying
  to please whoever is talking to them.

Only script/dialogue text changed. No map JSON, layout, tileset, sprite, flag,
variable, item, species or trainer allocation changed. The five town robots
already used `OBJ_EVENT_GFX_LAB_ROBOT` / `OBJ_EVENT_GFX_LAB_ROBOT_2` and the
two hot-spring grandmothers already used `OBJ_EVENT_GFX_HOT_SPRINGS_OLD_WOMAN`;
that split is preserved and is now reflected in the dialogue.

The dialogue itself is tracked in `DIALOGUE.md` under
**"Lavaridge Town: SAKSHAM's automated hot springs"**.

## Cast and script mapping

| Map | Slot (1-based) | Sprite | Script | Text label(s) | Voice |
| --- | --- | --- | --- | --- | --- |
| `LavaridgeTown` | 1 | `LAB_ROBOT` | `LavaridgeTown_EventScript_ExpertF` | `LavaridgeTown_Text_RobotGreeter` | visitor-services AI |
| `LavaridgeTown` | 2 | `LAB_ROBOT_2` | `LavaridgeTown_EventScript_ExpertM` | `LavaridgeTown_Text_RobotSprings` | hot-springs optimization AI |
| `LavaridgeTown` | 3 | `LAB_ROBOT` | `LavaridgeTown_EventScript_OldMan` | `LavaridgeTown_Text_RobotSandBath` | sand-bath AI |
| `LavaridgeTown` | 4 | `LAB_ROBOT_2` | `LavaridgeTown_EventScript_Twin` | `LavaridgeTown_Text_RobotLifestyle` | lifestyle AI |
| `LavaridgeTown` | 5 | `HOT_SPRINGS_OLD_WOMAN` | `LavaridgeTown_EventScript_HotSpringsOldWoman1` | `LavaridgeTown_Text_GrandmaGrandsonAgent` | human grandmother: grandson agent |
| `LavaridgeTown` | 6 | `HOT_SPRINGS_OLD_WOMAN` | `LavaridgeTown_EventScript_HotSpringsOldWoman2` | `LavaridgeTown_Text_GrandmaHealthAgent` | human grandmother: health/finance agent |
| `LavaridgeTown` | 7 | `VAR_3` rival bike | untouched | — | hidden rival ride-out |
| `LavaridgeTown` | 8 | `VAR_0` rival | untouched | — | hidden rival |
| `LavaridgeTown` | 9 | `LAB_ROBOT` | `LavaridgeTown_EventScript_EggWoman` | `LavaridgeTown_Text_EggBot*` | egg-delivery AI (still gives WYNAUT egg) |
| `LavaridgeTown_House` | 1 | `OLD_MAN` | `LavaridgeTown_House_EventScript_OldMan` | `LavaridgeTown_House_Text_TvAndTrainingBot` | human: training bot so he can watch TV |
| `LavaridgeTown_House` | 2 | `ZIGZAGOON_2` | `LavaridgeTown_House_EventScript_Zigzagoon` | unchanged | Pokémon |
| `LavaridgeTown_House` | 3 | `NINJA_BOY` | `LavaridgeTown_House_EventScript_MimicTutor` | vanilla MIMIC prompts + `LavaridgeTown_House_Text_MimicTutorPraise` | human: MIMIC tutor |
| `LavaridgeTown_HerbShop` | 1 | `WOMAN_2` | `LavaridgeTown_HerbShop_EventScript_Clerk` | `LavaridgeTown_HerbShop_Text_WelcomeToHerbShop` | human clerk |
| `LavaridgeTown_HerbShop` | 2 | `OLD_MAN` | `LavaridgeTown_HerbShop_EventScript_OldMan` | `LavaridgeTown_HerbShop_Text_YouveComeToLookAtHerbalMedicine`, `..._ExplainCharcoal` | human: CHARCOAL gift |
| `LavaridgeTown_HerbShop` | 3 | `EXPERT_M` | `LavaridgeTown_HerbShop_EventScript_ExpertM` | `LavaridgeTown_HerbShop_Text_HerbalMedicineWorksButMonWillDislike` | human: praises SAKSHAM's research agent |
| `LavaridgeTown_Mart` | 1 | `MART_EMPLOYEE` | `LavaridgeTown_Mart_EventScript_Clerk` | `LavaridgeTown_Mart_Text_ClerkPraise` + shared Potion King texts | human clerk |
| `LavaridgeTown_Mart` | 2 | `EXPERT_M` | `LavaridgeTown_Mart_EventScript_ExpertM` | `LavaridgeTown_Mart_Text_XSpeedFirstStrike` | human: shopping/battling bot |
| `LavaridgeTown_Mart` | 3 | `OLD_WOMAN` | `LavaridgeTown_Mart_EventScript_OldWoman` | `LavaridgeTown_Mart_Text_LocalSpecialtyOnMtChimney` | human: delivery drone |
| `LavaridgeTown_PokemonCenter_1F` | 1 | `NURSE` | `LavaridgeTown_PokemonCenter_1F_EventScript_Nurse` | `LavaridgeTown_PokemonCenter_1F_Text_NursePraise` + shared nurse prompt | human nurse |
| `LavaridgeTown_PokemonCenter_1F` | 2 | `YOUNGSTER` | `LavaridgeTown_PokemonCenter_1F_EventScript_Youngster` | `LavaridgeTown_PokemonCenter_1F_Text_HotSpringCanInvigorate` | human: overnight leveling bot |
| `LavaridgeTown_PokemonCenter_1F` | 3 | `WOMAN_3` | `LavaridgeTown_PokemonCenter_1F_EventScript_Woman` | `LavaridgeTown_PokemonCenter_1F_Text_TrainersPokemonSpendTimeTogether` | human: move/EV agent |
| `LavaridgeTown_PokemonCenter_1F` | 4 | `GENTLEMAN` | `LavaridgeTown_PokemonCenter_1F_EventScript_Gentleman` | `LavaridgeTown_PokemonCenter_1F_Text_TrainersShouldRestToo` | human: everything agent |

The town signs also changed: `LavaridgeTown_Text_TownSign` and
`LavaridgeTown_Text_GymSign` (the gym sign now lists LEADER: SAKSHAM). The Herb
Shop sign is unchanged.

The MIMIC tutor's greeting was inserted directly into
`LavaridgeTown_House_EventScript_MimicTutor` in `data/scripts/move_tutors.inc`
before the existing `move_tutor` macro; his text label lives in the house map's
`scripts.inc`. His vanilla teach/decline/taught prompts are untouched.

## Deliberately untouched shared / story elements

- `LavaridgeTown_Gym_1F` and `LavaridgeTown_Gym_B1F` map scripts (the town's
  gym door warps to `SakshamLabProto`; that lab's own dialogue is unchanged).
- May/Brendan Go-Goggles scene and the hidden rival objects in `LavaridgeTown`.
- Global text in `data/event_scripts.s` (Potion King welcome/thanks,
  WAWA Pokémon Center sign, standard nurse prompts) so other towns and marts
  are unaffected.
- `LavaridgeTown_PokemonCenter_2F` attendants and Mystery Gift man (shared
  facility scripts, not Lavaridge residents).
- All objects, coordinates, movement types, warps, triggers and flags.

## Preserved gameplay paths

- **WYNAUT egg** (`LavaridgeTown_EventScript_EggWoman`): `FLAG_RECEIVED_LAVARIDGE_EGG`
  gate, YES/NO offer, full-party check, `setflag`, item fanfare, `giveegg
  SPECIES_WYNAUT` and all release branches.
- **CHARCOAL gift** (`LavaridgeTown_HerbShop_EventScript_OldMan`):
  `FLAG_RECEIVED_CHARCOAL`, `giveitem ITEM_CHARCOAL`, bag-full branch, and the
  post-gift explanation.
- **Herb Shop**: the same `pokemart` list.
- **Mart**: the same Potion King texts and `pokemart` list, with the clerk's
  praise line shown before the shared welcome.
- **Pokémon Center**: the nurse shows her praise line, then calls
  `Common_EventScript_PkmnCenterNurse` as before.
- **MIMIC tutor**: one extra `msgbox` before the same `move_tutor MOVE_MIMIC`
  call and `FLAG_MOVE_TUTOR_TAUGHT_MIMIC`.
- **House ZIGZAGOON**: untouched.

## Verification

- `python tools/lns/check_scripts.py`
- `python -m unittest tools/lns/test_lavaridge_dialogue.py` (or the full
  `python -m unittest discover -s tools/lns -p "test_*.py"`)
- The test verifies object slots/sprites, human praise content, robot AI voice,
  every interactive NPC in the five maps being routed to new text, preserved
  service paths, GBA text-box line limits (max 36 characters, max 3 lines per
  page), and documentation presence.
- Results for this delivery:
  - Lavaridge dialogue tests: 9 passed
    (`python -m unittest tools.lns.test_lavaridge_dialogue`).
  - Static script check: `LNS checks passed: objects, last-talked, flags, names, bosses, tbd.`
  - WSL `make -j8`: exit 0, produced a 33,554,432-byte ROM.
  - WSL `make check -j8 TESTS="LNS:"`: 83 tests passed, 0 failed.
  - Note: after the build, separately owned monitor-room tool files in the
    working tree were updated and `tools/lns/test_monitor_room.py` reported 3
    failures (missing `palette_count`/`entrance_carpet` keys and a railing
    column assertion). Those files are unrelated to Lavaridge and were not
    modified by this feature.
- No manual emulator playtesting was performed for this delivery.
- Delivered ROM:
  `C:\Users\supra\Desktop\Late Night roms\late-night-lavaridge-saksham-town.gba`
  (SHA-256 `5a9428d395e71d153c8ff12d4607785f330cf9a78fac495b5624075a8116ccde`).
