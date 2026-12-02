if [[ "${GREENWOOD_LOCKED_OUTPUT:-}" != "$BUILD_LOCK_DIR" ]]; then
  mkdir -p "$BUILD_LOCK_DIR"
  exec 9<"$BUILD_LOCK_DIR"
  flock --exclusive 9
  trap 'exit 130' INT
  trap 'exit 143' TERM
  GREENWOOD_LOCKED_OUTPUT="$BUILD_LOCK_DIR" "$0" "$@" 9<&-
  exit "$?"
fi
