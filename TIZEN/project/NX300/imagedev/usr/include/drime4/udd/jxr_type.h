/**
 * @file jxr_type.h
 * @brief DRIMe4 JPEG-XR Structure & Enumeration Define
 * @author JinHyoung An <jh0913.an@samsung.com>
 * 2012 Samsung Electronics
*/
#ifndef __U_JXR_TYPE_H__
#define __U_JXR_TYPE_H__

/******************************************************************************/
/*                Enumeration                   */
/******************************************************************************/
#define JXR_SUCCESS	 0
#define	JXR_FAIL	      (-1)
#define	JXR_IRQ_FAIL	(-2)
#define	JXR_NULL_CALLBACK	(-3)
#define	JXR_ENC_SEMA_TIMEOUT	(-4)
#define JXR_CMA_ALLOC_FAIL (-5)
#define JXR_CMA_FREE_FAIL (-6)
#define JXR_NULL_POINTER (-7)
#define JXR_WRONG_INT_NUM (-8)
#define JXR_SEMA_TIMEOUT (-9)
#define JXR_DEVICE_OPEN_FAIL (-10)
#define JXR_INVALID_WIDTH_HEIGHT (-11)

#define JXR_TRUE 			true /* true */
#define JXR_FALSE 			false /* false */
#define JXR_NULL NULL
#define JXR_ZERO     0
#define JXR_SEL 1
#define JXR_INVALID_HANDLE (-1)
#define JXR_1MS 1000

#define MEM_ALIGN_EVEN 31
#define MEM_ALIGN_16BIT 28

typedef signed int JXR_RESULT;

/**
 * @enum JXR_FLAG
 * @brief JXR Block Flags.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_FLAG {
   JXR_DISABLE = 0,
   JXR_ENABLE = 1
};


/**
 * @enum JXR_ONOFF
 * @brief JXR on / off Flags.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_ONOFF {
	JXR_OFF = 0,
	JXR_ON = 1
};

/**
 * @enum JXR_OPMODE
 * @brief Jxr Operation modes.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_OPMODE {
	JXR_MODE_ENCODE = 0,
	JXR_MODE_DECODE = 1
};

/**
 * @enum JXR_QMODE
 * @brief Jxr Quantization Type
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_QMODE {
   JXR_QMODE_NORMAL = 0,
   JXR_QMODE_SUPER_FINE,
   JXR_QMODE_LOSSLESS,
   JXR_QMODE_MAX /* Do not use this value */
};

/**
 * @enum JXR_ENCFORMAT
 * @brief Jxr Encoder Formats
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_ENCFORMAT {
	JXR_ENC_FORMAT_GRAY = 0,
	JXR_ENC_FORMAT_420 = 1,
	JXR_ENC_FORMAT_422 = 2,
	JXR_ENC_FORMAT_444 = 3
};

/**
 * @enum JXR_RAWFORMAT
 * @brief Jxr Raw Formats.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_RAWFORMAT {
	JXR_RAW_FORMAT_GRAY = 0,
	JXR_RAW_FORMAT_420 = 1,
	JXR_RAW_FORMAT_422 = 2,
	JXR_RAW_FORMAT_444 = 3,
	JXR_RAW_FORMAT_RGB = 4, 		/* 8bit RGB */
	JXR_RAW_FORMAT_RGB_565 = 5, /* 16bit RGB */
	JXR_RAW_FORMAT_RGB_10B = 6, /* 10bit RGB */
	JXR_RAW_FORMAT_RGB_12B = 7, /* 12bit RGB */
	JXR_RAW_FORMAT_RGB_32B = 8  /* 32bit RGB */
};

/**
 * @enum JXR_RGB
 * @brief Jxr RGB Formats.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_RGB {
	JXR_RGB_NONE = 0,
	JXR_RGB_16BIT = 4,
	JXR_RGB_8_10_12BIT = 5,
	JXR_RGB_32BIT = 6
};

/**
 * @enum JXR_PLANE
 * @brief Jxr Planes
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_PLANE {
	JXR_PLANE_ONE = 1,
	JXR_PLANE_TWO = 2,
	JXR_PLANE_THREE = 3
};

/**
 * @enum JXR_BANDS
 * @brief Jxr Bands
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_BANDS {
	JXR_BANDS_ALL = 0,
	JXR_BANDS_NO_FLEXI = 1,
	JXR_BANDS_NO_HP = 2,
	JXR_BANDS_DC_ONLY = 3
};

/**
 * @enum JXR_COMPMODE
 * @brief Jxr Component Modes
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_COMPMODE {
	JXR_COMP_UNIFORM = 0,
	JXR_COMP_SEPERATE = 1,
	JXR_COMP_INDEPENDENT = 2
};

/**
 * @enum JXR_BITDEPTH
 * @brief Jxr Bit Depth
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_BITDEPTH {
	JXR_BITDEPTH_8 = 1,
	JXR_BITDEPTH_12 = 3,
	JXR_BITDEPTH_10 = 9,
	JXR_BITDEPTH_32 = 10
};

/**
 * @enum JXR_PACKMODE
 * @brief Pack Mode Specification
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_PACKMODE {
   JXR_PACK_MODE_UNPACK = 0,	/*  Unpacked C data mode  */
   JXR_PACK_MODE_PACK = 1		/*  Packed C data mode */
};


