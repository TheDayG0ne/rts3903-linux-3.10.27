#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/io.h>

#include <asm/irq_cpu.h>
#include <asm/mipsregs.h>

#define RTS3903_INTC_BASE	0xb8003000UL /* phys 0x18003000 */
#define INTC_GIMR		0x00
#define INTC_GISR		0x04

#define RTS3903_IRQ_TIMER0	8
#define RTS3903_INTC_IRQ_BASE	16

static inline u32 intc_read(u32 reg)
{
	return __raw_readl((void __iomem *)(RTS3903_INTC_BASE + reg));
}

static inline void intc_write(u32 reg, u32 val)
{
	__raw_writel(val, (void __iomem *)(RTS3903_INTC_BASE + reg));
}

static void rts3903_intc_ack(struct irq_data *d)
{
	intc_write(INTC_GISR, BIT(d->irq - RTS3903_INTC_IRQ_BASE));
}

static void rts3903_intc_mask(struct irq_data *d)
{
	u32 gimr = intc_read(INTC_GIMR);
	gimr &= ~BIT(d->irq - RTS3903_INTC_IRQ_BASE);
	intc_write(INTC_GIMR, gimr);
}

static void rts3903_intc_unmask(struct irq_data *d)
{
	u32 gimr = intc_read(INTC_GIMR);
	gimr |= BIT(d->irq - RTS3903_INTC_IRQ_BASE);
	intc_write(INTC_GIMR, gimr);
}

static struct irq_chip rts3903_intc_chip = {
	.name		= "RTS3903-INTC",
	.irq_ack	= rts3903_intc_ack,
	.irq_mask	= rts3903_intc_mask,
	.irq_mask_ack	= rts3903_intc_ack,
	.irq_unmask	= rts3903_intc_unmask,
};

asmlinkage void plat_irq_dispatch(void)
{
	unsigned int pending = read_c0_status() & read_c0_cause() & ST0_IM;
	unsigned int intc_status;

	if (pending & CAUSEF_IP2) {
		intc_status = intc_read(INTC_GISR) & intc_read(INTC_GIMR);
		if (intc_status & BIT(RTS3903_IRQ_TIMER0)) {
			do_IRQ(RTS3903_INTC_IRQ_BASE + RTS3903_IRQ_TIMER0);
			return;
		}
		if (intc_status) {
			do_IRQ(RTS3903_INTC_IRQ_BASE + __ffs(intc_status));
			return;
		}
	}

	if (pending & CAUSEF_IP7)
		do_IRQ(MIPS_CPU_IRQ_BASE + 7);

	/* Spurious: ack nothing. */
}

void __init arch_init_irq(void)
{
	int i;

	mips_cpu_irq_init();

	for (i = RTS3903_INTC_IRQ_BASE; i < RTS3903_INTC_IRQ_BASE + 32; i++)
		irq_set_chip_and_handler(i, &rts3903_intc_chip, handle_level_irq);

	/* Mask/clear all INTC sources initially. */
	intc_write(INTC_GIMR, 0);
	intc_write(INTC_GISR, 0xffffffff);
}
