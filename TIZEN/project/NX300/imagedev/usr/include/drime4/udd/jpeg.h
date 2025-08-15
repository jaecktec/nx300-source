/**
 * @file jpeg.h
 * @brief DRIMe4 jpeg ipcs interface device driver header file
 * @author JinHyoung An <jh0913.an@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_JPEG_H__
#define __U_JPEG_H__

#include "jpeg_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief jpeg device driver open
 * @fn jpeg_open(void)
 * @param No
 * @return jpeg device driver description. signed int
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
signed int jpeg_open(void);

/**
 * @brief jpeg device driver open
 * @fn jpeg_close(void)
 * @param No
 * @return jpeg device driver description. signed int
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
void jpeg_close(void);


/**
 * @brief jpeg enable HW / initial IRQ
 * @fn jpeg_init(void)
 * @param No
 * @return err status. JPEG_RESULT
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
JPEG_RESULT jpeg_init(void);

/**
 * @brief jpeg disable HW / de-initial IRQ
 * @fn jpeg_deInit(void)
 * @param No
 * @return err status. JPEG_RESULT
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
JPEG_RESULT jpeg_deInit(void);


/**
 * @brief Set jpeg stream to JPEG DD.
 * @fn jpeg_parsingJpegHeader(struct JPEG_CONFIG *param)
 * @param struct JPEG_CONFIG *
 * @return opeation result. JPEG_RESULT
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
JPEG_RESULT jpeg_parsingJpegHeader(struct JPEG_CONFIG *param);

/**
 * @brief start decoder operation
 * @fn jpeg_decoder(struct JPEG_CONFIG *param)
 * @param struct JPEG_CONFIG *
 * @return opeation result. JPEG_RESULT
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
JPEG_RESULT jpeg_decoder(struct JPEG_CONFIG *param);

/**
 * @brief start encoder operation
 * @fn jpeg_encoder(struct JPEG_CONFIG *param)
 * @param struct JPEG_CONFIG *
 * @return opeation result. JPEG_RESULT
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note  NONE
 */
JPEG_RESULT jpeg_encoder(struct JPEG_CONFIG *param);

#ifdef __cplusplus
}
#endif

#endif /* __U_JPEG_H__ */
