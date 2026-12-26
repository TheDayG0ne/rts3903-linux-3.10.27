#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <asm/bootinfo.h>

const char *get_system_type(void)
{
	return "Realtek RTS3903 (RLX4181/Taroko)";
}

void __init prom_init(void)
{
	/* WIP: parse bootargs from U-Boot/fw_passed_dtb. */
}

void __init prom_free_prom_memory(void)
{
}
