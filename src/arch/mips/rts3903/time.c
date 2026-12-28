#include <linux/init.h>
#include <asm/time.h>

void __init plat_time_init(void)
{
	/* QEMU bring-up: use CP0 count/compare (r4k) even though real RLX4181
	 * may differ. This is enough to get jiffies ticking in qemu-bench. */
	mips_hpt_frequency = 250000000 / 2;
}
