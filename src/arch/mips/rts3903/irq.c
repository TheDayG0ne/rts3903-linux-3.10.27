#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <asm/irq_cpu.h>

void __init arch_init_irq(void)
{
	/* WIP: RTS3903 INTC registers. Stock uses RLX interrupt controller. */
	mips_cpu_irq_init();
}
