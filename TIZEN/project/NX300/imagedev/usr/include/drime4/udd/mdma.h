/**
 * @file mdma.h
 * @brief DRIMe4 Memory DMA interface device driver header file
 * @author kyuchun han <kyuchun.han@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_HS_SPI_H__
#define __U_HS_SPI_H__

#include "mdma_utype.h"

#ifdef __cplusplus
extern "C" {
#endif

int mdma_open(void);
void mdma_close(void);
int mdma_copy(unsigned long long src, unsigned long long dst, unsigned int len);

#ifdef __cplusplus
}
#endif

#endif /* __U_HS_SPI_H__ */
