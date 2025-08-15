#include "typedef.h"
#include "params.h"
#include "memory.h"
#include "cmd_bootss.h"
#include "board_primitive_api.h"
#include "dev_init.h"
#include "BoardConfig.h"
#include "timer.h"
#include "delay_check.h"
#include "nfc.h"
#include <drv/gpio.h>

#ifdef CONFIG_LZO
#include "lzo.h"
#endif /* CONFIG_LZO */

#ifdef CONFIG_SNAPSHOT_CRC
#include "crc32.h"
#endif /* CONFIG_SNAPSHOT_CRC */

#define SECTOR(ofs, page) ((ofs) + PAGE_SIZE * (page))

/* We need to remember how much compressed data we need to read. */
#define LZO_HEADER	sizeof(size_t)

/* Number of pages/bytes we'll compress at one time. */
#define LZO_UNC_PAGES	32
//#define LZO_UNC_PAGES	1024
#define LZO_UNC_SIZE	(LZO_UNC_PAGES * PAGE_SIZE)

/* Number of pages/bytes we need for compressed data (worst case). */
#define LZO_CMP_PAGES	DIV_ROUND_UP(lzo1x_worst_compress(LZO_UNC_SIZE) + \
			             LZO_HEADER, PAGE_SIZE)
#define LZO_CMP_SIZE	(LZO_CMP_PAGES * PAGE_SIZE)

unsigned char *unc = (unsigned char *)CONFIG_SYS_UNC_BASE;
unsigned char *cmp = (unsigned char *)CONFIG_SYS_CMP_BASE;

unsigned int delay_time;
unsigned int check_point[MAX_CHK_CALL_DEPTH];
unsigned int cur_call_depth;

unsigned int ss_size, ss_pages, ss_image_pages;

#ifdef CONFIG_SNAPSHOT_CRC
u32 crc32;
#endif /* CONFIG_SNAPSHOT_CRC */

extern void __jump_to_resume(unsigned int start);

static int io_read_page(unsigned long offset, void *buf)
{
	memcpy(buf, (void*)offset, PAGE_SIZE);
	return 0;
}

#define save_local_var()	({	\
		__s_offset = offset;	\
		__s_error = error;	\
		__s_r	= r;	\
	})

#define restore_local_var()	({	\
		offset = __s_offset;	\
		error = __s_error;	\
		r = __s_r;	\
	})

static int swap_read_page(struct swap_map_handle *handle, unsigned long base, void *buf)
{
	sector_t offset;
	int error = 0, r = 0;
	static sector_t __s_offset;
	static int __s_error, __s_r;

	CHECK_BRANCH {
		CHECK_START_CASE();
#ifdef CONFIG_PARALLELIZATION
		CHECK_CASE(11);
		CHECK_CASE(12);
#endif
		default:
			printf("invalid check point!(%d)\n", GET_CUR_CHK_PNT());
			return CR_INVALID_CHK_PNT;
	}

	if(!handle->cur)
		return COPY_ERROR;
	offset = handle->cur->entries[handle->k];
	if(!offset)
		return COPY_END;

	/* wait for snapshot DMA transfer of the page... */
#ifdef CONFIG_PARALLELIZATION
	CHECK_CALL(11);
	r = nDMA_wait_page(offset);
	CHECK_RET(11,r);
#endif
	if (r == NDMA_FAIL)
		return COPY_ERROR;

	error = io_read_page(SECTOR(base, offset), buf);
	if(error)
		return COPY_ERROR;
	if(++handle->k >= MAP_PAGE_ENTRIES) {
		handle->k = 0;
		offset = handle->cur->next_swap;
		if(!offset)
			return COPY_END;
		handle->cur = SECTOR((void *)base, offset);
#ifdef CONFIG_PARALLELIZATION
		CHECK_CALL(12);
		r = nDMA_wait_page(offset);
		CHECK_RET(12,r);
#endif
		if (r == NDMA_FAIL)
			return COPY_ERROR;
	}
	return COPY_OK;
}

