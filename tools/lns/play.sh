#!/bin/zsh
# Late Night Soul (macOS): quit mGBA, rebuild, and open the fresh ROM.
#
#   tools/lns/play.sh             rebuild, then play
#   tools/lns/play.sh --mute      same, with sound off (this launch only)
#   tools/lns/play.sh --no-build  just reopen the current ROM
#
# mGBA keeps the ROM it loaded in memory, so after a rebuild you must reopen
# it to see changes. Quitting mGBA drops anything you haven't saved in-game.
set -e

ROOT=${0:A:h:h:h}
mute=0
build=1
for arg in "$@"; do
    case $arg in
        --mute) mute=1 ;;
        --no-build) build=0 ;;
        -h|--help) sed -n '2,9p' "$0"; exit 0 ;;
        *) echo "unknown option: $arg (try --help)"; exit 1 ;;
    esac
done

if pgrep -x mGBA >/dev/null; then
    echo "Quitting mGBA..."
    osascript -e 'quit app "mGBA"' >/dev/null 2>&1 || true
    for i in {1..40}; do pgrep -x mGBA >/dev/null || break; sleep 0.25; done
fi

if (( build )); then
    export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro}
    export DEVKITARM=${DEVKITARM:-$DEVKITPRO/devkitARM}
    echo "Building..."
    mkdir -p "$ROOT/build"
    if ! make -C "$ROOT" -j"$(sysctl -n hw.ncpu)" > "$ROOT/build/lns_play.log" 2>&1; then
        echo "Build failed. Last lines of build/lns_play.log:"
        tail -20 "$ROOT/build/lns_play.log"
        exit 1
    fi
    echo "Build OK."
fi

args=()
(( mute )) && args=(-C mute=1)
open -a mGBA --args "${args[@]}" "$ROOT/pokeemerald.gba"
echo "Opened pokeemerald.gba$( (( mute )) && echo ' (muted)')."
