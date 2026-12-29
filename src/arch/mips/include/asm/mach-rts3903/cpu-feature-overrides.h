#ifndef __ASM_MACH_RTS3903_CPU_FEATURE_OVERRIDES_H
#define __ASM_MACH_RTS3903_CPU_FEATURE_OVERRIDES_H

/* RLX4181/Taroko (RTS3903) - minimal bring-up overrides. */
#define cpu_has_tlb		1
#define cpu_has_4kex		1
#define cpu_has_3k_cache	0
#define cpu_has_4k_cache	0
#define cpu_has_tx39_cache	0
#define cpu_has_fpu		0
#define cpu_has_32fpr		0
#define cpu_has_counter		1
#define cpu_has_watch		0
#define cpu_has_divec		0
#define cpu_has_vce		0
#define cpu_has_cache_cdex_p	0
#define cpu_has_cache_cdex_s	0
#define cpu_has_mcheck		0
#define cpu_has_ejtag		0
#define cpu_has_llsc		0
#define cpu_has_mips16		0
#define cpu_has_mdmx		0
#define cpu_has_mips3d		0
#define cpu_has_smartmips	0
#define cpu_has_prefetch	0
#define cpu_has_vint		0
#define cpu_has_veic		0
#define cpu_has_dsp		0
#define cpu_has_dsp2		0
#define cpu_has_mipsmt		0
#define cpu_has_userlocal	0
#define cpu_has_rixi		0
#define cpu_has_micromips	0

#endif /* __ASM_MACH_RTS3903_CPU_FEATURE_OVERRIDES_H */
