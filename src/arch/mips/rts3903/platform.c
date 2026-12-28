#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/serial_8250.h>

#include <asm/irq.h>

static struct plat_serial8250_port rts3903_uart_data[] = {
	{
		/* UART0 - ttyS0 */
		.mapbase = 0x18810000,
		.membase = (void __iomem *)0xb8810000,
		.irq = 16 + 12,
		.uartclk = 24000000,
		.iotype = UPIO_MEM32,
		.flags = UPF_BOOT_AUTOCONF | UPF_SKIP_TEST | UPF_FIXED_TYPE | UPF_FIXED_PORT,
		.type = PORT_16550A,
		.regshift = 2,
	},
	{
		/* UART1 - ttyS1 (stock console, QEMU serial_hd(0)) */
		.mapbase = 0x18810100,
		.membase = (void __iomem *)0xb8810100,
		.irq = 16 + 13,
		.uartclk = 24000000,
		.iotype = UPIO_MEM32,
		.flags = UPF_BOOT_AUTOCONF | UPF_SKIP_TEST | UPF_FIXED_TYPE | UPF_FIXED_PORT,
		.type = PORT_16550A,
		.regshift = 2,
	},
	{ },
};

static struct platform_device rts3903_uart = {
	.name = "serial8250",
	.id = PLAT8250_DEV_PLATFORM,
	.dev = {
		.platform_data = rts3903_uart_data,
	},
};

static int __init rts3903_platform_init(void)
{
	return platform_device_register(&rts3903_uart);
}
device_initcall(rts3903_platform_init);
