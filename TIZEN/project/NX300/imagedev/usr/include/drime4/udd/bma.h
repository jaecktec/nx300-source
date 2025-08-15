/**
 * @file    bma.h
 * @brief   Buffer memory allocation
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
#ifndef BMA_H_
#define BMA_H_

#ifdef __cplusplus
extern "C" {
#endif

int bma_open(void);
void bma_close(void);

#ifdef __cplusplus
}
#endif

#endif /* BMA_H_ */
