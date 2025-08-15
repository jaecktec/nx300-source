/**
 * @file mipi.h
 * @brief DRIMe4 mipi interface device driver header file
 * @author Gunwoo Nam <gunwoo.nam@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_MIPI_H__
#define __U_MIPI_H__

#include "mipi_type.h"

#ifdef __cplusplus
extern "C" {
#endif

int mipi_open(void);
void mipi_close(enum MIPI_SEL_DEV mipi_device);
MIPI_RESULT mipi_device_enable(enum MIPI_SEL_DEV mipi_device);
MIPI_RESULT mipi_device_disable(void);
MIPI_RESULT mipi_csim_use(struct MIPI_CSIM_Params param);
MIPI_RESULT mipi_csim_nouse(void);
MIPI_RESULT mipi_csis_use(struct MIPI_CSIS_Params param);
MIPI_RESULT mipi_csis_nouse(void);
void mipi_csim_img_update(unsigned short height, unsigned short width);
void mipi_csis_img_update(enum MIPI_IMG_FORMAT format, unsigned short height, unsigned short width);

void mipi_pdma_init(struct MIPI_PDMA_Params *pstDpc);
void mipi_pdma_start(struct MIPI_PDMA_Params *pstDpc);
void mipi_pdma_stop(struct MIPI_PDMA_Params *pstDpc);

void mipi_csim_hs_clk_onoff(enum MIPI_CLK_ONOFF onoff);

#ifdef __cplusplus
}
#endif

#endif /* __U_JPEG_H__ */
