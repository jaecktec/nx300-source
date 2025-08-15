/**
 * @file    ddc.h
 * @brief   ddc interface definitions
 *
 * <B><I>
 * Copyright 2012 by Samsung Electronics, Co., LTD.,
 * 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyeonggi-Do, Korea 443-742
 * All rights reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Electronics Co., LTD. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung.</I></B>
 */
#ifndef _U_DDC_H_
#define _U_DDC_H_

int DDCOpen(void);
int DDCRead(unsigned char addr, unsigned char offset, unsigned int size,
		unsigned char *buffer);
int DDCWrite(unsigned char addr, unsigned char offset, unsigned int size,
		unsigned char *buffer);
int EDDCRead(unsigned char segpointer, unsigned char segment,
		unsigned char addr, unsigned char offset, unsigned int size,
		unsigned char *buffer);
int DDCClose(void);

#endif /* _U_DDC_H_ */
