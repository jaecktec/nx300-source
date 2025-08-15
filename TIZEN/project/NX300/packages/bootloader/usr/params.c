
#include "typedef.h"
#include "params.h"
#include "config.h"
#include "interrupts.h"
#include "nfc.h"

#include "memory.h"
#include "string_utils.h"
#include "board_primitive_api.h"
#include "version_information.h"

/* DRAM Base */
#define CONFIG_SYS_DRAM_BASE		0xC0000000

/* Text Base */
#define CONFIG_SYS_TEXT_BASE		0xC4800000

#define CONFIG_NR_DRAM_BANKS	1
#define PHYS_DRAM_1		CONFIG_SYS_DRAM_BASE	
#define PHYS_DRAM_1_SIZE	(512 << 20)		/* 512 MB in Bank #0 */



typedef struct bd_info {
    int				bi_baudrate;	/* serial console baudrate */
    unsigned long	bi_ip_addr;		/* IP Address */
    ulong	        bi_arch_number;	/* unique id for this board */
    ulong	        bi_boot_params;	/* where this board expects params */
    struct							/* RAM configuration */
    {
	ulong start;
	ulong size;
    }			bi_dram[CONFIG_NR_DRAM_BANKS];
} bd_t;


struct tag_header {
	u32 size;
	u32 tag;
};


/* The list must start with an ATAG_CORE node */
#define ATAG_CORE	0x54410001
struct tag_core {
	u32 flags;		/* bit 0 = read-only */
	u32 pagesize;
	u32 rootdev;
};


/* it is allowed to have multiple ATAG_MEM nodes */
#define ATAG_MEM	0x54410002
struct tag_mem32 {
	u32	size;
	u32	start;	/* physical start address */
};


/* VGA text type displays */
#define ATAG_VIDEOTEXT	0x54410003
struct tag_videotext {
	u8		x;
	u8		y;
	u16		video_page;
	u8		video_mode;
	u8		video_cols;
	u16		video_ega_bx;
	u8		video_lines;
	u8		video_isvga;
	u16		video_points;
};


/* describes how the ramdisk will be used in kernel */
#define ATAG_RAMDISK	0x54410004
struct tag_ramdisk {
	u32 flags;	/* bit 0 = load, bit 1 = prompt */
	u32 size;	/* decompressed ramdisk size in _kilo_ bytes */
	u32 start;	/* starting block of floppy-based RAM disk image */
};


/* describes where the compressed ramdisk image lives (virtual address) */
/*
 * this one accidentally used virtual addresses - as such,
 * its depreciated.
 */
#define ATAG_INITRD	0x54410005

/* describes where the compressed ramdisk image lives (physical address) */
#define ATAG_INITRD2	0x54420005
struct tag_initrd {
	u32 start;	/* physical start address */
	u32 size;	/* size of compressed ramdisk image in bytes */
};


/* board serial number. */
#define ATAG_SERIAL	0x54410006
struct tag_serialnr {
	u32 low;
	u32 high;
};


/* board revision */
#define ATAG_REVISION	0x54410007
struct tag_revision {
	u32 rev;
};


#define ATAG_CMDLINE	0x54410009
struct tag_cmdline {
	char	cmdline[1];	/* this is the minimum size */
};

#define ATAG_VIDEOLFB	0x54410008
struct tag_videolfb {
	u16		lfb_width;
	u16		lfb_height;
	u16		lfb_depth;
	u16		lfb_linelength;
	u32		lfb_base;
	u32		lfb_size;
	u8		red_size;
	u8		red_pos;
	u8		green_size;
	u8		green_pos;
	u8		blue_size;
	u8		blue_pos;
	u8		rsvd_size;
	u8		rsvd_pos;
};

#define ATAG_ACORN	0x41000101
struct tag_acorn {
	u32 memc_control_reg;
	u32 vram_pages;
	u8 sounddefault;
	u8 adfsdrives;
};

#define ATAG_MEMCLK	0x41000402
struct tag_memclk {
	u32 fmemclk;
};

