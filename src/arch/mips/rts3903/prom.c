#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/io.h>
#include <asm/bootinfo.h>
#include <asm/fw/fw.h>

#define RTS3903_UART1_BASE	0xb8810100UL /* phys 0x18810100, KSEG1 */
#define RTS3903_UART_REGSHIFT	2

static inline void uart_write(unsigned int reg, unsigned int val)
{
	__raw_writel(val, (void __iomem *)(RTS3903_UART1_BASE + (reg << RTS3903_UART_REGSHIFT)));
}

static inline unsigned int uart_read(unsigned int reg)
{
	return __raw_readl((void __iomem *)(RTS3903_UART1_BASE + (reg << RTS3903_UART_REGSHIFT)));
}

void prom_putchar(char c)
{
	/* WIP: don't poll THRE (qemu/driver conflicts during bring-up). */
	uart_write(0, c);
}

const char *get_system_type(void)
{
	return "Realtek RTS3903 (RLX4181/Taroko)";
}

void __init plat_mem_setup(void)
{
	/* Memory/args set up in prom_init(); keep empty for now. */
}

void __init prom_init(void)
{
	/* 64MB RAM, single bank. */
	add_memory_region(0, 64 << 20, BOOT_MEM_RAM);

	fw_init_cmdline();
	if (arcs_cmdline[0] == '\0')
		strlcpy(arcs_cmdline, "console=ttyS0,115200n8 lpj=500000", sizeof(arcs_cmdline));
}

void __init prom_free_prom_memory(void)
{
}
