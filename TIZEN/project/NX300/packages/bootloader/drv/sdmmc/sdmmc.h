// sdmmc.h
//

#ifndef _SDMMC_H
#define _SDMMC_H

#ifdef __cplusplus
extern "C" {
#endif


#include "dwcmob_inc.h"


// Function Prototypes for SDMMC Test
extern int MMC_disk_initialize(void);
extern int MMC_disk_read(const unsigned char * buf, unsigned int start_sector, unsigned int num_sectors);
//extern int MMC_disk_write(const unsigned char * buf, unsigned int start_sector, unsigned int num_sectors);
//extern int MMC_disk_ioctl(unsigned char ctrl, void * buf);
extern int MMC_disk_status(void);
extern int MMC_disk_finalize(void);


#ifdef __cplusplus
}
#endif

#endif  // #ifndef _SDMMC_H
