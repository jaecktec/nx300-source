/**
 * @file d4_lib.h
 * @brief DRIMe4 Library initialize header file
 * @author Junkwon Choi <junkwon.choi@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_D4_LIB_H__
#define __U_D4_LIB_H__

#ifdef __cplusplus
extern "C" {
#endif

enum d4_intr_type {
	INTR_SSIF_VD_FALLING,
	INTR_SSIF_USER_DEF0,
	INTR_SSIF_USER_DEF1,
	INTR_SSIF_USER_DEF2,
	INTR_SSIF_USER_DEF3,
	INTR_SSIF_USER_DEF4,
	INTR_SSIF_USER_DEF5,
	INTR_SSIF_USER_DEF6,
	INTR_SSIF_MAX,
	INTR_PP_DPC_LUT_GEN_DONE,
	INTR_PP_CS_LUT_GEN_DONE,
	INTR_PP_WDMA_WRITE_DONE,
	INTR_PP_RDMA_READ_DONE,
	INTR_PP_MIPI_RX_DONE,
	INTR_PP_MIPI_TX_DONE,
	INTR_PP_MAX,
	INTR_3A_ANY,
	INTR_3A_MAX,
	INTR_IPCM_B2Y_DONE,
	INTR_IPCM_RSZ_DONE,
	INTR_IPCM_SRSZ_DONE,
	INTR_IPCM_LDC_DONE,
	INTR_IPCM_MAX,
	INTR_IPCS_B2Y_DONE,
	INTR_IPCS_RSZ_DONE,
	INTR_IPCS_SRSZ_DONE,
	INTR_IPCS_SRSZ2_DONE,
	INTR_IPCS_MAX,
	INTR_LDC_DONE,
	INTR_LDC_MAX,
	INTR_GPIO_DONE,
	INTR_GPIO_MAX,
	INTR_PWM_DONE,
	INTR_PWM_MAX,
	INTR_SPWM_DONE,
	INTR_SPWM_MAX,
	INTR_TIMER_DONE,
	INTR_TIMER_MAX
};

void d4_register_isr(enum d4_intr_type intr_type, void (*fPtr)(void));
void d4_deregister_isr(enum d4_intr_type intr_type);

#ifdef __cplusplus
}
#endif

#endif /* __U_D4_LIB_H__ */
