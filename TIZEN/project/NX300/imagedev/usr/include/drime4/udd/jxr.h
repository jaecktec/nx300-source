/**
 * @file jxr.h
 * @brief DRIMe4 JPEG-XR interface device driver header file
 * @author JinHyoung An <jh0913.an@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_JXR_H__
#define __U_JXR_H__

#include "jxr_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief jxr device driver open
 * @fn jxr_open(void)
 * @param No
 * @return jxr device driver description. signed int
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
signed int jxr_open(void);


/**
 * @brief jxr device driver close
 * @fn jxr_close(void)
 * @param No
 * @return NONE
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
void jxr_close(void);


/**
 * @brief jxr Block Enable.
 * @fn jxr_init(void)
 * @param No
 * @return err status. jxr_RESULT
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
JXR_RESULT jxr_init(void);

/**
 * @brief jxr Block Disable.
 * @fn jxr_deinit(void)
 * @param No
 * @return err status. JXR_RESULT
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
JXR_RESULT jxr_deInit(void);


/**
 * @brief JXR Encode function
 * @fn jxr_encoder(struct JXR_PARAM *param)
 * @param Field[in] struct JXR_PARAM *
 * @return JXR_RESULT
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
JXR_RESULT jxr_encoder(struct JXR_PARAM *param);

/**
 * @brief JXR Decode function
 * @fn jxr_decoder(struct JXR_PARAM *param)
 * @param Field[in] struct JXR_PARAM *
 * @return JXR_RESULT
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
JXR_RESULT jxr_decoder(struct JXR_PARAM *param);

#ifdef __cplusplus
}
#endif

#endif /* __U_JXR_H__ */
