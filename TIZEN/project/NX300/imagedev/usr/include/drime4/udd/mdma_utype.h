/**
 * @file mdma_utype.h
 * @brief DRIMe4 spi Structure&Enumeration Define
 * @author kyuchun han <kyuchun.han@samsung.com>
 * 2012 Samsung Electronics
 */
#ifndef _MDMA_USER_TYPE_H
#define _MDMA_USER_TYPE_H


/**
 * @mdma_usrc		: resource for dma (pysical address)
 * @mdma_udst		: destination for dma (pysical address)
 * @mdma_ulen		: number of data size (byte)
*/
struct dma_set_data {
	unsigned long long mdma_usrc;
	unsigned long long mdma_udst;
	unsigned int mdma_ulen;
};

#endif /* _HS_MDMA_USER_TYPE_H */
