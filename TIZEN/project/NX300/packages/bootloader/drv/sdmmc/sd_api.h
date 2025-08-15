// sd_api.h
//

#ifndef _SD_API_H
#define _SD_API_H

#ifdef __cplusplus
extern "C" {
#endif


	/* SCR */
typedef struct _SCR {
	unsigned char  scr_structure;
	unsigned char  sd_spec;
	unsigned char  data_stat_after_erase;
	unsigned char  sd_security;
	unsigned char  sd_bus_widths;
} SCR_reg;


int sd_check_interface_condition(void);					// SD_CMD8
int sd_check_operating_condition(int bResponse);		// SD_ACMD41
int sd_read_scr(unsigned int rca);						// SD_ACMD51

//unsigned char sd_get_sd_spec_ver(void);


	/* External variable declarations */


#ifdef __cplusplus
}
#endif

#endif  // _SD_API_H
