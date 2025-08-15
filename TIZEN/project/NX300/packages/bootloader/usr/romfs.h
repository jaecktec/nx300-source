#ifndef __romfs_h__
#define __romfs_h__

typedef struct D4_ROMFILE
{
	char		*r_file1;
	u16		start;
	u32		tg_addr;
	u32		tg_size;
}ROMFILE;

typedef struct D4_ROMFILE_LIST
{
	unsigned char	numList;
	ROMFILE		fileList[MAX_IMAGE_NUMBER];
}ROMFILE_LIST;

typedef enum D4_FLASH_STATE
{
	FLASH_OK,
	FLASH_SUCCESS 			= FLASH_OK,

	FLASH_INIT_GOODBLOCK,
	FLASH_INIT_BADBLOCK,

	FLASH_READ_DISTURBANCE,

	FLASH_ERASE_ERROR,
	FLASH_READ_ERROR,
	FLASH_WRITE_ERROR,

	FLASH_CRITICAL_ERROR,
	FLASH_WR_PROTECT_ERROR,
	FLASH_ILLEGAL_ACCESS,


	FLASH_INIT_FAILURE,
	FLASH_OPEN_FAILURE,
	FLASH_CLOSE_FAILURE,

	FLASH_FILE_ERROR,

	FLASH_RET_MAX 			= 0xFF

}FLASHSTATE;


void InitFs(void);
int Get_RomfileInfo(ROMFILE_LIST *read_rom_txt);

#endif //__romfs_h__
