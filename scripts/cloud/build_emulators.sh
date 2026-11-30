#!/usr/bin/env bash
#
# Build the headless emulators from the pinned sources in third_party/:
#
#   third_party/mgba     mGBA 0.10.2 (the same version as Ubuntu's libmgba-dev)
#                        -> build/emu/mgba-install/{include,lib/libmgba.a}
#   third_party/melonDS  melonDS master (ff972523, 2026-11), no Qt/SDL frontend, no OpenGL (JIT built
#                        in; melonds_rpc uses it only with --jit)
#                        -> build/emu/melonDS/src/libcore.a
#
# then the drivers in scripts/cloud/ (make -C scripts/cloud emu):
#
#   build/tools/melonds_rpc        DS twin of mgba_rpc (see melonds_rpc.cpp)
#   build/tools/mgba_rpc_vendored  mgba_rpc linked against third_party/mgba
#   build/tools/mgba_shot_vendored mgba_shot linked against third_party/mgba
#   build/tools/melonds_shot      scripted EoS captures (scripts/cloud/melonds/README.md)
#
# The submodules are fetched (shallow) if they are not checked out yet. Safe to
# re-run: cmake and ninja only rebuild what changed.
#
# Usage: scripts/cloud/build_emulators.sh [--mgba-only|--melonds-only]

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"

DO_MGBA=1
DO_MELONDS=1
case "${1:-}" in
  --mgba-only) DO_MELONDS=0 ;;
  --melonds-only) DO_MGBA=0 ;;
  -h|--help) sed -n '2,19p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
  "") ;;
  *) echo "unknown argument: $1" >&2; exit 2 ;;
esac

log() { echo "[emu] $*"; }
die() { echo "[emu] ERROR: $*" >&2; exit 1; }

command -v cmake >/dev/null || die "cmake is not installed"
GEN=()
command -v ninja >/dev/null && GEN=(-G Ninja)
JOBS="$(nproc)"
LOG_DIR="build/setup-logs"
mkdir -p "$LOG_DIR" build/emu build/tools

fetch() {  # fetch SUBMODULE_PATH
  if [[ ! -f "$1/CMakeLists.txt" ]]; then
    log "$1: fetching submodule"
    git submodule update --init --depth 1 "$1" >>"$LOG_DIR/emu.log" 2>&1 \
      || git submodule update --init "$1" >>"$LOG_DIR/emu.log" 2>&1 \
      || die "git submodule update $1 failed (log: $LOG_DIR/emu.log)"
  fi
}

run_logged() {  # run_logged WHAT CMD...
  local what="$1"; shift
  if ! "$@" >>"$LOG_DIR/emu.log" 2>&1; then
    tail -n 30 "$LOG_DIR/emu.log" >&2
    die "$what failed (full log: $LOG_DIR/emu.log)"
  fi
}

: >"$LOG_DIR/emu.log"

if [[ "$DO_MGBA" == 1 ]]; then
  fetch third_party/mgba
  if [[ ! -f build/emu/mgba-install/lib/libmgba.a ]] || \
     [[ -n "$(find third_party/mgba/src -newer build/emu/mgba-install/lib/libmgba.a -print -quit)" ]]; then
    log "mgba: building static libmgba (log: $LOG_DIR/emu.log)"
    run_logged "mgba cmake" cmake -S third_party/mgba -B build/emu/mgba "${GEN[@]}" \
      -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$ROOT/build/emu/mgba-install" \
      -DBUILD_QT=OFF -DBUILD_SDL=OFF -DBUILD_SHARED=OFF -DBUILD_STATIC=ON \
      -DBUILD_LIBRETRO=OFF -DBUILD_PERF=OFF -DBUILD_TEST=OFF -DBUILD_SUITE=OFF \
      -DBUILD_EXAMPLE=OFF -DBUILD_HEADLESS=OFF -DM_CORE_GB=OFF \
      -DUSE_FFMPEG=OFF -DUSE_ZLIB=OFF -DUSE_MINIZIP=OFF -DUSE_LIBZIP=OFF \
      -DUSE_PNG=OFF -DUSE_SQLITE3=OFF -DUSE_ELF=OFF -DUSE_LZMA=OFF -DUSE_EPOXY=OFF \
      -DUSE_DISCORD_RPC=OFF -DUSE_LUA=OFF -DUSE_EDITLINE=OFF -DUSE_GDB_STUB=OFF \
      -DUSE_DEBUGGERS=ON -DENABLE_SCRIPTING=OFF
    run_logged "mgba build" cmake --build build/emu/mgba -j "$JOBS"
    run_logged "mgba install" cmake --install build/emu/mgba
  fi
  log "mgba: build/emu/mgba-install/lib/libmgba.a ready"
fi

if [[ "$DO_MELONDS" == 1 ]]; then
  fetch third_party/melonDS
  log "melonDS: building core (log: $LOG_DIR/emu.log)"
  run_logged "melonDS cmake" cmake -S third_party/melonDS -B build/emu/melonDS "${GEN[@]}" \
    -DCMAKE_BUILD_TYPE=Release -DBUILD_QT_SDL=OFF -DENABLE_OGLRENDERER=OFF \
    -DENABLE_GDBSTUB=OFF -DENABLE_JIT=ON -DENABLE_LTO_RELEASE=OFF
  run_logged "melonDS build" cmake --build build/emu/melonDS -j "$JOBS"
  log "melonDS: build/emu/melonDS/src/libcore.a ready"
fi

targets=()
[[ "$DO_MGBA" == 1 ]] && targets+=(vendored)
[[ "$DO_MELONDS" == 1 ]] && targets+=(melonds)
run_logged "make -C scripts/cloud ${targets[*]}" make -C scripts/cloud "${targets[@]}"
if [[ "$DO_MELONDS" == 1 ]]; then
  run_logged "make -C scripts/cloud/melonds" make -C scripts/cloud/melonds
fi
for t in melonds_rpc melonds_shot mgba_rpc_vendored mgba_shot_vendored; do
  [[ -x build/tools/$t ]] && log "ready: build/tools/$t"
done
log "done in ${SECONDS}s"
