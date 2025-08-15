/**
 * @file jpeg_type.h
 * @brief DRIMe4 jpeg Structure & Enumeration Define
 * @author JinHyoung An <jh0913.an@samsung.com>
 * 20122 Samsung Electronics
*/
#ifndef __U_JPEG_TYPE_H__
#define __U_JPEG_TYPE_H__

/******************************************************************************/
/*                Enumeration                   */
/******************************************************************************/
#define	JPEG_SUCCESS	 		    	0
#define	JPEG_FAIL			   		(-1)
#define	JPEG_IRQ_FAIL			   	(-2)
#define	JPEG_NULL_CALLBACK		   (-3)
#define	JPEG_ENC_SEMA_TIMEOUT		(-4)
#define	JPEG_DEC_SEMA_TIMEOUT		(-5)
#define	JPEG_NULL_POINTER		   (-6)
#define	JPEG_INVALID_PARAM		   (-7)
#define	JPEG_STREAM_SIZE_ERROR     (-8)
#define	JPEG_STREAM_SIZE_OVERFLOW 	(-9)
#define	JPEG_READ_STATUS_ERR		  	(-10)
#define	JPEG_STATUS_INCOMPLETE	   (-11)
#define	JPEG_INVALID_INT_NUM		  	(-12)
#define	JPEG_CMA_ALLOC_FAIL		  	(-13)
#define	JPEG_CMA_FREE_FAIL		  	(-14)
#define	JPEG_CMA_NULL_POINTER		(-15)
#define	JPEG_UNSUPPORTED_FORMAT 	(-16)

#define JPEG_NULL 			NULL
#define JPEG_ZERO     			0
#define JPEG_TRUE 			true /* true */
#define JPEG_FALSE 			false /* false */
#define JPEG_SEL 				0
#define JPEG_CLR_ALL_INT 	0x3F
#define YUV422 				1
#define YUV420 				2
#define CHECK_C0V_FIELD 	0xF
#define CHECK_LSB_3BIT		29
#define CHECK_LSB_4BIT		28
#define EOI 					0xD9
#define DRI_VAL                       0x4

#define NUM_OF_HUFF_TABLE 2
#define NUM_OF_HUFF_DC 4
#define NUM_OF_HUFF_DCVAL 3
#define NUM_OF_HUFF_AC 4
#define NUM_OF_HUFF_ACVAL 41

#define NUM_OF_QTBL 4
#define NUM_OF_QVAL 16


typedef signed int JPEG_RESULT;

/**
 * @enum JPEG_FLAG
 * @brief 레지스터 설정시에 enable/disable 설정.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JPEG_FLAG {
	JPEG_DISABLE = 0,	/**< Disable flag  */
	JPEG_ENABLE = 1	/**< Enable flag  */
};

/**
 * @enum JPEG_INTMASK
 * @brief JPEG interrupt mask/unmask
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JPEG_INTMASK{
	JPEG_UNMASK = 0,	/**< unmask int  */
	JPEG_MASK = 1	/**< mask int */
};

/**
 * @enum JPEG_QUALITY
 * @brief Encode시에 jpeg 영상의 화질을 결정.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	화질을 높을 수록 파일 용량이 늘어나게 됨.
 */
enum JPEG_QUALITY {
	JPEG_QUALITY_00,
	JPEG_QUALITY_01,
	JPEG_QUALITY_02,
	JPEG_QUALITY_03,
	JPEG_QUALITY_04,
	JPEG_QUALITY_05,
	JPEG_QUALITY_06,
	JPEG_QUALITY_07,
	JPEG_QUALITY_08,
	JPEG_QUALITY_09, /**<< Best Image Quality Supported */
	JPEG_QUALITY_MAX = JPEG_QUALITY_09 + 1,	/**< Number of qualities supported */
	JPEG_QUALITY_NORMAL = JPEG_QUALITY_02, /**< Image Quality Normal */
	JPEG_QUALITY_FINE = JPEG_QUALITY_05, /**< Image Quality Fine */
	JPEG_QUALITY_SUPERFINE = JPEG_QUALITY_08 /**< Image Quality Super Fine */
};

