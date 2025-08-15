#include "typedef.h"
#include "BoardConfig.h"
#include "diskio.h"
#include "tff.h"
#include "romfs.h"
#include "memory.h"
#include "board_primitive_api.h"

static FATFS fatfs[1];
static BYTE FS_Buff[4096];
static char tmp_rfile1[MAX_IMAGE_NUMBER][MAX_TXT_FILENAME];

/* string_to_digit  */
static inline unsigned int string_to_digit(unsigned char *str)
{
    unsigned int param = 0;

    for (;*str != '\0'; str++)
    {
        param *= 10;
        if (*str >= '0' && *str <= '9')
        {
            param += *str - '0';
        }
        else
        {
            return -1;
        }
    }

    return param;
}

void InitFs(void)
{
	f_mount(MMC0, &fatfs[MMC0]);
}

/******************************************************************************/
/* filename(8+1+3)), start_block(0~99999), target_addr(0xC0000400), file_size(byte) */
/******************************************************************************/
int Get_RomfileInfo(ROMFILE_LIST *read_rom_txt)
{
	FIL 	fsrc;
	char 	*ptr;
	u32 	br ;
	int 	ret;

	u32 	i,j,cnt,tmp=0;
	u8 	list = 0;

	/* rom_txt_t tmp_rom_file; */

	/* char 	tmp_rfile1[MAX_IMAGE_NUMBER][MAX_TXT_FILENAME];*/
	char 	tmp_start[MAX_TXT_BLKNUM] ={0,0,0,0,0};
	char 	tmp_tgsize[MAX_IMAGE_SIZE] = {0,0,0,0,0,0,0,0,0,0};
	u32	tmp_tgaddr = 0;
	u8	digit	= 0;

	//ROMFILE_LIST File_List;

	ptr = "rom.txt";
	ret = f_open(&fsrc, ptr, FA_READ | FA_OPEN_EXISTING);
	if(ret != FR_OK)
	{
		uart_puts("> rom.txt file open fail\n"); 
		return FLASH_FILE_ERROR ;
	}

	for(i=0;;i++){
		ret = f_read(&fsrc, FS_Buff, sizeof(FS_Buff), &br);
		if (ret || br == 0)			{
			break;   // error or eof
		}
	}
	f_close(&fsrc);

	for(i=0;i<MAX_IMAGE_NUMBER;i++)
		for(j=0;j<MAX_TXT_FILENAME;j++) tmp_rfile1[i][j]=0;

	i=0;	j=0;cnt=0;

	//while(FS_Buff[i] != NULL)
	while(1)
	{
		if(cnt == 0){					/* finding filename */
			if(FS_Buff[i] == 0){
				break;
			}
			else if(FS_Buff[i] == ','){
				i++;j=0; cnt++;
			}
			else if((FS_Buff[i] == '\n') ||(FS_Buff[i] == ' ')||(FS_Buff[i] == 13)){
				i++;
			}
			else{
				tmp_rfile1[list][j++] = FS_Buff[i++];
			}
		}
		else if(cnt == 1){
			if(FS_Buff[i] == ','){		/* finding start block (decimal) */
				j=0; cnt++;
			}
			else if( (FS_Buff[i] >= '0') && (FS_Buff[i] <= '9') )
				tmp_start[j++] = FS_Buff[i];
			i++;
		}
		else if(cnt == 2)				/* finding "0x" in target address */
		{
			if( FS_Buff[i] == '0'){
				cnt++; i++;
			}
			i++;
		}
		else if(cnt == 3)				/* finding target address (hexa) */
		{
			if((FS_Buff[i] == ',') || (digit == 8)){
				j=0; cnt++;digit = 0;
			}
			else if( (FS_Buff[i] >= '0') && (FS_Buff[i] <= '9') ){
				tmp_tgaddr = tmp_tgaddr*0x10 + FS_Buff[i]-48;
				digit++;
			}
			else if( (FS_Buff[i] >= 'A') && (FS_Buff[i] <= 'F') ){
				tmp_tgaddr = tmp_tgaddr*0x10 + FS_Buff[i]-55;
				digit++;
			}
			else if( (FS_Buff[i] >= 'a') && (FS_Buff[i] <= 'f') ){
				tmp_tgaddr = tmp_tgaddr*0x10 + FS_Buff[i]-87;
				digit++;
			}

			i++;

		}
		else if(cnt == 4)				/* finding target size (decimal - Byte)*/
		{
			if(FS_Buff[i] == 0){	/* new line이나 공란없이 바로 종료상황 체크 .. */
				cnt = 5;
			}
			else{
				if(FS_Buff[i] == '\n'){
					j=0; cnt++;
				}
				else if( (FS_Buff[i] >= '0') && (FS_Buff[i] <= '9') )
					tmp_tgsize[j++] = FS_Buff[i];
				i++;
			}
		}
		else if((cnt == 5) || (FS_Buff[i] == 0))
		{
			read_rom_txt->fileList[list].r_file1 = tmp_rfile1[list];
			read_rom_txt->fileList[list].start =string_to_digit((unsigned char *)tmp_start);
			read_rom_txt->fileList[list].tg_addr = tmp_tgaddr;
			read_rom_txt->fileList[list].tg_size=string_to_digit((unsigned char *)tmp_tgsize);

			j = 0;
			cnt = 0;
			list++;

			for(tmp=0;tmp<MAX_TXT_BLKNUM;tmp++)
			{
				tmp_start[tmp] = 0;
			}
			for(tmp=0;tmp<MAX_IMAGE_SIZE;tmp++)
			{
				tmp_tgsize[tmp]= 0;
			}
			tmp_tgaddr = 0;
		}
	}

	read_rom_txt->numList = list;

	/* *read_rom_txt = tmp_rom_file; */

	return FLASH_OK;
}
