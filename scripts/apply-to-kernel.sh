#!/usr/bin/env bash
set -euo pipefail
KERNEL_SRC="${1:-}"
if [ -z "$KERNEL_SRC" ] || [ ! -d "$KERNEL_SRC" ]; then
  echo "usage: $0 /path/to/linux-3.10.27" >&2
  exit 2
fi
ROOT="$(cd "$(dirname "$0")/.." && pwd)"

# Platform overlay
cp -r "$ROOT/src/arch/mips/rts3903" "$KERNEL_SRC/arch/mips/"
mkdir -p "$KERNEL_SRC/arch/mips/include/asm/mach-rts3903"
cp -r "$ROOT/src/arch/mips/include/asm/mach-rts3903/." "$KERNEL_SRC/arch/mips/include/asm/mach-rts3903/"
cp "$ROOT/config/rts3903_defconfig" "$KERNEL_SRC/arch/mips/configs/rts3903_defconfig"

# Core arch/mips files (WIP: full-file replacements based on vanilla 3.10.27)
for f in arch/mips/Kconfig arch/mips/Kbuild.platforms arch/mips/Makefile arch/mips/mm/tlbex.c arch/mips/kernel/cpu-probe.c; do
  mkdir -p "$KERNEL_SRC/$(dirname "$f")"
  cp "$ROOT/src/$f" "$KERNEL_SRC/$f"
done

echo "Applied RTS3903 WIP to $KERNEL_SRC"
echo "Build: export ARCH=mips CROSS_COMPILE=mips-linux-uclibc-; make rts3903_defconfig && make -j4 vmlinux"
