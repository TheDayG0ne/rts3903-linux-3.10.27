# RTS3903 Linux kernel (WIP, own sources)

This repository contains a WIP Linux 3.10.27 kernel bring-up for **Realtek RTS3903** (Realtek RX5281/Taroko (PRId 0xdc02, MIPS32r1; earlier WIP naming used RLX4181)) used in PS-Link PST-G90B / P03RT2H1N-V1.1.

Base: vanilla Linux **3.10.27** (matches stock firmware).  
Goal: OpenIPC-compatible own kernel for RTS3903 (same 3.10.x line as OpenIPC MIPS ports).

## Status

WIP skeleton. Does **not** boot yet.

What is here:
- `config/rts3903_defconfig` — defconfig derived from stock kernel strings/modules.
- `patches/` — platform bring-up patches to apply on top of vanilla 3.10.27.
- `scripts/` — build helpers (RSDK 4.8.5 / mips-linux-uclibc).
- `notes/` — hardware facts extracted from stock dump/vmlinux.

## Hardware (from stock dump)

- SoC: Realtek RTS3903, CPU Realtek RX5281/Taroko (PRId 0xdc02, MIPS32r1)
- RAM: 64 MB
- SPI NOR: 8 MB (m25p80, dual/quad, `rts-quadspi.channels=dual`)
- UART: 8250, console `ttyS1,115200`
- Stock kernel: `Linux version 3.10.27 (PREEMPT Wed Oct 31 14:32:30 CST 2018)` / RSDK-4.8.5p1
- Bootargs: `console=ttyS1,115200 rts-quadspi.channels=dual mtdparts=m25p80:256k(boot),64k(conf),1728k(kernel),1M(rom),2M(rootfs),3088k(ipc),64k(conf.bak),-@0(all) root=/dev/mtdblock4 ro rootfstype=squashfs`
- Drivers seen in stock vmlinux: `rts3903-qspi`, `rts3903-isp`, `rts3903-h264`, `rts3903-mjpeg`, `rts3903-osd2`, `rts3903-sdhc`, `rts3903-acodec`, `rlx-codec`, `rts3903-adma`, `rts3903-adai`, `RTSX_WDT`, `rts3903-dmac`, 8250 serial.

## Build (WIP)

```sh
./scripts/build.sh /path/to/toolchain/bin/mips-linux-uclibc-
```

Requires Realtek RSDK 4.8.5 (3.10/uClibc 0.9.33, MIPS32r1) or compatible OpenIPC toolchain.

## Needed

- RX5281/Taroko CPU support in Linux 3.10 (arch/mips) or compatibility layer (naming corrected from early RLX4181 WIP label).
- RTS3903 platform: memory map, INTC, timer/clocksource, UART, GPIO.
- RTS quad-SPI NOR controller driver (`rts3903-qspi` / `rts_quadspi`).
- MTD partitions / boot from stock layout.
- Ethernet, watchdog, SDHC, ISP/VENC/audio drivers (later).
