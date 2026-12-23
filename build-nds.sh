#!/bin/sh
# Helper to build the Nintendo DS/DSi ROM of Bunjalloo in this checkout.
#
# Requirements (paths can be adjusted below):
# - A local BlocksDS install (built from https://github.com/blocksds/sdk).
#   This machine has no sudo access, so BlocksDS was installed to
#   ~/blocksds/core (see docs/build_setup.md for the exact steps).
# - The Wonderful toolchain ARM compiler (arm-none-eabi-gcc), installed to
#   ~/wonderful via wf-pacman.
# - The checkout path must not contain spaces (see build-sdl.sh).
#
# Usage: ./build-nds.sh [extra make args]
set -e
HERE=$(readlink -f "$0"); ROOT=$(dirname "$HERE")
LINK="$HOME/Downloads/bunjalloo-link"
if [ "$ROOT" != "$LINK" ]; then
    ln -sfn "$ROOT" "$LINK"
    cd "$LINK"
fi
env -u LD_LIBRARY_PATH \
BLOCKSDS="$HOME/blocksds/core" \
WONDERFUL_TOOLCHAIN="$HOME/wonderful" \
make nds -j"$(nproc)" "$@"
echo "ROM: $LINK/bunjalloo/bunjalloo.nds"