static void set_page_nums(struct swsusp_info *header, int *pages, int *meta)
{
#if 0
	printf("Header dump\n");
	printf("\tsysname: %s\n", header->uts.sysname);
	printf("\tnodename: %s\n", header->uts.nodename);
	printf("\trelease: %s\n", header->uts.release);
	printf("\tversion: %s\n", header->uts.version);
	printf("\tmachine: %s\n", header->uts.machine);
	printf("\tdomain: %s\n", header->uts.domainname);
	printf("\tversion_code: %u\n", header->version_code);
	printf("\tnum_physpages: %lu\n", header->num_physpages);
	printf("\timage_pages: %lu\n", header->image_pages);
	printf("\tpages: %lu\n", header->pages);
	printf("\tsize: %lu\n", header->size);
#endif

	*pages = header->image_pages;
	*meta = header->pages - header->image_pages - 1;
	ss_size = header->size;
	ss_image_pages = header->image_pages;
	ss_pages = header->pages;
}

static int snapshot_write_next(struct pfn_info *pinfo, unsigned char *buf)
{
	unsigned long pfn;

	if(pinfo->cur_pages < pinfo->meta_pages) {
		memcpy(pinfo->base + (pinfo->cur_pages << 12), buf, PAGE_SIZE);
		pinfo->cur_pages++;
	} else {
		pfn = *(pinfo->cur);
		memcpy((char *)(pfn << 12), buf, PAGE_SIZE);
		pinfo->cur++;
	}

	return 0;
}

#undef save_local_var
#undef restore_local_var

#define save_local_var()	({	\
		__s_r = r;	\
		__s_pages = pages;	\
		__s_meta_pages = meta_pages;	\
		__s_offset = offset;	\
		__s_handle = handle;	\
		__s_pinfo = pinfo;	\
		__s_off = off;	\
		__s_unc_len = unc_len;	\
		__s_cmp_len = cmp_len;	\
	})

#define restore_local_var()	({	\
		r = __s_r;	\
		pages = __s_pages;	\
		meta_pages = __s_meta_pages;	\
		offset = __s_offset;	\
		handle = __s_handle;	\
		pinfo = __s_pinfo;	\
		off = __s_off;	\
		unc_len = __s_unc_len;	\
		cmp_len = __s_cmp_len;	\
	})

