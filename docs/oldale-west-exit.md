# Oldale west exit

The footprints-sketching man no longer blocks the western Route 102 exit,
regardless of `FLAG_ADVENTURE_STARTED`. The pushback coordinate event is
removed and its compatibility script does nothing. Other NPCs, rival triggers,
the Potion King interaction, map connections and the Nihaal gym entrance stay
unchanged.

The man retains his original object/template slot so other local IDs are not
renumbered. Visibility uses `FLAG_HIDE_OLDALE_FOOTPRINTS_MAN` (`0x2B6`).
Transitions/resume set that flag and the old town-state variable. For an
in-game save already in Oldale, a return-to-field special removes the old
active NPC after sprite reconstruction and updates only his cached template's
visibility flag, preventing him from respawning when the camera moves.

No adventure/professor/rival/badge flags are granted or reset. The player is
not teleported, and the original save files are not edited.

`python tools/lns/test_oldale_exit.py` verifies wiring, preserved object IDs and
a collision-map path to Route 102. The native regression checks cached-template
migration and preservation of other NPCs, player coordinates and adventure
state. These checks are not manual emulator playtesting.
