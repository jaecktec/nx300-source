// dwcmob_idma.h
//

#ifndef _DWCMOB_IDMA_H
#define _DWCMOB_IDMA_H

#ifdef __cplusplus
extern "C" {
#endif

#include "typedef.h"


/* Using internal DMA Controller */
	/* Bits in IDMAC DES0 Descriptor */
#define IDMAC_DES0_FLD_OWN		0x80000000  /* The descriptor is owned by the IDMAC. The IDMAC clears this bit when it completes the data transfer. */
#define IDMAC_DES0_FLD_CES		0x40000000  /* Card Error Summary;
	                                                  The Status of the transaction to or from the card. */
#define IDMAC_DES0_FLD_ER			0x00000020  /* End of Ring;
                                                      The descriptor list reached its final descriptor.
                                                      The IDMAC returns to the base address of the list, creating a Descriptor Ring.
                                                      This is meaning ful for only a dual-buffer descriptor structure. */
#define IDMAC_DES0_FLD_CH			0x00000010  /* Second Address Chained;
                                                      The Second address in the descriptor is the Next Descriptor address rather than the second buffer address.
                                                      When this bit is set, BS2 (DES1[25:13]) should be all zeros. */
#define IDMAC_DES0_FLD_FS			0x00000008  /* First Descriptor;
                                                      This descriptor contains the first buffer of the data.
                                                      If the size of the first buffer is 0, next Descriptor contains the beginning of the data. */
#define IDMAC_DES0_FLD_LD			0x00000004  /* Last Descriptor;
                                                      When set, this bit indicates that the buffers pointed to by this descriptor are the last buffers of the data*/
#define IDMAC_DES0_FLD_DIC		0x00000002  /* Disble Interrupt on Completion (DIC);
                                                      This bit will prevent the setting of the TI/RI bit of the IDMAC Status Register (IDSTS)
                                                      for the data that ends in the buffer pointed to by this descriptor. */

	/* Bits in IDMAC DES1 Descriptor */
#define IDMAC_DES1_FLD_BS2		0x03FFE000  /* Buffer 2 Size (BS2) */
#define IDMAC_DES1_FLD_BS1		0x00001FFF  /* Buffer 1 Size (BS1) */

#define IDMAC_DES1_GET_BS2(s)		(((s)&0x1FFF)<<13)  /* The second data buffer byte size. This field is not valid if Second Address Chained (DES0[4])
                                                           bit is set. */
#define IDMAC_DES1_GET_BS1(s)		((s)&0x1FFF)        /* The data buffer byte size. If this field is 0, the DMA ignores this buffer and proceeds
                                                           to the next descriptor in case of a chain structure, or to the next buffer in case of
                                                           a dual-buffer structure. */


#define IDMAC_DESC_BUFSIZ_MAX		4096  /* 4 KBytes */

	/* Structure variable of Internal DMAC Descriptor */
typedef struct _IDMAC_DESC {
	unsigned int  DES0;
	unsigned int  DES1;
	unsigned int  DES2;
	unsigned int  DES3;
} IDMAC_desc;


/* Function declarations */
int dwcmob_idmac_write_block(unsigned char * src_buf, unsigned int sector_addr, unsigned int byte_cnt);
int dwcmob_idmac_read_block(unsigned char * dest_buf, unsigned int sector_addr, unsigned int byte_cnt);

void dwcmob_enable_idma(BOOL b_en_dma);
BOOL dwcmob_idma_enabled(void);
void dwcmob_idmac_reset(void);


/* Function definitions */


/* External type declarations */
	/* External functions */
extern void int2bitstr(unsigned int val, char *bin_ptr);
	/* External variables */


#ifdef __cplusplus
}
#endif

#endif  // _DWCMOB_IDMA_H
