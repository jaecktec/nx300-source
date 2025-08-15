/**
 * Copyright 2012 by DSC S/W Platform lab, Samsung Electronics, Co., LTD.
 *
 * @file	hibernation.h
 * @brief	DRIMe4 slp hibernation
 * @author	sk99.sohn@samsung.com
 * @date	2012.04.12
 *
 */

#ifndef __hibernation_h__
#define __hibernation_h__

#ifdef __cplusplus
extern "C" {
#endif

void hib(void);
void hib_post(void);
void hib_make_extradata(void);
int hib_register_exmem(char *start, unsigned long len);

int hib_has_extradata();
int hib_has_hibdata();
int hib_has_adjdata();


#ifdef __cplusplus
}
#endif

#endif //__hibernation_h__
