#!/usr/bin/env bash
#
# Build the decompiled sources into a DLL + PDB with VC6 SP6 under Wine.
# Usage: tools/build.sh [source.cpp ...]   (default: all of src/)
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="$ROOT/build"
if [[ "${1:-}" != --listing ]]; then
  BUILD_LOCK_DIR="$OUT"
  source "$ROOT/tools/build_lock.sh"
fi
if [ "${GREENWOOD_RAW_OUTPUT:-0}" != "1" ] && [ "${1:-}" != "--listing" ]; then
  "$ROOT/.venv/bin/python" "$ROOT/tools/compact_output.py" build "$@"
  exit "$?"
fi
MSVC="$ROOT/tools/external/msvc600"
NAME="Game.exe"
RUNNABLE="GameRun"
FLAGS=(/nologo /LD /O2 /GX /Zi)
LISTING=0
LISTING_ARGS=()

if [ "${1:-}" = "--listing" ]; then
  shift
  if [ "$#" -lt 1 ] || [ ! -f "$1" ]; then
    echo "usage: tools/build.sh --listing <source.cpp> [--object path] [--host-root path] [--source-root path]" >&2
    exit 2
  fi
  SOURCE="$1"
  shift
  while [ "$#" -gt 0 ]; do
    case "$1" in
      --compact) LISTING_ARGS+=("$1"); shift ;;
      --object|--host-root|--source-root)
        if [ "$#" -lt 2 ] || [ -z "$2" ]; then
          echo "missing path for $1" >&2
          exit 2
        fi
        LISTING_ARGS+=("$1" "$2")
        shift 2
        ;;
      *) echo "unknown listing option: $1" >&2; exit 2 ;;
    esac
  done
  set -- "$SOURCE"
  LISTING=1
  mkdir -p "$OUT/listings"
  OUT="$(mktemp -d "$OUT/listings/listing-$(date -u +%Y%m%dT%H%M%SZ)-XXXXXX")"
fi

if [ ! -f "$MSVC/VC98/Bin/CL.EXE" ]; then
  echo "VC6 not found at $MSVC — run tools/fetch-tools.sh first" >&2
  exit 1
fi

mkdir -p "$OUT"

# Unix path -> Wine (Z:) path
z() { printf 'Z:%s' "${1//\//\\}"; }

MSVCZ="$(z "$MSVC")"
OUTZ="$(z "$OUT")"
WP="$MSVCZ\\VC98\\Bin;$MSVCZ\\Common\\MSDev98\\Bin"

if [ "$#" -gt 0 ]; then
  SRCS=("$@")
else
  mapfile -t SRCS < <(find "$ROOT/src" \( -name '*.cpp' -o -name '*.c' \) | sort)
fi

if [ "${#SRCS[@]}" -eq 0 ]; then
  echo "No sources to build." >&2
  exit 0
fi

SRCZ=()
for s in "${SRCS[@]}"; do
  if [ "$LISTING" -eq 1 ]; then
    SRCZ+=("$(z "$(realpath -ms "$s")")")
  else
    SRCZ+=("$(z "$(realpath "$s")")")
  fi
done

# Headers are co-located with sources under src/<family>/, and includes use
# basenames ("SB.h", "RHElementObject.h"). Put every header directory on the
# compiler include path so those resolve regardless of family.
INCDIRS=()
while IFS= read -r d; do
  INCDIRS+=("/I$(z "$d")")
done < <(find "$ROOT/src" -name '*.h' -printf '%h\n' | sort -u)

if [ "$LISTING" -eq 1 ]; then
  WINEDEBUG=-all WINEPATH="$WP" INCLUDE="$MSVCZ\\VC98\\INCLUDE" LIB="$MSVCZ\\VC98\\LIB" \
    "$ROOT/.venv/bin/python" "$ROOT/tools/compiler_listing.py" \
    --output "$OUT" --source "${SRCS[0]}" "${LISTING_ARGS[@]}" -- \
    wine "$MSVC/VC98/Bin/CL.EXE" "${FLAGS[@]}" /c /FAs \
    /Fa"$OUTZ\\listing.asm" /Fd"$OUTZ\\vc60.pdb" /Fo"$OUTZ\\listing.obj" \
    "${INCDIRS[@]}" "${SRCZ[@]}"
  exit "$?"
