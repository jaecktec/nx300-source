/**
 * @file srp.h
 * @brief DRIMe4 srp loader device driver header file
 * @author geunjae.yu@samsung.com
 * 2012 Samsung Electronics
*/
#ifndef __U_SRP_H__
#define __U_SRP_H__

#include "srp_type.h"

#ifdef __cplusplus
extern "C" {
#endif

//#define _SRP_DEBUG
#undef _SRP_DEBUG

#ifdef _SRP_DEBUG
#define _SRP_DBG(format, args...) printf(format, ##args)
#else
#define _SRP_DBG(format, args...) 
#endif


extern int srp_open(void);
extern int srp_close(void);
extern int srp_init(void);
extern int srp_deinit(void);
extern int srp_start(void);
extern int srp_wait_finish(unsigned int timeout);
extern void srp_set_mdelay(unsigned int value);

extern int srp_set_commbox(struct SRP_Combox_Info *comboxInfo);
extern int srp_write_msram(struct SRP_MSRAM_param *msram_param);
extern int srp_read_msram(struct SRP_MSRAM_param *msram_param);
extern int srp_get_commbox(struct SRP_Combox_Info *comboxInfo);
extern int srp_set_code(struct SRP_Code_Info *code_info);
extern int srp_set_imgAddr(struct SRP_Img_Info *img_info);
extern unsigned int _virt2phys(unsigned int virtual_addr);


#ifdef __cplusplus
}
#endif

#endif /* __U_SRP_H__ */