/* The list ends with an ATAG_NONE node. */
#define ATAG_NONE	0x00000000

struct tag {
	struct tag_header hdr;
	union {
		struct tag_core		core;
		struct tag_mem32	mem;
		struct tag_videotext	videotext;
		struct tag_ramdisk	ramdisk;
		struct tag_initrd	initrd;
		struct tag_serialnr	serialnr;
		struct tag_revision	revision;
		struct tag_videolfb	videolfb;
		struct tag_cmdline	cmdline;

		/*
		 * Acorn specific
		 */
		struct tag_acorn	acorn;

		/*
		 * DC21285 specific
		 */
		struct tag_memclk	memclk;
	} u;
};

#define tag_size(type)	((sizeof(struct tag_header) + sizeof(struct type)) >> 2)
#define tag_next(t)	((struct tag *)((u32 *)(t) + (t)->hdr.size))

static struct tag *params;

static void setup_start_tag(struct tag *prm)
{
	prm->hdr.tag = ATAG_CORE;
	prm->hdr.size = tag_size(tag_core);

	prm->u.core.flags = 0;
	prm->u.core.pagesize = 0;
	prm->u.core.rootdev = 0;

//	prm = tag_next(prm);
}

static void setup_memory_tags(struct tag *prm)
{
	int i;

	for (i = 0; i < CONFIG_NR_DRAM_BANKS; i++) {
		prm->hdr.tag = ATAG_MEM;
		prm->hdr.size = tag_size (tag_mem32);

		prm->u.mem.start = PHYS_DRAM_1;
		prm->u.mem.size = PHYS_DRAM_1_SIZE;
		//	prm = tag_next(prm);
	}
}

/*static void setup_ramfs_tags(struct tag *prm)
{
	prm->hdr.tag = ATAG_RAMDISK;
	prm->hdr.size = tag_size(tag_ramdisk);

	prm->u.ramdisk.flags = 0;
	prm->u.ramdisk.size = 19132416;
	prm->u.ramdisk.start = 0;
}

static void setup_initrd_tags(struct tag *prm)
{
	prm->hdr.tag = ATAG_INITRD2;
	prm->hdr.size = tag_size(tag_initrd);

	prm->u.initrd.start = 0xC;
	prm->u.initrd.size = 8056832;
}*/

static char *rootfs_partition_size(unsigned int nBadBlks) {
	char *size_str;

	switch (nBadBlks) {
		case 0: size_str = "409600k"; break;
		case 1: size_str = "409728k"; break;
		case 2: size_str = "409856k"; break;
		case 3: size_str = "409984k"; break;
		case 4: size_str = "410112k"; break;
		case 5: size_str = "410240k"; break;
		case 6: size_str = "410368k"; break;
		case 7: size_str = "410496k"; break;
		default:
			uart_puts("Out of range bad block count (rootfs): ");
			uart_put_int(nBadBlks);
			while(1);
	}

	return size_str;
}

static char *cachelist_partition_size(unsigned int nBadBlks) {
	char *size_str;

	switch (nBadBlks) {
		case 0: size_str = "20480k"; break;
		case 1: size_str = "20352k"; break;
		case 2: size_str = "20224k"; break;
		case 3: size_str = "20096k"; break;
		case 4: size_str = "19968k"; break;
		case 5: size_str = "19840k"; break;
		case 6: size_str = "19712k"; break;
		case 7: size_str = "19584k"; break;
		default:
			uart_puts("Out of range bad block count (cachelist): ");
			uart_put_int(nBadBlks);
			while(1);
	}

	return size_str;
}

static char *guard_partition_size(unsigned int nBadBlks) {
	char *size_str;

	switch (nBadBlks) {
		case 0: size_str = "128k"; break;
		case 1: size_str = "256k"; break;
		case 2: size_str = "384k"; break;
		case 3: size_str = "512k"; break;
		case 4: size_str = "640k"; break;
		case 5: size_str = "768k"; break;
		case 6: size_str = "896k"; break;
		case 7: size_str = "1m"; break;
		default:
			uart_puts("Out of range bad block count (guard): ");
			uart_put_int(nBadBlks);
			while(1);
	}

	return size_str;
}

