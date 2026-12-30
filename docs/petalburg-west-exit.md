# Petalburg west exit

The gym-tour boy is permanently hidden with flag `0x2B8`
(`FLAG_HIDE_PETALBURG_GYM_BOY`), and his four forced-tour coordinate triggers
are removed. His template slot is retained to preserve other local IDs.

Entry/resume sets visibility; a return-to-field special migrates only his
cached template and removes his active object after sprite reconstruction.
This also supports in-game saves already in Petalburg without editing saves.

No Petalburg/Wally/Scott story state or badge flags are advanced or reset.
Scott's separate encounter triggers, other NPCs, Route 104 connection, Teerth
parking arch, warps, and gym progression remain unchanged.

Automated checks cover map wiring and saved-template migration; they do not
constitute manual emulator playtesting.
