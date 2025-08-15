/**
 * @file d4_spi_config.h
 * @brief DRIMe4 spi Structure&Enumeration Define
 * @author kyuchun han <kyuchun.han@samsung.com>
 * 2012 Samsung Electronics
 */
#ifndef _HS_SPI_TYPE_H
#define _HS_SPI_TYPE_H


enum hs_spi_ch {
	SPI_CH0,
	SPI_CH1,
	SPI_CH2,
	SPI_CH3,
	SPI_CH4,
	SPI_CH5,
	SPI_CH6,
	SPI_CH7
};

enum hs_spi_tran_type {
    HS_SPI_TRAN_BURST_ON,
    HS_SPI_TRAN_BURST_OFF
};

enum hs_spi_invert_type {
    HS_SPI_TRAN_INVERT_OFF,
    HS_SPI_TRAN_INVERT_ON
};

enum spi_mode {
	HS_SPI_MODE_0,
	HS_SPI_MODE_1,
	HS_SPI_MODE_2,
	HS_SPI_MODE_3
};

enum hs_spi_set_select {
	SPI_SPEED		= 0x1,
	SPI_WAVEMODE 	= 0x2,
	SPI_BPW			= 0x4,
	SPI_INVERT		= 0x8,
	SPI_BURST		= 0x10,
	SPI_WAITTIME	= 0x20,
	SPI_DELAY		= 0x40,
	SPI_ALL			= 0x7F
};


enum hs_spi_pad_en {
	SH_SPI_PAD_EN,
	SH_SPI_PAD_DIS
};



/**
 * @pre_delay		: delay time between the clock and SSout start signal(usec)
 * @post_delay		: delay time between the clock and SSout end signal(usec)
 * @hold_delay		: delay time between SSout end and SSout start signal(usec)
*/
struct hs_delay_set {
	unsigned int hs_pre_delay;
	unsigned int hs_post_delay;
	unsigned int hs_hold_delay;
};

/**
 * @speed_hz			: SPI working hz
 * @bpw							: useing bits
 * @ss_inven			: inverting chip selection signal
 * @waittime			: waiting time to complete the transfer of spi
 * @spi_ttype			: Set a burst transfer
 * @mode						: Set waveforms for SPICLK
 * @delayconf			: delay setup set
 * @setup_select	: setup value selection for channel configuration
 * @note						: setup_select example -> setup_select = SH_SPI_SPEED | SH_SPI_WAVEMODE  just setup speed and wavemode
 */
struct hs_spi_config {
	unsigned int clk_hz;
	unsigned int bpw;
	enum hs_spi_invert_type inven;
	unsigned int wait_time;
	enum hs_spi_tran_type ttype;
	enum spi_mode mode;
	struct hs_delay_set delayconf;
	unsigned int select_setup;
};


struct spi_tran_data {
    void *write_buf;
    void *read_buf;
    unsigned int data_len;
};


/**
 * @fix_val			: PAD select (EN:spi, DIS:gpio)
 * @pin_di				: Datainput pin
 * @pin_do				: Dataoutput pin
 * @pin_clk			: Clock pin
 * @pin_cs				: ChipSelec pin
 */
struct spi_pin_pad_info {
	enum hs_spi_pad_en fix_val;
	enum hs_spi_pad_en pin_clk;
	enum hs_spi_pad_en pin_di;
	enum hs_spi_pad_en pin_do;
	enum hs_spi_pad_en pin_cs;
};


struct spi_ch_data {
	int fd;
	enum hs_spi_ch ch;
	unsigned int vaddr;
	unsigned int ipsize;
	unsigned int cur_bpw;
	unsigned int set_bpw;
	unsigned int waittime;
	unsigned int manual_set;
	unsigned int org_time;

};

#endif /* _HS_SPI_TYPE_H */
