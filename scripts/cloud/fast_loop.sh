#!/usr/bin/env bash
#
# The inner-loop entry point: preflight, then only the checks the diff can
# affect. Use --full for the pre-push matrix.
#
#   scripts/cloud/fast_loop.sh          # changed-only (seconds to a couple of minutes)
#   scripts/cloud/fast_loop.sh --full   # full suite (pre-push gate)
#
# See documentation/cloud_sessions.md, "Fast loop".
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"

FULL=0
case "${1:-}" in
  --full) FULL=1 ;;
  -h|--help) sed -n '2,9p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
  "") ;;
  *) echo "fast_loop.sh: unknown argument: $1" >&2; exit 2 ;;
esac

START=$SECONDS
scripts/cloud/preflight.sh
if (( FULL )); then
  scripts/cloud/sky_regression.sh
else
  scripts/cloud/sky_regression.sh --changed --no-vanilla
fi
echo "[fast_loop] $((SECONDS - START))s"