static void setup_commandline_tag(struct tag *prm, BOOTMODE bootmode)
{
	char *cmd;
	char *rootfs_str;
	char *cachelist_str;
	char *guard_str;
	unsigned int nNewBlks, nNewPbn, nBadBlks;

	nNewBlks = Find_GoodBlks(NAND_CL_BASE_BLK, CONFIG_NAND_SZ_BAD_MAX, &nNewPbn);
	nBadBlks = nNewPbn - NAND_CL_BASE_BLK;
	if (!nNewBlks || nBadBlks > CONFIG_NAND_SZ_BAD_MAX) {
		uart_puts("Too many contiguous bad blocks in cache list partition start: ");
		uart_put_int(nBadBlks);
		while(1);
	}

	rootfs_str = rootfs_partition_size(nBadBlks);
	cachelist_str = cachelist_partition_size(nBadBlks);

	nNewBlks = Find_GoodBlks(NAND_SS_BASE_BLK, CONFIG_NAND_SZ_BAD_MAX, &nNewPbn);
	nBadBlks = nNewPbn - NAND_SS_BASE_BLK;
	if (!nNewBlks || nBadBlks > CONFIG_NAND_SZ_BAD_MAX) {
		uart_puts("Too many contiguous bad blocks in snapshot partition start: ");
		uart_put_int(nBadBlks);
		while(1);
	}

	guard_str = guard_partition_size(nBadBlks);

#if 0
	uart_put_int(nBadBlks);
	uart_puts(" bad blocks from snapshot partition start found\n");
	uart_puts("Guard partition size become ");
	uart_puts(size_str);
	uart_puts("\n");
#endif

#if defined(CONFIG_DNLOADER)
	cmd ="console=ttyAMA0,115200n8 mem=512M "\
		NAND_PARTITION_1;
#elif defined(CONFIG_T32)
	cmd = "root=ubi0!rootdir rootfstype=ubifs "\
		"rootflags=bulk_read,no_chk_data_crc ubi.mtd=4 "\
		"console=ttyAMA0,115200n8 mem=512M "\
		NAND_PARTITION_1;
#else
	if (bootmode == COLD_BOOT_NORESUME) {
		cmd = "root=ubi0!rootdir rootfstype=ubifs "\
			"rootflags=bulk_read,no_chk_data_crc ubi.mtd=4 "\
			"noresume "\
			"console=ttyAMA0,115200n8 mem=512M "\
			NAND_PARTITION_1;
	} else {
		cmd = "root=ubi0!rootdir rootfstype=ubifs "\
			"rootflags=bulk_read,no_chk_data_crc ubi.mtd=4 "\
			"console=ttyAMA0,115200n8 mem=512M "\
			NAND_PARTITION_1;
	}
#endif
	char *p = prm->u.cmdline.cmdline;

	strcpy(p, cmd);
	strcat(p, rootfs_str);
	strcat(p, NAND_PARTITION_2);
	strcat(p, cachelist_str);
	strcat(p, NAND_PARTITION_3);
	strcat(p, guard_str);
	strcat(p, NAND_PARTITION_4);

	prm->hdr.tag = ATAG_CMDLINE;
	prm->hdr.size =
		(sizeof (struct tag_header) + strlen(p) + 1 + 4) >> 2;
}

static void setup_end_tag(struct tag *prm)
{
	prm->hdr.tag = ATAG_NONE;
	prm->hdr.size = 0;
}

#ifdef CONFIG_PNLBL
static void cache_flush(void)
{
	asm ("mcr p15, 0, %0, c7, c5, 0": :"r" (0));
}
#endif

/*
 * CR1 bits (CP#15 CR1)
 */
#define CR_M	(1 << 0)	/* MMU enable				*/
#define CR_C	(1 << 2)	/* Dcache enable			*/
#define CR_I	(1 << 12)	/* Icache enable			*/