/**
 * @enum JXR_ERROR
 * @brief Jxr error status
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_ERROR {
	JXR_ERROR_NO_ERROR 			= 0x00000000,		/* No Error. */
	JXR_ERROR_INVALID 				= 0x00000001,		/* Image invalid. */
	JXR_ERROR_TIMEOUT 			= 0x00000002,		/* Jxr operation timeout. */

	JXR_ERROR_WIDTH 				= 0x00000004,			/* Jxr Image width not 16 pixel aligned. */
	JXR_ERROR_HEIGHT 				= 0x00000008,		/* Jxr Image height not 16 pixel aligned. */

	JXR_ERROR_ADDR_SD 			= 0x00000010,			/* Jxr Image Start Address not 64bit aligned. */

	JXR_ERROR_ADDR_BA1 			= 0x00000020,		/* Plane1 start Address not 8 byte aligned. */
	JXR_ERROR_ADDR_BA2 			= 0x00000040,		/* Plane2 Start Address not 8 byte aligned. */
	JXR_ERROR_ADDR_BA3 			= 0x00000080,		/* Plane3 Start Address not 8 byte aligned. */

	JXR_ERROR_ADDR_SO1 			= 0x00000100,		/* Plane 1 Scanline offset Start Address not 8 byte aligned. */
	JXR_ERROR_ADDR_SO2 			= 0x00000200,		/* Plane 2 Scanline offset Start Address not 8 byte aligned. */
	JXR_ERROR_ADDR_SO3 			= 0x00000400,		/* Plane 3 Scanline offset Start Address not 8 byte aligned. */

	JXR_ERROR_ADDR_PO1 			= 0x00000800,		/* Plane 1 Picture offset Start Address not 8 byte aligned. */
	JXR_ERROR_ADDR_PO2 			= 0x00001000,		/* Plane 2 Picture offset Start Address not 8 byte aligned. */
	JXR_ERROR_ADDR_PO3 			= 0x00002000,		/* Plane 3 Picture offset Start Address not 8 byte aligned. */

	JXR_ERROR_ADDR_PREDIC 		= 0x00004000,	/* Jxr Image Start Address not 64bit aligned. */

	JXR_ERROR_SIZE_BITSTREAM 	= 0x00008000,
	JXR_ERROR_DCROVER 			= 0x00010000,		/* Decoded DC value out of range. */
	JXR_ERROR_SIZEOVER 			= 0x00020000,		/* Image size overflow. */
	JXR_ERROR_SOIERR 				= 0x00040000,		/* Start of Image error. */
	JXR_ERROR_NULL_POINTER 		= 0x00080000		/* Null pointer error */
};

/**
 * @enum JXR_SOFT_RESET
 * @brief Jxr soft reset
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_SOFT_RESET{
   JXR_SOFT_RESET_ENABLE = 0,
   JXR_SOFT_RESET_DISABLE = 1
};

/**
 * @enum JXR_SYS_INT_EN
 * @brief Jxr interrupt enable
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_SYS_INT_EN{
   JXR_SYS_INT_EN_DISABLE = 0,
   JXR_SYS_INT_EN_ENABLE = 1
};

/**
 * @enum JXR_COMPONENT_MODE
 * @brief Jxr component mode
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_COMPONENT_MODE{
   JXR_UNIFORM = 0,
   JXR_SEPARATE = 1,
   JXR_INDEPENDENT = 2,
   JXR_RESERVED = 3
};

/**
 * @enum JXR_IMAGE_PLANE_UNIFORM
 * @brief Jxr image plane uniform
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_IMAGE_PLANE_UNIFORM{
	JXR_EACH_TILE_SET = 0,
	JXR_SINGLE_QP_SET = 1
};

/**
 * @enum JXR_INT_COLOR_FMT
 * @brief Jxr image color format
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_INT_COLOR_FMT {
	JXR_GRAY = 0,
	JXR_YCBCR444 = 1,
	JXR_YCBCR422 = 2,
	JXR_YCBCR420 = 3
};

/**
 * @enum JXR_GRAYLEVEL
 * @brief Jxr gray level
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_GRAYLEVEL {
	JXR_GRAY_NONE = 0,
	JXR_GRAY_IMG = 4
};

/**
 * @enum JXR_IMG_SEL
 * @brief Jxr image type selete
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_IMG_SEL {
	JXR_IMG_SEL_GRAY = 0,
	JXR_IMG_SEL_RGB = 1,
	JXR_IMG_SEL_YCBCR444 = 2,
	JXR_IMG_SEL_YCBCR422 = 3,
	JXR_IMG_SEL_YCBCR420 = 4
};

/**
 * @enum JXR_RGB_IMG
 * @brief Jxr RGB image format
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_RGB_IMG {
	JXR_RGB_IMG_NONE_RGB = 0,
	JXR_RGB_IMG_565_16BIT = 4,
	JXR_RGB_IMG_8_10_12BIT = 5,
	JXR_RGB_IMG_32BIT = 6
};

/**
 * @enum JXR_YCBCR_444_IMG
 * @brief Jxr YUV444 plane
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_YCBCR_444_IMG {
   JXR_YCBCR_444_NONE = 0,
   JXR_YCBCR_444_2_PLANE = 4,
   JXR_YCBCR_444_3_PLANE = 5
};

/**
 * @enum JXR_YCBCR_422_IMG
 * @brief Jxr YUV422 plane
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_YCBCR_422_IMG {
   JXR_YCBCR_422_NONE = 0,
   JXR_YCBCR_422_1_PLANE = 4,
   JXR_YCBCR_422_2_PLANE = 5,
   JXR_YCBCR_422_3_PLANE = 6
};

/**
 * @enum JXR_YCBCR_420_IMG
 * @brief Jxr YUV420 plane
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JXR_YCBCR_420_IMG {
   JXR_YCBCR_420_NONE = 0,
   JXR_YCBCR_420_2_PLANE = 4,
   JXR_YCBCR_420_3_PLANE = 5
};


/****************************** STRUCTURES *************************************/
/**
 * @struct JXR_PROCTRL
 * @brief
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JXR_PROCTRL {
   unsigned char overlapMode;
   unsigned char tilingFlag;/* Only for Decoder */
   unsigned char flexBitsFlag;
   unsigned char trimFlexBits;
   enum JXR_BANDS bandsPresent;
};

