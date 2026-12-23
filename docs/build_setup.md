# Local build setup (no root access)

This documents how the build environment for this checkout was created on a
machine without sudo access. If you have a normal BlocksDS installation
(https://blocksds.skylyrac.net/docs/), ignore this file.

## SDL (PC) build

- The BlocksDS `grit` tool is required even for the SDL build. It can be
  built from source (https://github.com/blocksds/grit, plain `make`) and
  placed in `.tools/tools/grit/grit`.
- SDL 1.2 is not packaged anymore on modern distros. This setup uses
  **sdl12-compat** (https://github.com/libsdl-org/sdl12-compat), which
  implements the SDL 1.2 API on top of the system SDL2, installed to
  `~/.local/sdl12` and passed to make via `SDL_PREFIX=...`.
- Missing X11/GL dev headers were extracted from Ubuntu `.deb` files with
  `dpkg-deb -x` into `~/x11dev` (no installation needed).

Build with: `./build-sdl.sh`  (run with: `LD_LIBRARY_PATH=~/.local/sdl12/lib
./bunjalloo/bunjalloo_sdl.elf`).

## NDS (DSi) build

- The ARM compiler comes from the Wonderful toolchain, bootstrapped into
  `~/wonderful` without root:
  `curl -L https://wonderful.asie.pl/bootstrap/wf-bootstrap-x86_64.tar.gz`
  and `wf-pacman -S toolchain-gcc-arm-none-eabi` (GCC 16, required for
  C23 support; the distro `gcc-arm-none-eabi` package is too old).
- BlocksDS was built from source (https://github.com/blocksds/sdk, with
  `git submodule update --init`) and installed to `~/blocksds/core`.
  Build/install order matters for a fresh install: tools first, then
  `sys/crts`, then `libs`, then `sys`:
  ```
  make -C tools install INSTALLDIR=~/blocksds/core/tools
  make -C libs/libnds install INSTALLDIR=~/blocksds/core/libs/libnds
  make -C sys/crts install INSTALLDIR=~/blocksds/core/sys/crts
  make -C libs install INSTALLDIR=~/blocksds/core/libs
  make -C sys install INSTALLDIR=~/blocksds/core/sys
  ```
- `mmutil` doesn't build with host GCC (it needs clang for `#embed`); it
  isn't needed by Bunjalloo and was removed from the tools install list.

Build with: `./build-nds.sh` → `bunjalloo/bunjalloo.nds`.

## Quirks of this checkout

The checkout path contains a space, which the makefiles can't handle. Both
build scripts create a space-free symlink (`~/Downloads/bunjalloo-link`)
and build through it.