/**
 * @enum JPEG_OpMode
 * @brief JPEG block의 동작 모드 설정.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JPEG_MODE {
	JPEG_MODE_ENCODE = 0,	/**<  Encode Operation. */
	JPEG_MODE_DECODE = 1	/**<  Decode Operation. */
};

/** Endian Configurations. */
/**
 * @enum JPEG_Endian
 * @brief Endian 모드 설정.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JPEG_ENDIAN {
   JPEG_ENDIAN_LITTLE = 0,	/**<  Little Endian. */
   JPEG_ENDIAN_BIG = 1		/**<  Big Endian.  */
};

/**
 * @enum JPEG_Format
 * @brief JPEG file의 format설정.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note
 */
enum JPEG_FORMAT {
	JPEG_FORMAT_420 = 0,			 /**<  JPEG 420 Format. */
	JPEG_FORMAT_422 = 1,			 /**<  JPEG 422 Format. */
	JPEG_FORMAT_UNSUPPORTED = 2	/**<  JPEG NOT SUPPORTED Format. */
};

/**
 * @enum JPEG_PackMode
 * @brief C data가 pack/unpack 설정.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note
 */
enum JPEG_PACK_MODE {
	JPEG_PACK_MODE_UNPACK = 0,	/**<  Unpacked C data mode */
	JPEG_PACK_MODE_PACK = 1		/**<  Packed C data mode */
};

/**
 * @enum JPEG_FIELD_MODE
 * @brief JPEG file field mode 설정
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	현재 JPEG_FIELD_MODE_INTERLACE만 지원 됨.
 */
enum JPEG_FIELD_MODE{
	JPEG_FIELD_MODE_INTERLACE = 0,	/**<  Interlaced data mode */
	JPEG_FIELD_MODE_FRAME = 1			/**<  Frame data mode */
};

/**
 * @enum JPEG_ACCCMD
 * @brief JPEG 내부 sub Block의 reset bit.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JPEG_ACCCMD {
	JPEG_ACC_JFRST = 0,	/**< JPEG IF RESET */
	JPEG_ACC_JPRST = 1,	/**< JPEG IP RESET */
	JPEG_ACC_DMARST = 2,	/**< ACC DMA RESET */
	JPEG_ACC_ALLRST = 3	/**< RESET ALL */
};

/**
 * @enum JPEG_JPCMD
 * @brief JPEG IP Block의 block operation start set.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JPEG_JPCMD {
	JPEG_JP_OPSTART = 0,		/**< JPEG IP OPERATION START */
	JPEG_JP_OPRESTART = 1,	/**< JPEG IP OPERATION RESTART */
	JPEG_JP_SOFTRST = 2		/**< JPEG IP SOFT RESET */
};

/**
 * @enum JPEG_JFCMD
 * @brief JPEG input/output address의 start/stop
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	JF_START_IMG : input img start. JF_START_SD : output img start.
 */
enum JPEG_JFCMD {
	JPEG_JF_START_IMG = 0,	/**< Image Start Command */
	JPEG_JF_START_SD = 1,		/**< Stream Start Command */
	JPEG_JF_STOP_IMG = 2,		/**< Image Stop Command */
	JPEG_JF_STOP_SD = 3		/**< Stream Stop Command */
};