/**
 * @struct JXR_QCNTL
 * @brief
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JXR_QCNTL{
   enum JXR_COMPMODE dcMode;
   enum JXR_COMPMODE lpMode;
   enum JXR_COMPMODE hpMode;

   unsigned char dcUniform;
   unsigned char lpUniform;
   unsigned char hpUniform;
};

/**
 * @struct JXR_QUANTVAL
 * @brief jxr q-value DC, LP, HP
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JXR_QUANTVAL { /* For Decoder, 8bits are enough for all these fields */
   unsigned short dcQC0;	/* Quant value for DC Y */
   unsigned short dcQC1;	/* Quant value for DC Cb */
   unsigned short dcQC2;	/* Quant value for DC Cr */

   unsigned short lpQC0;	/* Quant value for LP Y */
   unsigned short lpQC1;	/* Quant value for LP Cb */
   unsigned short lpQC2;	/* Quant value for LP Cr */

   unsigned short hpQC0;	/* Quant value for HP Y */
   unsigned short hpQC1;	/* Quant value for HP Cb */
   unsigned short hpQC2;	/* Quant value for HP Cr */
};

/**
 * @struct JXR_PLANEOFFSET
 * @brief jxr base image address
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JXR_PLANEOFFSET {
   unsigned int base1;
   unsigned int scanline1;
   unsigned int picture1;

   unsigned int base2;	/* Only for Decoder */
   unsigned int scanline2;
   unsigned int picture2;

   unsigned int base3;	/* Only for Decoder */
   unsigned int scanline3;
   unsigned int picture3;
};

/**
 * @struct JXR_TILEINFO
 * @brief jxr tile information structure
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JXR_TILEINFO {
   unsigned short verTile;
   unsigned short horTile;

   unsigned short width;
   unsigned short height;
};


struct JXR_IMG_HEADER {
	unsigned char grayHdr[5];
	unsigned char yccHdr[13];
};

/**
 * @struct JXR_INT_PARAMS
 * @brief jxr internal configuration structure
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JXR_INT_PARAM {
	struct JXR_PROCTRL proCntl;
	struct JXR_QCNTL qCntl;	/* encoder Q-control */
	struct JXR_QUANTVAL encQVal;	/* encoder Q-value */
	struct JXR_QUANTVAL decQVal;	/* decoder Q-value */
	struct JXR_TILEINFO tileInfo;	/* tile information structure */
};

/**
 * @struct JXR_PARAMS
 * @brief jxr configuration structure
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JXR_PARAM {
	enum JXR_RAWFORMAT decFormat; 	/* Raw Image Format */
	enum JXR_ENCFORMAT encFormat;	/* Encoded Data format */
	enum JXR_PACKMODE packMode;	/* Pack mode */
	enum JXR_BITDEPTH bitDepth;		/* Bit Depth */
	enum JXR_PLANE plane;			/* Total Number of Planes */
	enum JXR_QMODE quality;			/* Quality */
	enum JXR_OPMODE opMode; 		/* encode or decode mode select */
	struct JXR_PLANEOFFSET planeOffset; /* JXR Plane address offset */

	unsigned int timeOut;				/* semaphore timeout value */

	unsigned int width;			/* input image Width */
	unsigned int height;			/* input image Height */

	unsigned int imgBase;				/* Encoded : output / Decoder : input */
	unsigned int imgSize;				/* streams size */

	unsigned int headerBase;		/* image header base address */
	unsigned int headerSize;		/* image header size */

	unsigned int predictBA;			/* JXR Internal Memory */

	JXR_RESULT result; 			/* JXR operation result */
};

#endif /* __U_JXR_TYPE_H__ */
