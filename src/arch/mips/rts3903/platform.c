#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/serial_8250.h>

static struct plat_serial8250_port rts3903_uart_data[] = {
	{
		/* WIP: base address placeholder; stock console is ttyS1@115200 */
		.membase = (void __iomem *)0xb8102000,
		.mapbase = 0x18102000,
		.irq = 0,
		.uartclk = 25000000,
		.iotype = UPIO_MEM,
		.flags = UPF_BOOT_AUTOCONF | UPF_SKIP_TEST,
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
