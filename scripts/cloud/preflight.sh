#!/usr/bin/env bash
#
# Fast preflight for the headless test loop: make sure the emulator tools and
# a ROM exist, building only what is missing, without sudo.
#
#   scripts/cloud/preflight.sh            # tools + pmd_red.gba if absent
#   scripts/cloud/preflight.sh --build    # also rebuild the ROM (incremental)
#
# Warm runs take well under a second; a missing emulator is built from the
# vendored mGBA in third_party/ (about a minute), never from apt.
# See documentation/cloud_sessions.md, "Fast loop".
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"

DO_BUILD=0
case "${1:-}" in
  --build) DO_BUILD=1 ;;
  -h|--help) sed -n '2,12p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
  "") ;;
  *) echo "[preflight] unknown argument: $1" >&2; exit 2 ;;
esac

say() { echo "[preflight] $*"; }
die() { echo "[preflight] ERROR: $*" >&2; exit 1; }

command -v arm-none-eabi-gcc >/dev/null \
  || die "arm-none-eabi-gcc is not on PATH (scripts/cloud/setup.sh installs it; the toolchain is in ~/.local/opt if present)"
[[ -f baserom.gba ]] || die "baserom.gba is missing: run scripts/cloud/setup.sh once (it needs xdelta3)"
command -v python3 >/dev/null || die "python3 is missing"

need_tools=0
[[ -x build/tools/mgba_rpc && -x build/tools/mgba_shot ]] || need_tools=1
if (( need_tools )); then
  if [[ ! -f /usr/include/mgba/core/core.h && ! -f build/emu/mgba-install/lib/libmgba.a ]]; then
    say "the headless emulator is missing: building vendored mGBA (no apt)"
    scripts/cloud/build_emulators.sh --mgba-only
  fi
  [[ -f /usr/include/png.h ]] || die "libpng-dev is missing and building mgba_shot needs it (sudo apt install libpng-dev)"
  say "linking the headless tools"
  make -s -C scripts/cloud
fi

if (( DO_BUILD )) || [[ ! -f pmd_red.gba ]]; then
  say "building pmd_red.gba"
  make -j"$(nproc)"
fi

say "OK: build/tools/mgba_rpc, build/tools/mgba_shot and pmd_red.gba"
