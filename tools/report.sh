#!/usr/bin/env bash
#
# Report decompilation progress with a faithful denominator.
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_LOCK_DIR="$ROOT/build"
source "$ROOT/tools/build_lock.sh"
if [ "${GREENWOOD_RAW_OUTPUT:-0}" != "1" ]; then
  "$ROOT/.venv/bin/python" "$ROOT/tools/compact_output.py" report "$@"
  exit "$?"
fi
RECCMP="$ROOT/.venv/bin/reccmp-reccmp"

if [ ! -x "$RECCMP" ]; then
  echo "reccmp not found at $RECCMP — this repository requires its privately maintained reviewed environment; a stock reccmp install is not a supported replacement" >&2
  exit 1
fi

report=
svg=
icon=
arguments=("$@")
args=()
for ((i=0; i<${#arguments[@]}; i++)); do
  arg="${arguments[i]}"
  case "$arg" in
    --json) report="${arguments[i+1]:?missing path for --json}" ;;
    --json=*) report="${arg#*=}" ;;
    --svg|-S) svg="${arguments[i+1]:?missing path for --svg}"; ((i+=1)); continue ;;
    --svg=*|-S=*) svg="${arg#*=}"; continue ;;
    -S?*) svg="${arg:2}"; continue ;;
    --svg-icon) icon="${arguments[i+1]:?missing path for --svg-icon}"; ((i+=1)); continue ;;
    --svg-icon=*) icon="${arg#*=}"; continue ;;
    --verbose|--verbose=*|-v*|-h|--help|--version)
      exec "$RECCMP" --target GAME --nolib "$@"
      ;;
  esac
  args+=("$arg")
done
if [[ -z "$report" ]]; then
  report="$(mktemp)"
  trap 'rm -f "$report"' EXIT
  args+=(--json "$report")
fi
"$ROOT/.venv/bin/python" "$ROOT/tools/game_report.py" --target GAME "${args[@]}"
summary_args=(--headline)
if [[ -n "$svg" ]]; then summary_args+=(--svg "$svg"); fi
if [[ -n "$icon" ]]; then summary_args+=(--svg-icon "$icon"); fi
"$ROOT/.venv/bin/python" "$ROOT/tools/summary.py" "$report" "${summary_args[@]}"
