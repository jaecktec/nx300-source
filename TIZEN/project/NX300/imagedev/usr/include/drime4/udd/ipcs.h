/**
 * @file	ipcs.h
 * @brief	DRIMe4 IPCS interface device driver header file
 * @author	Jangwon Lee <jang_won.lee@samsung.com>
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
 *
 */

#ifndef __U_IPCS_H__
#define __U_IPCS_H__

#include "ipcs_type.h"

#ifndef CONFIG_DRIME4_OPENER
/*#define IPCS_PMU_MODE_DISABLE*/
#endif

/*#define IPCS_INTERFACE_TEST_MODE*/

#ifdef __cplusplus
extern "C" {
#endif

#ifndef IPCS_INTERFACE_TEST_MODE

/* Module Open & Close */
enum ipcs_op_error_id ipcs_open(void);
enum ipcs_op_error_id ipcs_close(void);
#ifndef IPCS_PMU_MODE_DISABLE
void ipcs_reset_open_count(void);
void ipcs_print_open_tid_list(void);
int ipcs_get_open_count(void);
#endif

/* Clock set */
enum ipcs_op_error_id ipcs_clk_set_rate(unsigned int clk_rate);

/* Initialization */
enum ipcs_op_error_id ipcs_init(void);

/* Operations */
/* bayer to ycc */
enum ipcs_op_error_id ipcs_bayer_to_ycc_operation(
	struct ipcs_bayer_to_ycc_param *bayer_to_ycc_param);
enum ipcs_op_error_id ipcs_set_one_tile_bayer_to_ycc_operation(
	struct ipcs_one_tile_bayer_to_ycc_param *one_tile_bayer_to_ycc_param);
enum ipcs_op_error_id ipcs_start_one_tile_bayer_to_ycc_operation(
	struct ipcs_one_tile_bayer_to_ycc_param *one_tile_bayer_to_ycc_param);
/* one resize */
enum ipcs_op_error_id ipcs_one_resize_operation(
	struct ipcs_one_rsz_param *one_rsz_param);
enum ipcs_op_error_id ipcs_set_one_tile_one_resize_operation(
	struct ipcs_one_tile_one_rsz_param *one_tile_one_rsz_param);
enum ipcs_op_error_id ipcs_start_one_tile_one_resize_operation(
	struct ipcs_one_tile_one_rsz_param *one_tile_one_rsz_param);
/* several resize */
enum ipcs_op_error_id ipcs_several_resize_operation(
	struct ipcs_several_rsz_param *several_rsz_param);
enum ipcs_op_error_id ipcs_set_one_tile_several_resize_operation(
	struct ipcs_one_tile_several_rsz_param *one_tile_several_rsz_param);
enum ipcs_op_error_id ipcs_start_one_tile_several_resize_operation(
	struct ipcs_one_tile_several_rsz_param *one_tile_several_rsz_param);
/* panorama resize */
enum ipcs_op_error_id ipcs_panorama_resize_operation(
	struct ipcs_panorama_rsz_param *panorama_rsz_param);
/* bayer to rgb */
enum ipcs_op_error_id ipcs_bayer_to_rgb_operation(
	struct ipcs_bayer_to_rgb_param *bayer_to_rgb_param);
/* rgb to ycc */
enum ipcs_op_error_id ipcs_rgb_to_ycc_operation(
	struct ipcs_rgb_to_ycc_param *rgb_to_ycc_param);
/* ycc correction to ycc */
enum ipcs_op_error_id ipcs_ycc_correction_to_ycc_operation(
	struct ipcs_ycc_correction_to_ycc_param *ycc_correction_to_ycc_param);

/* Get Ring Size */
enum ipcs_op_error_id ipcs_get_ring_size_for_bayer_to_ycc(
		struct ipcs_bayer_to_ycc_param *info,
		struct ipcs_ring_size *ring_size);
enum ipcs_op_error_id ipcs_get_ring_size_for_bayer_to_rgb(
		struct ipcs_bayer_to_rgb_param *info,
		struct ipcs_ring_size *ring_size);
enum ipcs_op_error_id ipcs_get_ring_size_for_rgb_to_ycc(
		struct ipcs_rgb_to_ycc_param *info,
		struct ipcs_ring_size *ring_size);
enum ipcs_op_error_id ipcs_get_ring_size_for_ycc_correction_to_ycc(
		struct ipcs_ycc_correction_to_ycc_param *info,
		struct ipcs_ring_size *ring_size);

/* DMA tuning */
enum ipcs_op_error_id ipcs_set_dma_priorty(enum ipcs_dma_idx dma_idx,
		unsigned int priorty);
enum ipcs_op_error_id ipcs_set_dma_waittime(enum ipcs_dma_idx dma_idx,
		unsigned int wait_time);
enum ipcs_op_error_id ipcs_set_dma_burst_size(enum ipcs_dma_idx dma_idx,
		unsigned int burst_size);
enum ipcs_op_error_id ipcs_set_dma_req_th(enum ipcs_dma_idx dma_idx,
		unsigned int req_th);
enum ipcs_op_error_id ipcs_set_dma_thread_id(enum ipcs_dma_idx dma_idx,
		unsigned int thread_id);
enum ipcs_op_error_id ipcs_set_dma_moa(enum ipcs_on_off sw,
		enum ipcs_dma_idx dma_idx, unsigned int moa_length);


#else
/*******************************************************************
 * User interface test mode
 */
void ipcs_opset_sem_wait(void);
void ipcs_opset_sem_post(void);
void ipcs_ready_sem_wait(void);
void ipcs_ready_sem_post(void);

/* Module Open & Close */
enum ipcs_op_error_id ipcs_open(void);
enum ipcs_op_error_id ipcs_close(void);

#ifndef IPCS_PMU_MODE_DISABLE
void ipcs_reset_open_count(void);
void ipcs_print_open_tid_list(void);
#endif

/* Clock set */
enum ipcs_op_error_id ipcs_global_clk_onoff(enum ipcs_on_off clk_set);
enum ipcs_op_error_id ipcs_clk_set_rate(unsigned int clk_rate);

/* Initialization */
enum ipcs_op_error_id ipcs_init(void);

/* Get ring size */
enum ipcs_op_error_id ipcs_get_ring_size(
		void *info,	struct ipcs_ring_size *ring_size, enum ipcs_op_mode mode);

/* Operation set */
enum ipcs_op_error_id ipcs_operation_set(void *info,
		struct ipcs_strip_data strip_data_set[IPCS_STRIP],
		struct ipcs_strip_data_lcac_on *lcac_strip_data_set,
		enum ipcs_op_mode mode);

/* Tile processing */
enum ipcs_op_error_id ipcs_tile_processing(void *info,
		void *strip_data_set,
		void *lcac_strip_data_set,
		unsigned int tile,
		enum ipcs_op_mode mode);

enum ipcs_op_error_id ipcs_end_set(void *info, enum ipcs_op_mode mode);

/* Tile write done */
enum ipcs_op_error_id ipcs_wait_1tile_done(
				enum ipcs_on_off mainout,
				enum ipcs_on_off mrsz,
				enum ipcs_on_off srsz1,
				enum ipcs_on_off srsz2);
#ifdef IPCS_PANORAMA_ENABLE
enum ipcs_op_error_id ipcs_wait_1tile_done_for_panorama_rsz(
		struct ipcs_panorama_rsz_param *info, unsigned int tile);
#endif
enum ipcs_op_error_id ipcs_wait_mainout_done(void);
enum ipcs_op_error_id ipcs_wait_mrsz_done(void);
enum ipcs_op_error_id ipcs_wait_srsz1_done(void);
enum ipcs_op_error_id ipcs_wait_srsz2_done(void);

/* Address change */
enum ipcs_op_error_id ipcs_rdma_bayer_addr_change(struct ipcs_addr_bayer *addr,
		enum ipcs_head_color headcolor, enum ipcs_on_off lcac_sw);
enum ipcs_op_error_id ipcs_rdma_ycc_addr_change(struct ipcs_addr_ycc *addr,
		enum ipcs_scan_type type, enum ipcs_ycc_type ycc_type);
enum ipcs_op_error_id ipcs_wdma_addr_change(enum ipcs_output out, struct ipcs_addr_ycc *addr,
		enum ipcs_scan_type type);

/* DMA tuning */
enum ipcs_op_error_id ipcs_set_dma_priorty(enum ipcs_dma_idx dma_idx,
		unsigned int priorty);
enum ipcs_op_error_id ipcs_set_dma_waittime(enum ipcs_dma_idx dma_idx,
		unsigned int wait_time);
enum ipcs_op_error_id ipcs_set_dma_burst_size(enum ipcs_dma_idx dma_idx,
		unsigned int burst_size);
enum ipcs_op_error_id ipcs_set_dma_req_th(enum ipcs_dma_idx dma_idx,
		unsigned int req_th);
enum ipcs_op_error_id ipcs_set_dma_thread_id(enum ipcs_dma_idx dma_idx,
		unsigned int thread_id);
enum ipcs_op_error_id ipcs_set_dma_moa(enum ipcs_on_off sw,
		enum ipcs_dma_idx dma_idx, unsigned int moa_length);

enum ipcs_op_error_id ipcs_start(void);

/*********************************************************************/

#endif

#ifdef __cplusplus
}
#endif

#endif /* __U_IPCS_H__ */
