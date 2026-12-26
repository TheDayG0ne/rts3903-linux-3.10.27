# Stock vmlinux notes (extracted from ipctool backup)

Source: `r-vhhi3ksf-backup.bin` (PS-Link PST-G90B / P03RT2H1N-V1.1), kernel partition uImage (CRC OK).

- Linux version: 3.10.27 (PREEMPT Wed Oct 31 14:32:30 CST 2018)
- Compiler: gcc 4.8.5 20150209 (prerelease) (Realtek RSDK-4.8.5p1 Build 2521)
- Uname: `3.10.27 preempt mod_unload RLX 32BIT`
- Platform string: `RLX Linux for IPCam Platform`
- CPU: Taroko V0.2 / FPU V0.1 (RLX4181 class), PRID 0xdc02

## Visible drivers / subsystems
- Serial: 8250 (`8250_core`, `serial8250_interrupt`)
- SPI NOR: `rts3903-qspi`, `rts_quadspi`, `m25p80`
- MTD: m25p80
- MMC/SD: `mmc_core`, `mmcblk`, `sdio_read_cis`
- Watchdog: `RTSX_WDT Watchdog`
- DMA: `rts3903-dmac`
- ISP/Video: `rts3903-isp`, `rts3903-h264`, `rts3903-mjpeg`, `rts3903-osd2`
- Audio: `rts3903-acodec`, `rlx-codec`, `rts3903-adma`, `rts3903-adai`
- GPIO: generic gpiochip/sysfs exports
- USB PHY: `usb_phy_generic`

## Boot
- U-Boot: 2014.01-v1.2
- Bootcmd: `sf probe; sf read ${loadaddr} 0x050000 0x1B0000; bootm`
- Args: `console=ttyS1,115200 rts-quadspi.channels=dual mtdparts=m25p80:256k(boot),64k(conf),1728k(kernel),1M(rom),2M(rootfs),3088k(ipc),64k(conf.bak),-@0(all) root=/dev/mtdblock4 ro rootfstype=squashfs`