fi

echo "building ${#SRCZ[@]} file(s) -> $OUT/$NAME"

import_library() (
  export LC_ALL=C
  definition=$(realpath "$1")
  dll_name="$2"
  count="$3"
  library="${definition##*/}"
  library="${library%.def}.lib"
  output="$OUT/$library"
  rm -f -- "$output"
  temp=$(mktemp -d "$OUT/.${library%.lib}.XXXXXXXX")
  trap 'rm -f -- "$temp/$library"; rmdir -- "$temp"' EXIT
  cd "$temp"

  fail() {
    echo "Could not generate $output from $definition: $*" >&2
    exit 1
  }

  if ! diagnostics=$(i686-w64-mingw32-dlltool --no-leading-underscore -d "$definition" -l "$library" 2>&1); then
    fail "i686-w64-mingw32-dlltool failed: $diagnostics"
  fi
  if [[ -n "$diagnostics" ]]; then
    echo "$diagnostics" >&2
    if grep -Eiq ': (syntax error in def file|error|fatal error)([,:[:space:]]|$)' <<< "$diagnostics"; then
      fail "dlltool reported an error"
    fi
  fi
  [[ -s "$library" ]] || fail "dlltool did not write an archive"
  dll=$(i686-w64-mingw32-dlltool --identify-strict -I "$library") || fail "cannot identify the archive DLL"
  [[ "$dll" == "$dll_name" ]] || fail "expected $dll_name, found '$dll'"

  expected=$(awk '$1 ~ /^_[[:alnum:]_]+@[0-9]+$/ {print $1}' "$definition" | sort -u)
  [[ $(wc -l <<< "$expected") == "$count" ]] || fail "expected $count distinct $dll_name imports in the definition"
  actual=$(i686-w64-mingw32-nm -g --defined-only "$library" |
    awk '$2 == "I" && sub(/^__imp_/, "", $3) {print $3}' | sort) || fail "cannot read archive import symbols"
  if [[ "$actual" != "$expected" ]]; then
    diff -u --label 'expected imports' --label 'archive imports' <(echo "$expected") <(echo "$actual") >&2 || true
    fail "archive imports do not match the definition"
  fi
  mv -- "$library" "$output"
)

import_library "$ROOT/src/sound/fmod.def" fmod.dll 45
import_library "$ROOT/src/engine/dinput.def" DINPUT.dll 1
import_library "$ROOT/src/engine/ddraw.def" DDRAW.dll 2
import_library "$ROOT/src/root/binkw32.def" binkw32.dll 10
IMPORTS=(user32.lib gdi32.lib vfw32.lib winmm.lib ole32.lib "$OUTZ\\fmod.lib" "$OUTZ\\dinput.lib" "$OUTZ\\ddraw.lib" "$OUTZ\\binkw32.lib")

JOBS="${GREENWOOD_BUILD_JOBS:-}"
if [[ -z "$JOBS" ]]; then
  JOBS=$(nproc)
  if (( JOBS > 8 )); then JOBS=8; fi
fi
if ! [[ "$JOBS" =~ ^([1-9]|1[0-6])$ ]]; then
  echo "GREENWOOD_BUILD_JOBS must be between 1 and 16" >&2
  exit 2
