#!/usr/bin/env bash
#
# One-shot verification helper for the decomp loop.
#
# Replaces the ad-hoc chains agents kept writing, e.g.
#   rm -f build/Game.exe build/Game.pdb && tools/build.sh && reccmp-reccmp ...
#
# SAFETY: the only deletion this script performs is of generated build outputs
# inside the repo's own build/ directory. It refuses to act on any other path and
# never uses `rm -rf`. Nothing under src/, docs/, symbols/, original/,
# tools/ or tools/external/ is ever touched.
#
# Usage:
#   tools/check.sh                 # clean rebuild + report  (the common case)
#   tools/check.sh build           # clean rebuild only
#   tools/check.sh report [args]   # report only (args passed to report.sh)
#   tools/check.sh verbose <addr>  # rebuild + instruction diff for one function + report
#   tools/check.sh clean           # remove build outputs only
#   tools/check.sh help
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="$ROOT/build"
case "${1:-default}" in
  clean|build|report|verbose|default|--full|--max-lines)
    BUILD_LOCK_DIR="$BUILD"
    source "$ROOT/tools/build_lock.sh"
    ;;
esac

export WINEDEBUG=-all   # silence wine debug noise from cl/link and reccmp's cvdump

clean_build() {
  # Safety guard: the target must be exactly the repo's build/ dir.
  case "$BUILD" in
    "$ROOT/build") ;;
    *) echo "refusing to clean unexpected path: $BUILD" >&2; exit 1 ;;
  esac
  [ -d "$BUILD" ] || return 0
  if [[ "${GREENWOOD_COMPARISON_ONLY:-0}" == 1 ]]; then
    rm -f "$BUILD/Game.exe" "$BUILD/Game.pdb" "$BUILD/Game.ilk" "$BUILD/vc60.pdb"
  else
    rm -f "$BUILD"/*.ilk "$BUILD"/*.exe "$BUILD"/*.pdb
  fi
  rm -f "$BUILD"/*.obj "$BUILD"/workers/[0-9]*/vc60.{pdb,idb} "$BUILD/fmod.lib" "$BUILD/dinput.lib" "$BUILD/ddraw.lib" "$BUILD/binkw32.lib"
}

do_build() {
  clean_build
  "$ROOT/tools/build.sh" "$@"
}

do_report() {
  "$ROOT/tools/report.sh" "$@"
}

do_verbose() {
  (cd "$ROOT" && "$ROOT/.venv/bin/python" "$ROOT/tools/verbose_report.py" "$@")
}

do_diagnostic() {
  local script="$1"
  shift
  (cd "$ROOT" && "$ROOT/.venv/bin/python" "$ROOT/tools/$script" "$@")
}

do_help() {
  sed -n '2,20p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'
  echo "  tools/check.sh audit <before.json> <after.json> [--strict]"
  echo "  tools/check.sh entities <orig-address> [...] [--json <new-file>]"
  echo "  tools/check.sh data <orig-address> [...] [--json <new-file>]"
  echo "  tools/check.sh vtables <orig-address> [...] [--json <new-file>]"
  echo "  tools/check.sh spans --report <report.json> [--json <new-file>]  (whole-span identity census)"
  echo "    --addresses <address> --permuter-target build/listings/<new>.obj [--reference-symbol <address=symbol>]"
  echo "  entities/data/vtables: --all explicitly requests a whole-target survey"
  echo "  tools/check.sh listing <source.cpp> (isolated compiler diagnostic, no clean/link)"
  echo "    [--object build/listings/<run>/<new>.obj] [--host-root <worktree>] [--source-root <src-mirror>]"
  echo "    Candidate mirrors retain original src-relative paths; outputs never overwrite existing objects."
  echo "  tools/check.sh permuter --config build/listings/<config> --output-dir build/listings/<new-run>"
  echo "    --sandbox-root <runtime-project> --host-root <linked-worktree> --main-root <primary-checkout>"
  echo "    --protected-report <MAIN-relative-report.json> [...] [--workers 1..8] [--validate-only]"
  echo "    Repeat --protected-report for every accepted report to protect; MAIN EXE/PDB, originals,"
  echo "    both source trees and fold registries are always protected. Requires read-only sandbox mounts."
  echo "    [--executable <path-or-name>] (otherwise GREENWOOD_CPP_PERMUTER, then cpp_permuter on PATH)"
  echo "    Run inside the authorized runner with its existing private headless Wine state; --help lists details."
  echo "  tools/check.sh headers [-j N] [--list]  (header self-containment sweep, allowlisted failures)"
  echo "  tools/check.sh duplicates              (check_duplicate_markers.py; live folded-template proof)"
  echo "  verbose <address>: concise by default; full evidence saved under build/diagnostics/"
  echo "  verbose options: --max-lines <n> (default 80), --full, --no-build (existing artifacts only)"
  echo "  verbose --target-only: skip runnable link and whole-game report; not an acceptance audit"
  echo "  GREENWOOD_BUILD_JOBS=1..16: full-build compiler workers (1 selects original serial build)"
  echo "  Default/build/report are concise too: --full opts into complete output; --max-lines <n> bounds excerpts."
  echo "  tools/check.sh default --diff <baseline.json> shows a bounded address-keyed change audit."
  echo "  Diagnostics: 0=checked, 1=difference/error, 2=review/incomplete. No automatic acceptance."
}

cmd="${1:-default}"
case "$cmd" in
  default)
    [ "$#" -eq 0 ] || shift
    if [ "${GREENWOOD_RAW_OUTPUT:-0}" = "1" ]; then
      do_build; do_report "$@"
    else
      do_diagnostic compact_output.py default "$@"
    fi
    ;;
  --full|--max-lines) do_diagnostic compact_output.py default "$@" ;;
  build)   shift; do_build "$@" ;;
  report)  shift; do_report "$@" ;;
  verbose) shift; do_verbose "$@" ;;
  audit)   shift; do_diagnostic report_diff.py "$@" ;;
  entities) shift; do_diagnostic audit_entities.py "$@" ;;
  data|vtables) shift; do_diagnostic validate_entities.py "$cmd" "$@" ;;
  spans)  shift; do_diagnostic verify_spans.py "$@" ;;
  listing) shift; "$ROOT/tools/build.sh" --listing "$@" ;;
  permuter) shift; do_diagnostic compiler_listing.py --permuter "$@" ;;
  permuter-tests) shift; "$ROOT/.venv/bin/python" -m pytest "$ROOT/tools/tests/test_permuter_target.py" -q "$@" ;;
  headers) shift; "$ROOT/tools/check_header_selfcontainment.sh" "$@" ;;
  duplicates) shift; do_diagnostic check_duplicate_markers.py "$@" ;;
  clean)   clean_build; echo "cleaned $BUILD (build outputs only)" ;;
  help|-h|--help)
    do_help
    ;;
  *) echo "unknown command: $cmd (try: tools/check.sh help)" >&2; exit 2 ;;
esac
