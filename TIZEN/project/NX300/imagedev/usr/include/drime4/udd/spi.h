/**
 * @file spi.h
 * @brief DRIMe4 high speed spi interface device driver header file
 * @author kyuchun han <kyuchun.han@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_HS_SPI_H__
#define __U_HS_SPI_H__

#include "spi_type.h"

#ifdef __cplusplus
extern "C" {
#endif

struct spi_ch_data *spi_open(enum hs_spi_ch channel);
void spi_close(struct spi_ch_data *spi_data);

void spi_config(struct spi_ch_data *spi_data, struct hs_spi_config *spi_info);
int spi_polling_write(struct spi_ch_data *spi_ch_data, struct spi_tran_data *spi_data);
int spi_polling_read(struct spi_ch_data *spi_ch_data, struct spi_tran_data *spi_data);
int spi_polling_rw(struct spi_ch_data *spi_ch_data, struct spi_tran_data *spi_data);
void spi_pin_pad_ctrl(struct spi_ch_data *spi_data, struct spi_pin_pad_info *data);


int spi_slave_interrupt_read(struct spi_ch_data *spi_ch_data, struct spi_tran_data *spi_data);
int spi_slave_interrupt_write(struct spi_ch_data *spi_ch_data, struct spi_tran_data *spi_data);
void spi_slave_config(struct spi_ch_data *spi_data, struct hs_spi_config *spi_info);
void spi_slave_interrupt_done(struct spi_ch_data *spi_ch_data);
#ifdef __cplusplus
}
#endif

#endif /* __U_HS_SPI_H__ */