/**
 * @enum JPEG_PROCESS
 * @brief JPEG Block의 processing status bit.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JPEG_PROCESS_STATUS {
   JPEG_JP_NOREND = 0,
   JPEG_JP_ERREND = 1,
   JPEG_JP_ERRSTP = 2,
   JPEG_JP_MKDRSWT = 3,
   JPEG_JP_MKSRSWT = 4
};

/**
 * @enum JPEG_JPINT_MASK
 * @brief JPEG IP block interrupt bit number.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JPEG_JPINT_MASK {
	JPEG_JPINT_FQHMSK = 0,
	JPEG_JPINT_DRIMSK = 1,
	JPEG_JPINT_MKDMSK = 2,
	JPEG_JPINT_MKSMSK = 3,
	JPEG_JPINT_MAX = 4
};


/**
 * @enum JPEG_Status
 * @brief JPEG Block의 status를 알려줌.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
enum JPEG_STATUS {
   JPEG_STATUS_SUCCESS = 0,				/**<  Success. */
   JPEG_STATUS_FINISHED_WITH_ERRORS,	/**<  Finished with Error(s). */
   JPEG_STATUS_STOP_WITH_ERRORS			/**<  Stopped with Error(s). */
};

/**
 * @enum JPEG_ERROR
 * @brief JPEG Error status
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note
 */
enum JPEG_ERROR {
	JPEG_ERROR_NO_ERROR 			= 0x00000000,	/**< No Error. */
	JPEG_ERROR_SOIERR 				= 0x00000001,	/**< Start of Image error. */
	JPEG_ERROR_DRIVERR 				= 0x00000002, 	/**< Missing DRI marker. */
	JPEG_ERROR_DRIMERR 			= 0x00000004, 	/**< Mis-match between DRI marker & RSTm marker interval. */
	JPEG_ERROR_SOFDERR 			= 0x00000008, 	/**< SOF 1 - 15 Marker is Detected. */
	JPEG_ERROR_SOFPERR 			= 0x00000010, 	/**< Bit precision of SOF Marker not 8 bits. */
	JPEG_ERROR_SOFCERR 			= 0x00000020, 	/**< Nf in SOF is not 1/3/4. */
	JPEG_ERROR_SOSCERR 			= 0x00000040, 	/**< Ns in SOS Marker not equal to Nf in SOF marker. */
	JPEG_ERROR_FQHERR 				= 0x00000080,	/**< SOF / DQT / DHT Marker not detected before SOS. */
	JPEG_ERROR_DQTPERR 			= 0x00000100, 	/**< Bit precision of DQT Marker not 8 bits. */
	JPEG_ERROR_SIZEOVER			= 0x00000200,	/**< Image size overflow. */
	JPEG_ERROR_DCROVER 			= 0x00000400, 	/**< Decoded DC value out of range. */
	JPEG_ERROR_COMDET 				= 0x00000800,	/**< Comment Marker Detected. */
	JPEG_ERROR_APPDET 				= 0x00001000,	/**< APPn Marker Detected. */

	JPEG_ERROR_ADDR_JPEG 			= 0x00010000,	/**< JPEG Image Start Address not 8 byte alligned. */
	JPEG_ERROR_DELTA_C 			= 0x00020000,	/**< C Data Stride  not 8 byte alligned. */
	JPEG_ERROR_ADDR_CR1 			= 0x00040000,	/**< Odd Cr Data Start Address not 8 byte alligned. */
	JPEG_ERROR_ADDR_CR0 			= 0x00080000,	/**< Even Cr Data Start Address not 8 byte alligned. */
	JPEG_ERROR_ADDR_CB1 			= 0x00100000,	/**< Odd Cb Data Start Address not 8 byte alligned. */
	JPEG_ERROR_ADDR_CB0 			= 0x00200000,	/**< Even Cb Data Start Address not 8 byte alligned. */
	JPEG_ERROR_DELTA_Y 				= 0x00400000,	/**< Y Data Stride not 8 byte alligned. */
	JPEG_ERROR_ADDR_Y1				= 0x00800000,	/**< Odd Y Data Start Address not 8 byte alligned. */
	JPEG_ERROR_ADDR_Y0 			= 0x01000000,	/**< Even Y Data Start Address not 8 byte alligned. */
	JPEG_ERROR_HEIGHT	 			= 0x02000000,	/**< JPEG Image height not 16 pixel alligned. */
	JPEG_ERROR_WIDTH 				= 0x04000000,	/**< JPEG Image width not 16 pixel alligned. */
	JPEG_ERROR_TIMEOUT 			= 0x08000000,	/**< JPEG operation timeout. */
	JPEG_ERROR_INVALID 				= 0x10000000,	/**< Image invalid. */
	JPEG_ERROR_INVALID_FORMAT 	= 0x20000000, 	/**< invalid format. */
	JPEG_ERROR_NULL_POINTER 		= 0x40000000 	/**< invalid format. */
};

