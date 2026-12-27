/*
 * Realtek Lexra RLX4181 cache support (RTS3903 bring-up, WIP).
 * Adapted from linux-rtl8196e reference (c-rlx4181.c).
 */
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/mm.h>
#include <linux/sched.h>

#include <asm/bootinfo.h>
#include <asm/cpu.h>
#include <asm/cpu-features.h>
#include <asm/cacheflush.h>
#include <asm/page.h>
#include <asm/mipsregs.h>
#include <asm/r4kcache.h>

static inline void __rlx4181_flush_dcache_internal(void)
{
	unsigned long cctl;

	cctl = read_c0_cctl();
	write_c0_cctl(cctl & ~(1UL << 0)); /* DINVAL off */
	__asm__ __volatile__("nop;nop;nop;nop;nop;nop");
	write_c0_cctl(cctl | (1UL << 0));  /* DINVAL on */
	__asm__ __volatile__("nop;nop;nop;nop;nop;nop");
}

static inline void __rlx4181_flush_icache_internal(void)
{
	unsigned long cctl;

	cctl = read_c0_cctl();
	write_c0_cctl(cctl & ~(1UL << 1)); /* IINVAL off */
	__asm__ __volatile__("nop;nop;nop;nop;nop;nop");
	write_c0_cctl(cctl | (1UL << 1));  /* IINVAL on */
	__asm__ __volatile__("nop;nop;nop;nop;nop;nop");
}

static void rlx4181_flush_dcache_all(void)
{
	unsigned long flags;
	local_irq_save(flags);
	__rlx4181_flush_dcache_internal();
	local_irq_restore(flags);
}

static void rlx4181_flush_icache_all(void)
{
	unsigned long flags;
	local_irq_save(flags);
	__rlx4181_flush_icache_internal();
	local_irq_restore(flags);
}

static void rlx4181_flush_cache_all(void)
{
	unsigned long flags;
	local_irq_save(flags);
	__rlx4181_flush_dcache_internal();
	__rlx4181_flush_icache_internal();
	local_irq_restore(flags);
}

static void rlx4181_flush_cache_mm(struct mm_struct *mm)
{
	rlx4181_flush_cache_all();
}

static void rlx4181_flush_cache_range(struct vm_area_struct *vma,
				      unsigned long start, unsigned long end)
{
	rlx4181_flush_cache_all();
}

static void rlx4181_flush_cache_page(struct vm_area_struct *vma,
				     unsigned long addr, unsigned long pfn)
{
	rlx4181_flush_cache_all();
}

static void rlx4181_flush_icache_range(unsigned long start, unsigned long end)
{
	rlx4181_flush_icache_all();
}

static void local_rlx4181_flush_data_cache_page(void *addr)
{
	rlx4181_flush_dcache_all();
}

static void rlx4181_flush_data_cache_page(unsigned long addr)
{
	rlx4181_flush_dcache_all();
}

static void rlx4181_flush_kernel_vmap_range(unsigned long vaddr, int size)
{
	rlx4181_flush_cache_all();
}

static void rlx4181_dma_cache_wback_inv(unsigned long start, unsigned long size)
{
	rlx4181_flush_dcache_all();
}

void rlx4181_cache_init(void)
{
	extern void build_clear_page(void);
	extern void build_copy_page(void);

	flush_cache_all		= rlx4181_flush_cache_all;
	__flush_cache_all	= rlx4181_flush_cache_all;
	flush_cache_mm		= rlx4181_flush_cache_mm;
	flush_cache_range	= rlx4181_flush_cache_range;
	flush_cache_page	= rlx4181_flush_cache_page;
	flush_icache_range	= rlx4181_flush_icache_range;
	local_flush_icache_range = rlx4181_flush_icache_range;

	__flush_kernel_vmap_range = rlx4181_flush_kernel_vmap_range;

	local_flush_data_cache_page = local_rlx4181_flush_data_cache_page;
	flush_data_cache_page	= rlx4181_flush_data_cache_page;

	_dma_cache_wback_inv	= rlx4181_dma_cache_wback_inv;
	_dma_cache_wback	= rlx4181_dma_cache_wback_inv;
	_dma_cache_inv		= rlx4181_dma_cache_wback_inv;

	current_cpu_data.dcache.linesz = 16;
	current_cpu_data.icache.linesz = 16;

	build_clear_page();
	build_copy_page();
}
