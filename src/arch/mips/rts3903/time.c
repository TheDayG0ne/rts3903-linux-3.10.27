#include <linux/init.h>
#include <asm/time.h>
#include <asm/cpu-info.h>

void __init plat_time_init(void)
{
	/* QEMU bring-up: force r4k counter/compare clockevent.
	 * RLX4181 cpu-probe does not advertise MIPS_CPU_COUNTER, so enable it here. */
	cpu_data[0].options |= 0x00000080; /* MIPS_CPU_COUNTER */
	mips_hpt_frequency = 250000000 / 2;
	pr_info("rts3903: plat_time_init options=%08lx hpt=%u\n",
		cpu_data[0].options, mips_hpt_frequency);
}
