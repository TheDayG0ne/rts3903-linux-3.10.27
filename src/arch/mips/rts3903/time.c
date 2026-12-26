#include <linux/init.h>
#include <linux/clocksource.h>
#include <asm/time.h>

void __init plat_time_init(void)
{
	/* WIP: RTS3903 timer/clocksource (bsp_timer / R4K-derived). */
	mips_hpt_frequency = 500000000 / 2;
}
