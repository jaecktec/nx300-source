/**
 * @file ep.h
 * @brief DRIMe4 ep interface device driver header file
 * @author Wooram Son <wooram.son@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_EP_H__
#define __U_EP_H__

#include "ep_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**< EP IOCTL 코드에서 디버그 메세지 출력 (TRUE: 출력, FALSE: 출력안함) */
/* #define EP_UDD_DEBUG_MSG_ENABLE TRUE */
/* #define EP_UDD_ERROR_MSG_ENABLE TRUE */

#ifdef EP_UDD_DEBUG_MSG_ENABLE
	#define EP_UDD_DEBUG_MSG(format, args...) printf(format, ##args)
#else
	#define EP_UDD_DEBUG_MSG(format, args...)
#endif

#ifdef EP_UDD_ERROR_MSG_ENABLE
	#define EP_UDD_ERROR_MSG(format, args...) printf(format, ##args)
#else
	#define EP_UDD_ERROR_MSG(format, args...)
#endif

/****************************************************/
/*               EP Opener Interface        */
/****************************************************/
int ep_open(void);
void ep_close(void);
int ep_udd_set_clk_rate(int rate);
int ep_get_udd_open_count(void);
void ep_force_udd_close(void);
void ep_print_udd_open_list(void);
int ep_get_kdd_open_count(void);
void ep_reset_kdd_open_count(void);
void ep_print_kdd_open_list(void);


/****************************************************/
/*               EP TOP & Path                      */
/****************************************************/
void ep_udd_init();
int ep_udd_try_init();
void ep_udd_subip_init(int ip_init);
void ep_udd_subip_reset(int ip_reset);
int ep_udd_path_open(struct ep_path_info *path_info);
int ep_udd_path_close(int path_id);
int ep_udd_path_start(int path_id, enum ep_path_start_type start_type);
int ep_udd_path_block_start(struct ep_path_block_start_info *block_start_info, enum ep_path_start_type start_type);
int ep_udd_path_get_ringsize(struct ep_path_ring_size_info *ring_info);
int ep_udd_intr_wait(struct ep_intr_wait_info *wait_info);
int ep_udd_intr_init_wait_queue(struct ep_intr_wait_info *wait_info);
int ep_udd_dma_intr_wait(struct ep_dma_intr_wait_info *wait_info);
int ep_udd_dma_intr_init_wait_queue(struct ep_dma_intr_wait_info *wait_info);
int ep_udd_dma_sm_set_thread_id(struct ep_dma_sm_set_thread_id *dma_sm_thread_id);
int ep_udd_dma_sm_set_waittime(struct ep_dma_sm_set_wait_time *dma_sm_wait_time);
int ep_udd_dma_enable_moa(struct ep_dma_enable_dma_moa *dma_enable_moa);
int ep_udd_dma_disable_moa(enum ep_dma_module dma_disable_moa);


/****************************************************/
/*     LDC, Video Stabilizer, Rectification         */
/****************************************************/
int ep_udd_ldc_setup(struct ep_ldc_config *ldc_config);
int ep_udd_ldc_reg_print(int path_id);
int ep_udd_ldc_bypass_setup(struct ep_ldc_bypass_config *ldc_bypass_config);
int ep_udd_vs_setup(struct ep_vs_config *vs_config);
int ep_udd_recti_setup(struct ep_recti_config *recti_config);


/****************************************************/
/*               HDR                                */
/****************************************************/
int ep_udd_hdr_phase0_setup(struct ep_hdr_core_param *hdr_config);
int ep_udd_hdr_get_phase0_result(struct ep_hdr_phase0_result *phase0_result);
int ep_udd_hdr_phase1_setup(struct ep_hdr_core_param *hdr_config);
int ep_udd_hdr_movie_setup(struct ep_hdr_core_param *hdr_config);
int ep_udd_hdr_bypass_setup(struct ep_hdr_core_param *hdr_config);


/****************************************************/
/*               NRm                                */
/****************************************************/
int ep_udd_nrm_setup(struct ep_nrm_config *nrm_config);
int ep_udd_nrm_bypass_setup(struct ep_nrm_bypass_config *nrm_bypass_config);


/****************************************************/
/*               MnF                                */
/****************************************************/
int ep_udd_mnf_ycc_one_channel_setup(struct MnF_parameter *MnF_info);
int ep_udd_mnf_ycc_two_channel_setup(struct MnF_parameter *MnF_info);
int ep_udd_mnf_ycc_three_channel_setup(struct MnF_parameter *MnF_info);
int ep_udd_mnf_histogram_setup(unsigned int *histogram_data);
int ep_udd_mnf_bayer_one_channel_setup(struct MnF_parameter *MnF_info);
int ep_udd_mnf_bayer_two_channel_setup(struct MnF_parameter *MnF_info);

int ep_udd_mnf_ycc_one_channel_setup_s(int path_id, struct MnF_parameter *MnF_info);
int ep_udd_mnf_ycc_two_channel_setup_s(int path_id, struct MnF_parameter *MnF_info);
int ep_udd_mnf_ycc_three_channel_setup_s(int path_id, struct MnF_parameter *MnF_info);
int ep_udd_mnf_histogram_setup_s(int path_id, unsigned int *histogram_data);
int ep_udd_mnf_bayer_one_channel_setup_s(int path_id, struct MnF_parameter *MnF_info);
int ep_udd_mnf_bayer_two_channel_setup_s(int path_id, struct MnF_parameter *MnF_info);


/****************************************************/
/*               LVR                                */
/****************************************************/
int ep_udd_lvr_video_setup(struct LVR_video_parameter *LVR_video_info);
int ep_udd_lvr_graphic_setup(struct LVR_graphic_parameter *LVR_graphic_info);

int ep_udd_lvr_video_setup_s(int path_id, struct LVR_video_parameter *LVR_video_info);
int ep_udd_lvr_graphic_setup_s(int path_id, struct LVR_graphic_parameter *LVR_graphic_info);

/****************************************************/
/*               BBLT                               */
/****************************************************/
int ep_udd_bblt_format_convert_setup(struct BBLT_parameter *BBLT_info);
int ep_udd_bblt_nle_setup(struct BBLT_parameter *BBLT_info);
int ep_udd_bblt_argb_scaler_setup(struct BBLT_parameter *BBLT_info);

int ep_udd_bblt_format_convert_setup_s(int path_id, struct BBLT_parameter *BBLT_info);
int ep_udd_bblt_nle_setup_s(int path_id, struct BBLT_parameter *BBLT_info);
int ep_udd_bblt_argb_scaler_setup_s(int path_id, struct BBLT_parameter *BBLT_info);

/****************************************************/
/*               FD                                 */
/****************************************************/
int ep_udd_fd_setup(struct FD_parameter *FD_info);
int ep_udd_fd_setup_s(int path_id, struct FD_parameter *FD_info);

#ifdef __cplusplus
}
#endif

#endif /* __U_EP_H__ */