extern unsigned int get_cr(void);
extern void set_cr(unsigned int val);
extern void _nop(void);
extern void _dsb(void);
extern void _dmb(void);
extern void v7_flush_cache_all(void);
extern void cache_flush2(void);
extern void l2_cache_disable(void);
extern void l2_cache_enable(void);
extern void invalidate_dcache(u32 val);

void flush_cache (unsigned long dummy1, unsigned long dummy2)
{
	v7_flush_cache_all();
	return;
}

static void cp_delay (void)
{
	volatile int i;

	/* copro seems to need some delay between reading and writing */
	for (i = 0; i < 100; i++)
		_nop();
	_dmb();
}

/* cache_bit must be either CR_I or CR_C */
static void cache_disable2(u32 cache_bit)
{
	u32 reg;

	if (cache_bit == CR_C) {
		/* if cache isn;t enabled no need to disable */
		reg = get_cr();
		if ((reg & CR_C) != CR_C)
			return;
		/* if disabling data cache, disable mmu too */
		cache_bit |= CR_M;
		flush_cache(0, ~0);
	}
	reg = get_cr();
	cp_delay();
	set_cr(reg & ~cache_bit);
}

int disable_interrupts2 (void)
{
	return 0;
}

void icache_disable(void)
{
	cache_disable2(CR_I);
}

void dcache_disable(void)
{
	cache_disable2(CR_C);
}

unsigned int drime4_cpu_id = 0xDE4;

u32 get_device_type(void)
{
	return drime4_cpu_id;
}

#ifdef CONFIG_PNLBL
int cleanup_before_linux(void)
{
	unsigned int i;

	/*
	 * this function is called just before we call linux
	 * it prepares the processor for linux
	 *
	 * we turn off caches etc ...
	 */
	disable_interrupts();

	/* turn off I/D-cache */
	icache_disable();
	dcache_disable();

	/* invalidate I-cache */
	cache_flush();

#ifndef CONFIG_L2_OFF
	/* turn off L2 cache */
	l2_cache_disable();
	/* invalidate L2 cache also */
	invalidate_dcache(get_device_type());
#endif
	i = 0;
	/* mem barrier to sync up things */
	asm("mcr p15, 0, %0, c7, c10, 4": :"r"(i));

#ifndef CONFIG_L2_OFF
	l2_cache_enable();
#endif

	return 0;
}
#else
int cleanup_before_linux2(void)
{
	/*
	 * this function is called just before we call linux
	 * it prepares the processor for linux
	 *
	 * we turn off caches etc ...
	 */
	disable_interrupts2();

	/* turn off I/D-cache */
	icache_disable();
	dcache_disable();

	/* invalidate I-cache */
	cache_flush2();

#ifndef CONFIG_L2_OFF
	/* turn off L2 cache */
	l2_cache_disable();
	/* invalidate L2 cache also */
	invalidate_dcache(get_device_type());
#endif
	/* mem barrier to sync up things */
	_dsb();

#ifndef CONFIG_L2_OFF
	l2_cache_enable();
#endif

	return 0;
}
#endif

int set_param_linux(BOOTMODE bootmode)
{
	int	machid = 0xfffe;
	void	(*theKernel)(int zero, int arch, unsigned int prms);

	params = (struct tag *)0xc0000100;
	setup_start_tag(params);
	params = tag_next(params);
	setup_memory_tags(params);
	params = tag_next(params);
	//setup_ramfs_tags(params);
	//params = tag_next(params);
	//setup_initrd_tags(params);
	//params = tag_next(params);
	setup_commandline_tag(params, bootmode);
	params = tag_next(params);
	setup_end_tag(params);
	params = tag_next(params);
	
	theKernel = (void (*)(int, int, unsigned int))0xc0008000;

#ifdef CONFIG_PNLBL
	cleanup_before_linux();
#else
	cleanup_before_linux2();
#endif

	SW_DBG_P0_LOW();
	theKernel (0, machid, (unsigned int)0xc0000100);
	return 0;
}

