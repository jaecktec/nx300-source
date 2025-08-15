/**
 * Copyright 2012 by DSC S/W Platform lab, Samsung Electronics, Co., LTD.
 *
 * @file	compressor.h
 * @brief	DRIMe4 SRP Raw Data Compressor
 * @author	Nandan Chaturbhuj <n.chaturbhuj@samsung.com>
 * @date	2012.08.16
 *
 */

#ifndef __compressor_h__
#define __compressor_h__

#ifdef __cplusplus
extern "C" {
#endif

struct COMPRESS_DATA
{
	unsigned char shift;		/* for packed data: 0, for unpacked data: offset of the data from LSB [for example (actual data=0xFFF): | unpacked data=0xFFF0 => shift=4 | unpacked data=0x3FFC => shift=2 | unpacked data=0x0FFF => shift=0 |] */
	unsigned char pack;			/* 0 : unpacking, 1 : packing */
	unsigned char format;		/* 0 : bayer, 1 : secc */
	unsigned char bits;			/* 10bits, 12bits, 14bits */

	void*	src_addr1;			/* Gb	*/
	void*	src_addr2;			/* Gr	*/
	void*	src_addr3;			/* B	*/
	void*	src_addr4;			/* R	*/
	unsigned int src_size;
	unsigned int src_width;
	unsigned int src_height;
	unsigned int src_stride;

	void*	dst_addr;

	unsigned int timeout;
	void	(*done)(void* /*ptr*/, int /*size0*/);
};

int raw_data_compress(struct COMPRESS_DATA *data);

#ifdef __cplusplus
}
#endif

#endif //__compressor_h__