int g_load_state;
int __copy_image(unsigned long base, unsigned int msec)
{
	int r = 0;
	int pages = 0, meta_pages = 0;
	u32 offset;
	struct swap_map_handle handle = { 0, };
	struct pfn_info pinfo = { 0, };
	size_t off = 0, unc_len = 0, cmp_len = 0;
	static int __s_r;
	static int __s_pages, __s_meta_pages;
	static u32 __s_offset;
	static struct swap_map_handle __s_handle;
	static struct pfn_info __s_pinfo;
	static size_t __s_off, __s_unc_len, __s_cmp_len;

	CHECK_SET(msec);
	CHECK_BRANCH {
		CHECK_START_CASE();
		CHECK_CASE(1);
		CHECK_CASE(2);
		CHECK_CASE(3);
		CHECK_CASE(4);
		CHECK_CASE(5);
		CHECK_CASE(6);
		CHECK_END_CASE();
		default: {
			printf("invalid check point!(%d)\n", GET_CUR_CHK_PNT());
			return CR_INVALID_CHK_PNT;
		}
	}

	offset = ((struct swsusp_header *)base)->image;

	CHECK_CALL(1);
	r = nDMA_wait_page(offset);
	CHECK_RET(1,r);
	if (r == NDMA_FAIL) {
		r = COPY_ERROR; goto out;
	}
	handle.cur = (struct swap_map_page *)SECTOR(base, offset);
	handle.k = 0;

	if(!handle.cur) {
		uart_puts("First map page is NULL\n");
		r = COPY_ERROR; goto out;
	}
	offset = handle.cur->entries[handle.k];
	handle.k++;

	CHECK_CALL(2);
	r = nDMA_wait_page(offset);
	CHECK_RET(2,r);
	if (r == NDMA_FAIL) {
		r = COPY_ERROR; goto out;
	}
	set_page_nums((struct swsusp_info *)SECTOR(base, offset), &pages, &meta_pages);
	//printf("Pages %d, Meta pages %d\n", pages, meta_pages);

	pinfo.meta_pages = meta_pages;
	pinfo.cur_pages = 0;
	pinfo.base = (unsigned char *)CONFIG_SYS_PFN_BASE;
	pinfo.cur = (unsigned long *)CONFIG_SYS_PFN_BASE;

	for(;;) {
		CHECK_CALL(3);
		r = swap_read_page(&handle, base, cmp);
		CHECK_RET(3,r);
		if(r) {
			if(r == COPY_ERROR) {
				uart_puts("Read page error 1: ");
				uart_put_int(r);
				uart_puts("\n");
				goto out;
			}

			//printf("Image read done(r=%d)\n",r);
			g_load_state = COPY_END;
			r = COPY_OK; goto out;
		}

		cmp_len = *(size_t *)cmp;
		if(!cmp_len || cmp_len > lzo1x_worst_compress(LZO_UNC_SIZE)) {
			uart_puts("Invalid LZO compressed length, cmp_len: ");
			uart_put_int((u32)cmp_len);
			uart_puts("\n");
			r = COPY_ERROR; goto out;
		}

		for(off = PAGE_SIZE; off < LZO_HEADER + cmp_len; off += PAGE_SIZE) {
			CHECK_CALL(4);
			r = swap_read_page(&handle, base, cmp + off);
			CHECK_RET(4,r);
			if(r) {
				uart_puts("Read page error 2: ");
				uart_put_int(r);
				uart_puts("\n");
				r = COPY_ERROR; goto out;
			}
		}

		unc_len = LZO_UNC_SIZE;
		CHECK_CALL(5);
		r = lzo1x_decompress_safe(cmp + LZO_HEADER, cmp_len,
		                          unc, &unc_len);
	
		CHECK_RET(5,r);
		if(r < 0) {
			uart_puts("LZO decompression failed, r=");
			uart_put_int(r);
			uart_puts("\n");
			r = COPY_ERROR; goto out;
		}

		if (!unc_len ||
		    unc_len > LZO_UNC_SIZE ||
		    unc_len & (PAGE_SIZE - 1)) {
			uart_puts("Invalid LZO uncompressed length\n");
			r = COPY_ERROR; goto out;
		}

#ifdef CONFIG_SNAPSHOT_CRC
		crc32 = crc32_le(crc32, unc, unc_len);
#endif /* CONFIG_SNAPSHOT_CRC */

		for(off = 0; off < unc_len; off += PAGE_SIZE) {
			CHECK(6);
			r = snapshot_write_next(&pinfo, unc + off);
			if(r) {
				uart_puts("PFN is mismatched\n");
				r = COPY_ERROR; goto out;
			}
		}
	}

out:
	CHECK_END();
#if 0
	if (r == 0)
		printf("copy done(r=%d)\n", r);
	else
		printf("copy error(r=%d)\n", r);
#endif
	return r;
}

/* This function should be called when interrupt is enabled, 
	before timer initialization for linux */
#ifdef CONFIG_PARALLELIZATION
void
copy_image_mdelay(unsigned long base, unsigned int msec)
{
	int ret;
	ret = __copy_image(base, msec);
	if (ret == COPY_ERROR)
		g_load_state = COPY_ERROR;
}
#else
void
copy_image_mdelay(unsigned long base, unsigned int msec)
{
	__mdelay(msec);
}
#endif

int
copy_image(unsigned long base)
{
	int ret;
	ret = __copy_image(base, 0);
	if (ret == COPY_ERROR)
		g_load_state = COPY_ERROR;
	return ret;
}

