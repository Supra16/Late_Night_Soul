# Late Night Soul collaboration

This is a work-in-progress Pokémon Emerald ROM hack based on
[pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion/).
The current build is a test demo, not a finished game.

## Set up and build

Clone this repository with Git (rather than downloading a ZIP), then follow
the project's [installation and build instructions](INSTALL.md). Windows
users can build with WSL and Ubuntu; storing the clone in the Ubuntu
filesystem generally makes builds much faster.

Run `make -j4` from the project directory. The build creates `pokeemerald.gba`.
Use a GBA emulator to test it. The first build can take a while; later builds
typically reuse previous work. The Surya music sample is generated from
`sound/direct_sound_samples/surya_theme.wav` during the build.

## Current test demo

- Choose New Game to skip the introduction and start in the bedroom.
- Talk to Surya downstairs to receive a level-100 test team and battle him.
- Surya's battle has experimental music and a custom nighttime city background.

These shortcuts and temporary team levels are for development and may change.

## Working together

1. Update your local `main` branch before starting.
2. Create a descriptive branch for each feature or fix.
3. Commit your changes and open a pull request for review.
4. Build and test your work before merging it.
5. Coordinate when editing the same map, sprite, or binary asset, since Git
   cannot always merge those files automatically.

Do not commit built ROMs, emulator saves, or other private files. Only add
music, artwork, or other assets that the project has permission to use.
Keep upstream credits and licenses intact.
