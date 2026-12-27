/*
 * c-rlx4181.c: Realtek Lexra RLX4181/Taroko CPU cache code (minimal).
 * Adapted from rtl8196e reference for 3.10.27 bring-up.
 */
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/mm.h>

#include <asm/bootinfo.h>
#include <asm/cacheflush.h>
#include <asm/cpu.h>
#include <asm/cpu-features.h>
#include <asm/mipsregs.h>
#include <asm/page.h>
#include <asm/pgtable.h>

static unsigned int icache_size = 8 * 1024;
static unsigned int dcache_size = 8 * 1024;
static unsigned int icache_lsize = 16;
static unsigned int dcache_lsize = 16;

static inline void __rlx4181_flush_dcache_internal(void)
{
	unsigned long cctl;

	cctl = read_c0_rlx4181_cctl();
	write_c0_rlx4181_cctl(cctl & (~RLX4181_CCTL_DINVAL));
	write_c0_rlx4181_cctl(cctl | RLX4181_CCTL_DINVAL);
}

static inline void __rlx4181_flush_icache_internal(void)
{
	unsigned long cctl;

	cctl = read_c0_rlx4181_cctl();
	write_c0_rlx4181_cctl(cctl & (~RLX4181_CCTL_IINVAL));
	write_c0_rlx4181_cctl(cctl | RLX4181_CCTL_IINVAL);
}

static void rlx4181___flush_cache_all(void)
{
	unsigned long flags;

	local_irq_save(flags);
	__rlx4181_flush_dcache_internal();
	__rlx4181_flush_icache_internal();
	local_irq_restore(flags);
}

static void rlx4181_flush_cache_all(void)
{
	rlx4181___flush_cache_all();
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
	unsigned long flags;

	local_irq_save(flags);
	__rlx4181_flush_icache_internal();
	local_irq_restore(flags);
}

static void local_rlx4181_flush_data_cache_page(void *addr)
{
	unsigned long flags;

	local_irq_save(flags);
	__rlx4181_flush_dcache_internal();
	local_irq_restore(flags);
}

static void rlx4181_flush_data_cache_page(unsigned long addr)
{
	unsigned long flags;

	local_irq_save(flags);
	__rlx4181_flush_dcache_internal();
	local_irq_restore(flags);
}

static void rlx4181_flush_kernel_vmap_range(unsigned long vaddr, int size)
{
	rlx4181_flush_cache_all();
}

static void rlx4181_dma_cache_wback_inv(unsigned long start, unsigned long size)
{
	unsigned long flags;

	local_irq_save(flags);
	__rlx4181_flush_dcache_internal();
	local_irq_restore(flags);
}

void rlx4181_cache_init(void)
{
	extern void build_clear_page(void);
	extern void build_copy_page(void);

	current_cpu_data.dcache.linesz = dcache_lsize;
	current_cpu_data.icache.linesz = icache_lsize;
	current_cpu_data.dcache.ways = 2;
	current_cpu_data.icache.ways = 2;
	current_cpu_data.dcache.sets =
		dcache_size / (dcache_lsize * current_cpu_data.dcache.ways);
	current_cpu_data.icache.sets =
		icache_size / (icache_lsize * current_cpu_data.icache.ways);

	flush_cache_all		= rlx4181_flush_cache_all;
	__flush_cache_all	= rlx4181___flush_cache_all;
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

	pr_info("Primary instruction cache %ukB, linesize %u bytes.\n",
		icache_size >> 10, icache_lsize);
	pr_info("Primary data cache %ukB, linesize %u bytes.\n",
		dcache_size >> 10, dcache_lsize);

	build_clear_page();
	build_copy_page();
}
