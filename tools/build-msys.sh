#!/usr/bin/env bash
set -euo pipefail
export PATH="/usr/bin:$PATH"

cd "$(dirname "$0")/.."
arm_toolchain=$(cygpath -u "${SOULGOLD_ARM_TOOLCHAIN:-C:/BuildTools/SoulGoldRedux/arm-gcc-13.2.1}")
export PATH="$arm_toolchain/bin:/usr/bin:/mingw64/bin:/ucrt64/bin:$PATH"
export PKG_CONFIG_PATH="/usr/local/lib/pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"

if [[ $# == 0 ]]; then
    set -- all
fi
output_sync=-O
for arg in "$@"; do
    case "$arg" in check|check-all) output_sync=-Onone ;; esac
done
exec make -j"${SOULGOLD_JOBS:-8}" "$output_sync" "$@"
