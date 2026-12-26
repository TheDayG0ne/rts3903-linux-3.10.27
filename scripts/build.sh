#!/usr/bin/env bash
set -euo pipefail
# Build WIP RTS3903 Linux 3.10.27 kernel.
# Usage: ./scripts/build.sh /path/to/mips-linux-uclibc- [make-targets...]
CROSS_COMPILE="${1:-mips-linux-uclibc-}"
shift || true
TARGETS=("${@:-uImage}")
JOBS="${JOBS:-$(nproc)}"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
KERNEL_SRC="${KERNEL_SRC:-$ROOT/linux-3.10.27}"

if [ ! -d "$KERNEL_SRC" ]; then
  echo "KERNEL_SRC not found: $KERNEL_SRC" >&2
  echo "Download vanilla Linux 3.10.27 and apply patches from patches/." >&2
  exit 2
fi

export ARCH=mips
export CROSS_COMPILE

cp "$ROOT/config/rts3903_defconfig" "$KERNEL_SRC/arch/mips/configs/rts3903_defconfig"
cd "$KERNEL_SRC"
make rts3903_defconfig
make -j"$JOBS" "${TARGETS[@]}"
