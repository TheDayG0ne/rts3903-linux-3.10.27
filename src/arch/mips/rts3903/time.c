#include <linux/init.h>
#include <linux/clockchips.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/io.h>

#include <asm/time.h>

#define RTS3903_TIMER_BASE	0xb8003100UL /* phys 0x18003100 */
#define RTS3903_TCCNR		0x10
#define RTS3903_TCIR		0x14
#define RTS3903_TC0IP		BIT(29)

#define RTS3903_INTC_IRQ_BASE	16
#define RTS3903_IRQ_TIMER0	8

static inline void __maybe_unused timer_write(u32 reg, u32 val)
{
	__raw_writel(val, (void __iomem *)(RTS3903_TIMER_BASE + reg));
}

static irqreturn_t __maybe_unused rts3903_timer_interrupt(int irq, void *dev_id)
{
	struct clock_event_device *cd = dev_id;

	/* Ack TC0 pending in timer controller (qemu model). */
	timer_write(RTS3903_TCIR, RTS3903_TC0IP);

	cd->event_handler(cd);
	return IRQ_HANDLED;
}

static struct clock_event_device __maybe_unused rts3903_clockevent = {
	.name		= "rts3903-timer0",
	.features	= CLOCK_EVT_FEAT_PERIODIC,
	.rating		= 300,
	.irq		= RTS3903_INTC_IRQ_BASE + RTS3903_IRQ_TIMER0,
};

/* WIP: timer disabled until qemu IRQ model matches RTS3903.
static struct irqaction rts3903_timer_irqaction = {
	.handler	= rts3903_timer_interrupt,
	.flags		= IRQF_PERCPU | IRQF_TIMER,
	.name		= "rts3903-timer0",
	.dev_id		= &rts3903_clockevent,
};
*/

void __init plat_time_init(void)
{
	/* No CP0 counter on RLX4181; use SoC timer stub. */
	mips_hpt_frequency = 250000000;

	/* WIP: keep timer IRQ disabled until qemu IRQ model matches RTS3903. */
	/* clockevents_config_and_register(&rts3903_clockevent, 100, 0x1, 0xffff);
	setup_irq(rts3903_clockevent.irq, &rts3903_timer_irqaction);
	timer_write(RTS3903_TCCNR, 0x00010001);
	timer_write(RTS3903_TCIR, 0x20000000); */
}
