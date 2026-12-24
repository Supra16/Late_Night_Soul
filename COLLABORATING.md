# Late Night Soul collaboration

This is a work-in-progress Pokémon Emerald ROM hack based on
[pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion/).
The current build is a test demo, not a finished game.

## Windows setup: Ubuntu on WSL

1. Install [WSL](https://learn.microsoft.com/windows/wsl/install) with Ubuntu.
   On supported Windows systems, run the following in an administrator
   PowerShell, restart if prompted, then open Ubuntu and create a Linux user:

   ```powershell
   wsl --install -d Ubuntu
   ```

2. In the Ubuntu terminal, install the documented build dependencies:

   ```bash
   sudo apt update
   sudo apt install build-essential binutils-arm-none-eabi gcc-arm-none-eabi libnewlib-arm-none-eabi git libpng-dev python3
   ```

3. Clone the project into Ubuntu's filesystem and build it:

   ```bash
   cd ~
   git clone https://github.com/Supra16/Late_Night_Soul.git
   cd Late_Night_Soul
   make -j4
   ```

   Clone with Git rather than downloading a ZIP, so you retain history and can
   collaborate. Building in Ubuntu's home directory is usually much faster
   than building a WSL2 project under `/mnt/c/`. The first build can take
   substantially longer than later incremental builds. Adjust `-j4` if needed.

4. The generated ROM is `~/Late_Night_Soul/pokeemerald.gba`. Use your own GBA
   emulator to open it. From Ubuntu, run `explorer.exe .` to open the project
   folder in Windows Explorer, or copy the built ROM to a convenient location.
   Do not commit or share the built ROM through GitHub.

   For desktop test builds, keep the newest ROM in `Desktop/Late Night roms/`.
   Before placing a new build there, move the previous newest ROM and any
   matching emulator save files into `Desktop/Late Night roms/old/`. Avoid
   overwriting existing ROMs or saves; use a unique name if necessary.

No emulator is installed by the project. Follow its own instructions for
installation and controls. For Linux, macOS, other WSL distributions, and
alternative build setups, see the upstream [INSTALL.md](INSTALL.md).

## Current test demo

- Choose New Game to see the group chat and start in the bedroom.
- To playtest Gym 3, start a fresh New Game and talk to the Gym Tester in
  either starting bedroom. Choose Outside to test the street and animated
  door, Entrance for the apparatus bay, or Leader for Nipun. The tester gives a level-100
  team and 10 Super Potions once, and heals the party before each warp.
- Go downstairs to hear Mom's warning, then visit the professor's lab to
  choose a level-10 Cubchoo, Grubbin, or Sandile and receive Poké Balls.
- The bottom-right house in Scenic Town is a prototype of Nihaal's gym.
- Surya's previous house battle is currently hidden while the opening is rebuilt.
- The GYM TESTER in the bedroom warps you to gym checkpoints (currently gym 2)
  and gives a test team the first time. Use it on a fresh New Game; its
  checkpoints survive rebuilds, unlike emulator save states.
  Script: `data/scripts/gym_tester.inc`.
- On macOS, `tools/lns/play.sh` quits mGBA, rebuilds, and reopens the fresh
  ROM (`--mute` for no sound, `--no-build` to just reopen). mGBA keeps the
  ROM it loaded in memory, so reopen it after every rebuild.

These shortcuts and temporary team levels are for development and may change.

## Useful files for contributors and agents

- `src/data/trainers.party`: trainer names, teams, moves, and abilities.
  Surya currently uses the internal ID `TRAINER_ROXANNE_1`.
- `data/maps/LittlerootTown_BrendansHouse_1F/` and
  `data/maps/LittlerootTown_MaysHouse_1F/`: the demo house events and NPC.
- `data/maps/RustboroCity_Gym/scripts.inc`: Surya's battle dialogue and rewards.
- `src/main_menu.c`, `src/new_game.c`, `src/overworld.c`: opening and
  bedroom-start logic. `include/config/battle.h` controls obedience rules.
- `graphics/object_events/pics/people/gym_leaders/roxanne.png` and
  `graphics/trainers/front_pics/leader_roxanne.png`: Surya's current sprites;
  the filenames are inherited from the base game.
- `graphics/battle_environment/surya_city/` and `src/battle_bg.c`: Surya's
  experimental nighttime city battle background.
- `sound/songs/midi/mus_surya_theme.mid`, `mus_nihaal_theme.mid`,
  `mus_nihaal_battle_theme.mid`, and `src/pokemon.c`: experimental MIDI music.
  The original recording sources remain available but are not linked into
  the ROM. MIDI-to-GBA conversion settings are in `sound/songs/midi/midi.cfg`.

- `tools/lns/check_scripts.py`: fast checks for script and map mistakes that
  build fine but break in game (missing object IDs, the VAR_LAST_TALKED crash,
  shared flags, long names, boss teams). `test/lns/` holds battle-hook tests;
  run them with `make check TESTS="LNS:"`. CI runs both on every PR.

The project uses the base game's existing identifiers in several places.
Avoid changing them just for naming consistency: they can be referenced by
events, trainer data, or save files. Test changes in the emulator; a successful
build alone does not establish that a battle, map, sprite, or music works.
Existing saves and save states may not reflect new-game changes.

For map editing, [Porymap](https://github.com/huderlem/porymap) is an optional
graphical editor. It edits the project files, not the built ROM.

## Working together with Git

Repository collaborators need to accept their GitHub invitation before pushing.
In the Ubuntu terminal, from a clean working tree:

```bash
git switch main
git pull --ff-only origin main
git switch -c my-feature
```

Make and test your changes, inspect `git status` and `git diff`, and stage
only the intended files. Then commit and push the branch:

```bash
git add path/to/changed-file
git commit -m "Describe the change"
git push -u origin my-feature
```

Open a pull request on GitHub and request review. Coordinate when editing the
same map, sprite, or binary asset, since Git cannot always merge those files
automatically. An agent should ask before installing system packages, changing
unrelated files, or pushing on a collaborator's behalf; never put credentials
in chat or in the repository.

## Troubleshooting

- If a command is missing, check the dependency installation and which WSL
  distribution is open. See the upstream install guide for other platforms.
- If a first build is unusually slow under `/mnt/c/`, clone into Ubuntu's home
  directory as shown above rather than deleting an existing project.
- If music, sprites, or map edits look wrong, report the ROM version, emulator,
  steps to reproduce, and a screenshot or recording. Some features are still
  experimental.
- Never blindly reset or overwrite someone else's work when resolving a Git
  conflict. Ask the affected collaborator or keep a backup.

Do not commit built ROMs, emulator saves, or other private files. Only add
music, artwork, or other assets that the project has permission to use.
Keep upstream credits and licenses intact.
