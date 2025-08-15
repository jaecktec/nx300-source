#ifndef _CMD_BOOTSS_H_
#define _CMD_BOOTSS_H_

#define PAGE_SIZE       4096
#define SWSUSP_SIG      "S1SUSPEND"

typedef enum
{
	COPY_OK,
	COPY_ERROR,
	COPY_END,
	COPY_GOING = COPY_OK
} image_copy_state;

typedef unsigned long long sector_t;

struct swsusp_header {
	char reserved[PAGE_SIZE - 20 - sizeof(sector_t) - sizeof(int) - sizeof(long) * 8];
	unsigned long ep0_trb_dma;
	unsigned long ctrl_buff_dma;
	unsigned long event_buff_dma;
	unsigned long sdio_dma;
	unsigned long sdmmc_dma;
	long    image_tail;
	unsigned long resume; /* add for snapshot boot */
	u32 crc32;
	sector_t image;
	unsigned int flags;     /* Flags to pass to the "boot" kernel */
	char    orig_sig[10];
	char    sig[10];
} __attribute__((packed));

#define MAP_PAGE_ENTRIES        (PAGE_SIZE / sizeof(sector_t) - 1)
struct swap_map_page {
	sector_t entries[MAP_PAGE_ENTRIES];
	sector_t next_swap;
};

struct swap_map_handle {
	struct swap_map_page *cur;
	sector_t cur_swap;
	unsigned int k;
};

struct new_utsname {
	char sysname[65];
	char nodename[65];
	char release[65];
	char version[65];
	char machine[65];
	char domainname[65];
};

struct swsusp_info {
	struct new_utsname      uts;
	u32                     version_code;
	unsigned long           num_physpages;
	int                     cpus;
	unsigned long           image_pages;
	unsigned long           pages;
	unsigned long           size;
} __attribute__((aligned(PAGE_SIZE)));

struct pfn_info {
	int meta_pages;
	int cur_pages;
	unsigned char *base;
	unsigned long *cur;
};

static inline int check_sig(struct swsusp_header *sh)
{
	return !!memcmp(SWSUSP_SIG, sh->sig, 10);
}

#ifdef CONFIG_SNAPSHOT_CRC
static inline int check_crc(struct swsusp_header *sw_hdr, u32 crc32)
{
	return sw_hdr->crc32 != crc32;
}
#endif /* CONFIG_SNAPSHOT_CRC */

extern void drime4_dev_init(struct swsusp_header *sw_hdr);
extern void copy_image_init(void);
extern void copy_image_mdelay(unsigned long base, unsigned int msec);
extern int copy_image(unsigned long base);
extern void jump_to_resume(unsigned int start);

#endif

