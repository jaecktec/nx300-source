#ifndef __params_h__
#define __params_h__

typedef enum BOOT_MODE
{
	COLD_BOOT_NORESUME,
	COLD_BOOT_RESUME,
	BOOTLOADER_SNAPSHOT_BOOT,
	WARM_BOOT,
	BOOT_MODE_MAX
}BOOTMODE;

#define MAX_BADBLOCK		80		/* bad ration : 2%.  1G -> 20blocks, 2G -> 40blocks */
#define MAX_IMAGE_NUMBER	10		/* divided image number */
#define INFO_TBL_SIZE		128		/* Binary info table size  */

typedef enum D4_WINFO
{
	WINFO_NUM_IMG		= 0,
	
	WINFO_IMGLIST			= 1,
	WINFO_IPL_START 		= WINFO_IMGLIST,
	WINFO_IPL_ADDR		= 2,
	WINFO_IPL_SIZE			= 3,

	WINFO_LOADER_START 	= 4,
	WINFO_LOADER_ADDR 	= 5,
	WINFO_LOADER_SIZE 	= 6,

	WINFO_KERNEL_START 	= 7,
	WINFO_KERNEL_ADDR 	= 8,
	WINFO_KERNEL_SIZE 	= 9,

	WINFO_NUM_BBLK		= WINFO_IMGLIST + MAX_IMAGE_NUMBER*3,	//  31
	WINFO_BADLIST			= WINFO_NUM_BBLK + 1,					//  32
	
	WINFO_UNUSEDBLKS		= WINFO_BADLIST + MAX_BADBLOCK, 		// 112
	WINFO_D4_EFUSE_TYPE	= INFO_TBL_SIZE -1,						// 127
	WINFO_MAX				= INFO_TBL_SIZE
} WINFO;


extern int set_param_linux(BOOTMODE bootmode);
extern int cleanup_before_linux(void);
extern int cleanup_before_linux2(void);

#endif //__params_h__