/**
 * @struct JPEG_HUFFMAN_VAL
 * @brief JPEG Huffman Table.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JPEG_HUFFMAN_VAL {
	unsigned int dcBit[NUM_OF_HUFF_DC];			/**<  number of codes */
	unsigned int dcHuffVal[NUM_OF_HUFF_DCVAL]; 	/**<  number of group */
	unsigned int acBit[NUM_OF_HUFF_AC];			/**<  AC number of codes */
	unsigned int acHuffVal[NUM_OF_HUFF_ACVAL];	/**<  AC number of group */
};

/**
 * @struct JPEG_HuffmanTable
 * @brief JPEG Huffman Table Set.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JPEG_HUFFMAN_TABLE {
   struct JPEG_HUFFMAN_VAL *huffTbl[NUM_OF_HUFF_TABLE]; /**<  Huffman table 0 and 1 */
};

/**
 * @struct JPEG_QuantTbl
 * @brief JPEG Quantization Value.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JPEG_QUANTIZER{
   unsigned int quantVal[NUM_OF_QVAL]; /**<  Quantization Value */
};
/**
 * @struct JPEG_QuantizerTable
 * @brief JPEG Quantization Table Set
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JPEG_QUANTIZER_TABLE{
	struct JPEG_QUANTIZER *quantTbl[NUM_OF_QTBL]; /**<  Quantization table 0 - 3 */
};

/**
 * @struct JPEG_Base
 * @brief JPEG Encode/Decode base address.
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JPEG_BASEADDR {
	unsigned int y0Start;	/**<  Y data even line Start Address. */
	unsigned int y1Start;	/**<  Y data odd line Start Address. */

	unsigned int cb0Start;	/**<  Cb0 data even line Start Address. In case of pack mode, this is address for C data even lines. */
	unsigned int cb1Start;	/**<  Cb1 data even line Start Address. In case of pack mode, this is address for C data odd lines. */

	unsigned int cr0Start;	/**<  Cr0 data even line Start Address. */
	unsigned int cr1Start;	/**<  Cr1 data odd line Start Address. */

	int deltaY;					/**<  Y data Stride. */
	int deltaC;					/**<  C data Stride. */

	unsigned int jpegAddr;	/**<  Input base for Decoder, Output base for Encoder */
};

/**
 * @struct JPEG_CONFIG
 * @brief JPEG encode/decode config structure
 *
 * @author JinHyoung An <jh0913.an@samsung.com>
 * @note 	NONE
 */
struct JPEG_CONFIG {
	enum JPEG_FORMAT format;		/**<  Data format. */
	enum JPEG_PACK_MODE packMode;	/**<  Pack mode. */
	enum JPEG_FIELD_MODE fieldMode;  /**<  interlace / frame mode. */
	struct JPEG_QUANTIZER_TABLE *qualityPtr;

	unsigned int width;				/**<  Image Width */
	unsigned int height;				/**<  Image Height */

	unsigned int streamSize;		/**<  JPEG image size. */
	struct JPEG_BASEADDR baseAddr;		/**<  structure holding all base addresses */

	unsigned long timeOut;			/**<  response waiting time out */
	unsigned short maxEncodedSize; /**<  Limit image size on Encoding. */

	JPEG_RESULT result;				/**<  Operation Result */
};
#endif /* __U_JPEG_TYPE_H__ */
