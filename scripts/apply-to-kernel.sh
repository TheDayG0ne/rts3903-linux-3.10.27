#!/usr/bin/env bash
set -euo pipefail
KERNEL_SRC="${1:-}"
if [ -z "$KERNEL_SRC" ] || [ ! -d "$KERNEL_SRC" ]; then
  echo "usage: $0 /path/to/linux-3.10.27" >&2
  exit 2
fi
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cp -r "$ROOT/src/arch/mips/rts3903" "$KERNEL_SRC/arch/mips/"
mkdir -p "$KERNEL_SRC/arch/mips/include/asm/mach-rts3903"
cp -r "$ROOT/src/arch/mips/include/asm/mach-rts3903/." "$KERNEL_SRC/arch/mips/include/asm/mach-rts3903/"
cp "$ROOT/config/rts3903_defconfig" "$KERNEL_SRC/arch/mips/configs/rts3903_defconfig"

# Minimal arch/mips integration (idempotent).
KCFG="$KERNEL_SRC/arch/mips/Kconfig"
MK="$KERNEL_SRC/arch/mips/Makefile"
if ! grep -q "source \"arch/mips/rts3903/Kconfig\"" "$KCFG"; then
  printf '\nsource "arch/mips/rts3903/Kconfig"\n' >> "$KCFG"
fi
if ! grep -q "platform-$(CONFIG_RTS3903)" "$MK"; then
  cat >> "$MK" <<'EOF'

# Realtek RTS3903
cflags-$(CONFIG_RTS3903) += -I$(srctree)/arch/mips/include/asm/mach-rts3903
load-$(CONFIG_RTS3903)  := 0xffffffff80000000
platform-$(CONFIG_RTS3903) += rts3903/
EOF
fi
echo "Applied RTS3903 skeleton to $KERNEL_SRC"
echo "NOTE: vanilla 3.10.27 lacks RLX4181/Taroko CPU support; RSDK kernel patches are still required."