fi
export WINEDEBUG=-all WINEPATH="$WP" INCLUDE="$MSVCZ\\VC98\\INCLUDE" LIB="$MSVCZ\\VC98\\LIB"
LINKSRCS=()
if (( JOBS > 1 && $# == 0 )); then
  echo "compiling with $JOBS workers"
  declare -A used=()
  for i in "${!SRCS[@]}"; do
    s="${SRCS[i]}"
    base="${s##*/}"
    base="${base%.*}"
    if [[ "$s" == *.c ]]; then
      base="${s#"$ROOT/src/"}"
      base="${base%.c}"
      base="${base//\//_}"
    fi
    while [[ -v "used[${base,,}]" ]]; do base="${base}_${i}"; done
    used["${base,,}"]=1
    LINKSRCS+=("$OUTZ\\$base.obj")
  done
  compile_batch() (
    local worker="$1" sources=() i obj
    local dir="$OUT/workers/$worker"
    mkdir -p "$dir" || exit 1
    cd "$dir" || exit 1
    export TMP="$(z "$dir")" TEMP="$(z "$dir")"
    local cl=(wine "$MSVC/VC98/Bin/CL.EXE" "${FLAGS[@]}" /c "/Fd$(z "$dir")\\vc60.pdb" "${INCDIRS[@]}")
    for ((i=worker; i<${#SRCZ[@]}; i+=JOBS)); do
      obj="${SRCZ[i]##*\\}"
      if [[ "${LINKSRCS[i]}" == "$OUTZ\\${obj%.*}.obj" ]]; then
        sources+=("${SRCZ[i]}")
      else
        "${cl[@]}" "/Fo${LINKSRCS[i]}" "${SRCZ[i]}" || exit "$?"
      fi
    done
    if (( ${#sources[@]} )); then
      "${cl[@]}" "/Fo$OUTZ\\" "${sources[@]}"
    fi
  )
  pids=()
  trap 'wait; exit 130' INT
  trap 'wait; exit 143' TERM
  for ((worker=0; worker<JOBS && worker<${#SRCZ[@]}; worker++)); do
    compile_batch "$worker" &
    pids+=("$!")
  done
  status=0
  for pid in "${pids[@]}"; do wait "$pid" || status="$?"; done
  trap - INT TERM
  if (( status )); then exit "$status"; fi
else
  for s in "${SRCS[@]}"; do
    if [[ "$s" == *.c ]]; then
      object="${s#"$ROOT/src/"}"
      object="${object//\//_}"
      object="$OUTZ\\${object%.c}.obj"
      wine "$MSVC/VC98/Bin/CL.EXE" "${FLAGS[@]}" /c /Fd"$OUTZ\\vc60.pdb" /Fo"$object" "${INCDIRS[@]}" "$(z "$(realpath "$s")")"
      LINKSRCS+=("$object")
    else
      LINKSRCS+=("$(z "$(realpath "$s")")")
    fi
  done
fi

wine "$MSVC/VC98/Bin/CL.EXE" "${FLAGS[@]}" /Fd"$OUTZ\\vc60.pdb" /Fo"$OUTZ\\" "${INCDIRS[@]}" "${LINKSRCS[@]}" \
    /link /DEBUG /OUT:"$OUTZ\\$NAME" /PDB:"$OUTZ\\Game.pdb" "${IMPORTS[@]}"

echo "done: $OUT/$NAME + $OUT/Game.pdb"

if [ "$#" -eq 0 ] && [[ "${GREENWOOD_COMPARISON_ONLY:-0}" != 1 ]]; then
  OBJECTS=()
  for s in "${LINKSRCS[@]}"; do
    if [[ "$s" == *.obj ]]; then
      OBJECTS+=("$s")
    else
      object="${s##*\\}"
      OBJECTS+=("$OUTZ\\${object%.*}.obj")
    fi
  done
  printf '%s\n' "${OBJECTS[@]}" > "$OUT/$RUNNABLE.rsp"
  WINEDEBUG=-all \
    WINEPATH="$WP" \
    LIB="$MSVCZ\\VC98\\LIB" \
    wine "$MSVC/VC98/Bin/LINK.EXE" /nologo /SUBSYSTEM:WINDOWS /DEBUG \
      /OUT:"$OUTZ\\$RUNNABLE.exe" /PDB:"$OUTZ\\$RUNNABLE.pdb" /MAP:"$OUTZ\\$RUNNABLE.map" @"$OUTZ\\$RUNNABLE.rsp" "${IMPORTS[@]}"
  rm -f -- "$OUT/$RUNNABLE.rsp"
  echo "done: $OUT/$RUNNABLE.exe + $OUT/$RUNNABLE.pdb + $OUT/$RUNNABLE.map"
fi