void
drime4_dev_init(struct swsusp_header *sw_hdr)
{
	/* platform device initialization */
	//drime4_init_cache();
	//drime4_init_irq();
	//drime4_timer_init();
	drime4_mlcd_1_pcon_set();
	drime4_mlcd_1_panel_init();
	drime4_melfas_ts_init();

	drime4_d4es_init();
	drime4_adc_init();
	drime4_pwm_init();
	drime4_gpio_init();
	drime4_spi_init();
	drime4_keys_init();
#ifdef CONFIG_DRIME4_REAL_BOARD
	drime4_keys_polled_init();
#endif
	drime4_i2c_init();
	drime4_muic();
	drime4_d4_dr_init();
//	drime4_sensor_init();
	drime4_nx_lens_comm_init();
	drime4_bma222_init();
	drime4_str_ctrl_init();
	drime4_wm8994_i2c_init();
//	r2051k02_rtc_alarm_irq_clear();
	drime4_nand_init();
	//drime4_ss_udc_modinit();		//to do_boot_kernel()	
#if ! defined(_CONTROL_PMU_)
	drime4_pp_core_init();
	drime4_pp_ssif_init();
	drime4_ipcs_init();
	drime4_ipcm_init();
//	drime4_cmos_aquila_init();
	drime4_ep_init();
	drime4_jpeg_init();
	drime4_bayer_init();
	drime4_mfc_init();
#else
//	drime4_pp_core_init();
	drime4_pp_ssif_init();
//	drime4_ipcs_init();
//	drime4_ipcm_init();
//	drime4_cmos_aquila_init();
	drime4_ep_init();
//	drime4_jpeg_init();
//	drime4_bayer_init();
//	drime4_mfc_init();
#endif
	drime4_sdmmc_init(sw_hdr->sdmmc_dma);
	drime4_sdio_init(sw_hdr->sdio_dma);
	drime4_i2s_init();
	//drime4_init(sw_hdr);		//to do_boot_kernel()
	drime4_vfp_init();
}

void jump_to_resume(unsigned int start)
{
	unsigned long zero = 0;
	unsigned long dac;
	unsigned long ttb;
	unsigned long ttb1;
	unsigned long ctl;

#if defined(DRAM_START_ADDR)
	ttb = DRAM_START_ADDR + 0x4000;
#else
#error "need SDRAM base address..."
#endif

#if 0
	printf("Jumping to kernel resume point : 0x%x\n", start);
	printf("pte 0x%x: 0x%x\n", ttb + 0x3008, *(unsigned int *)(ttb + 0x3008));
	printf("pte 0x%x: 0x%x\n", ttb + 0x3120, *(unsigned int *)(ttb + 0x3120));
#endif

//	*(unsigned int *)0xc0007120 = 0xC4800C0E;
	dac = 0x17;
	ttb1 = 0x19; // TTB_C | TTB_RGN_OC_WB
	ctl = 0x10C53C7D;

	__jump_to_resume(start);

	asm volatile ("mcr p15, 0, %0, c8, c7, 0" : : "r"(zero));
	asm volatile ("mcr p15, 0, %0, c2, c0, 2" : : "r"(zero));
	asm volatile ("mcr p15, 0, %0, c2, c0, 1" : : "r"(ttb1));
	asm volatile ("mcr p15, 0, %0, c3, c0, 0" : : "r"(dac));
	asm volatile ("mcr p15, 0, %0, c2, c0, 0" : : "r"(ttb));
	asm volatile ("mcr p15, 0, %0, c1, c0, 0" : : "r"(ctl));

    asm volatile ("mov r0, r0");
    asm volatile ("mov r0, r0");
    asm volatile ("mov r0, r0");
    asm volatile ("mov r0, r0");
    asm volatile ("mov r0, r0");
    asm volatile ("mov r0, r0");
    asm volatile ("mov r0, r0");
    asm volatile ("mov r0, r0");
    asm volatile ("mov r0, r0");
    asm volatile ("mov r0, r0");

	asm ("mov r0, r0");
	asm ("mov pc, %0" : : "r"(start));
}

/* 	initialize global variables	 */
void
copy_image_init(void)
{
	timer_counting = 0;
	CHECK_INIT();
}


