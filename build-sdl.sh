#!/bin/sh
# Helper to build the SDL (PC) version of Bunjalloo in this checkout.
#
# It handles two quirks of this machine:
# - The BlocksDS "grit" tool is required even for the SDL build. If BlocksDS
#   isn't installed system-wide, build it once:
#     git clone https://github.com/blocksds/grit && (cd grit && make)
#     mkdir -p .tools/tools/grit && cp grit/grit .tools/tools/grit/
# - The path of this checkout contains a space, which the makefiles can't
#   handle. Use the space-free symlink created below.
#
# Usage: ./build-sdl.sh [extra make args]
set -e
HERE=$(readlink -f "$0"); ROOT=$(dirname "$HERE")
LINK="$HOME/Downloads/bunjalloo-link"
if [ "$ROOT" != "$LINK" ]; then
    ln -sfn "$ROOT" "$LINK"
    cd "$LINK"
fi
BLOCKSDS="$PWD/.tools" \
SDL_PREFIX="$HOME/.local/sdl12" \
CXXFLAGS="-I$HOME/x11dev/usr/include" \
CFLAGS="-I$HOME/x11dev/usr/include" \
LDFLAGS="-L$HOME/x11dev/usr/lib/x86_64-linux-gnu" \
LD_LIBRARY_PATH="$HOME/.local/sdl12/lib" \
make sdl -j"$(nproc)" "$@"
