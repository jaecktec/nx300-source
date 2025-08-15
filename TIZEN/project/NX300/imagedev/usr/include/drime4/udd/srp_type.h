/**
 * @file srp_type.h
 * @brief DRIMe4 SRP Structure & Enumeration Define
 * @author geunjae.yu@samsung.com
 * 2012 Samsung Electronics
*/
#ifndef __SRP_TYPE_H__
#define __SRP_TYPE_H__


#define SRP_NO_ASSERT_INT


/******************************************************************************/
/*                Enumeration                   */
/******************************************************************************/
#define SRP_SUCCESS		0
#define SRP_LOAD_OK		1
#define SRP_FAIL		(-1)
#define SRP_IRQ_FAIL		(-2)
#define SRP_TIMEOUT		(-3)
#define SRP_CLK_SET_FAIL	(-4)
#define SRP_MEM_ALLOC_FAIL	(-10)
#define SRP_MEM_FREE_FAIL	(-11)
#define SRP_MEM_NULL_POINTER	(-12)

#define	MAX_RP_GPR		15
#define	SRP_RESULT 		int



enum SRP_MODE {
	SRP_BEAUTYSHOT		= 0,
	SRP_PANORAMA		= 1,
	SRP_NDMA_READ		= 2,
	SRP_NLC			= 3,
	SRP_MODE_MAX		= 0xFF
};

/**
 * @enum SRP_STATE
 * @brief SRP processing state define
 *
 * @author Geunjae Yu
 * @note 	NONE
 */
enum SRP_STATE{
	SRP_STATE_CLOSE,
	SRP_STATE_OPEN,
	SRP_STATE_INIT,
	SRP_STATE_DEINIT,
	SRP_STATE_START,
	SRP_STATE_RUN,
	SRP_STATE_FINISH,
	SRP_STATE_GET_PARAM,
	SRP_STATE_SET_PARAM,

};

enum SRP_IMG_TYPE {
	SRP_IMG_YUV420		= 0,
	SRP_IMG_YUV422		= 1,
	SRP_IMG_YUV444		= 2,
	SRP_IMG_ARGB		= 3,
	SRP_IMG_TYPE_MAX	= 0xFF
};


/**
 * @enum SRP_COMBOX_REG
 * @brief GPR Commbox register define
 *
 * @author Geunjae Yu
 * @note 	NONE
 */
enum SRP_COMBOX_REG {
	SRP_RSTN		= 0x0, 	/** 0x000 */
	SRP_HALT		= 0x1,	/** 0x004 */
	SRP_WAKEUP_WFE		= 0x2,	/** 0x008 */
	SRP_INST_OFFSET		= 0x3,	/** 0x00C */
	SRP_IRQ			= 0x4,	/** 0x010 */
	SRP_IRQ0		= 0x5,	/** 0x014 */
	SRP_IRQ1		= 0x6,	/** 0x018 */
	SRP_IRQ2		= 0x7,	/** 0x01C */
	SRP_IRQ3		= 0x8,	/** 0x020 */
	SRP_STATUS		= 0x18,	/** 0x060 */
	SRP_HOST_IRQ		= 0x1C,	/** 0x070 */
	SRP_GPI			= 0x20,	/** 0x080 */
	SRP_GPO			= 0x24,	/** 0x090 */

	SRP_GPR0		= 0x40,	/** 0x100 */
	SRP_GPR1		,	/** 0x104 */
	SRP_GPR2		,	/** 0x108 */
	SRP_GPR3		,	/** 0x10C */
	SRP_GPR4		,	/** 0x110 */
	SRP_GPR5		,	/** 0x114 */
	SRP_GPR6		,	/** 0x118 */
	SRP_GPR7		,	/** 0x11C */

	SRP_GPR8		,	/** 0x120 */
	SRP_GPR9		,	/** 0x124 */
	SRP_GPR10 		,	/** 0x128 */
	SRP_GPR11 		,	/** 0x12C */
	SRP_GPR12 		,	/** 0x130 */
	SRP_GPR13 		,	/** 0x134 */
	SRP_GPR14 		,	/** 0x138 */
	SRP_GPR15 		,	/** 0x13C */
};


/**
 * @enum SRP_GRP_PARAM_TYPE
 * @brief GPR Parameter type define
 *
 * @author Geunjae Yu
 * @note 	NONE
 */
enum SRP_GRP_PARAM_TYPE {
	GPR_TYPE_VALUE	= 0x0,
	GPR_TYPE_ADDR	= 0x1,
	GPR_TYPE_OTHER,
};



/**
 * @struct SRP_Buf_Info
 * @brief
 *
 * @author Geunjae Yu
 * @note 	NONE
 */
struct SRP_Buf_Info {
	unsigned int size;
	unsigned int index;
	SRP_RESULT result;
};


 /**
 * @struct SRP_Combox_param
 * @brief
 *
 * @author Geunjae Yu
 * @note 	NONE
 */
struct SRP_GPR_param {
	unsigned int num;
	unsigned int value;
	unsigned int type;
};


/**
 * @struct SRP_Buf_Info
 * @brief Combox regster info structure
 *
 * @author Geunjae Yu
 * @note 	NONE
 */
struct SRP_Combox_Info {
	unsigned int numParam;
	struct SRP_GPR_param param[MAX_RP_GPR+1];
};


/**
 * @struct SRP_Code_Info
 * @brief srp code files info
 *
 * @author Geunjae Yu
 * @note 	NONE
 */
struct SRP_Code_Info {
	struct SRP_Buf_Info cgafile;
	struct SRP_Buf_Info vliwfile;
	struct SRP_Buf_Info datafile;
	char *cgafileName;
	char *vliwName;
	char *dataName;

	unsigned int cgaAddr;
	unsigned int vliwAddr;
	unsigned int dataAddr;

	enum SRP_MODE mode;
};


/**
 * @struct SRP_Img_Info
 * @brief input source image info structure
 *
 * @author Geunjae Yu
 * @note ImgNum is input image number(0(default),1,2, ,,,, N-1)
 */
struct SRP_Img_Info {
	unsigned int addr;
	unsigned int size;
	unsigned int gpr_offset;

	unsigned int ImgNum;

	unsigned int ImgW;
	unsigned int ImgH;
	unsigned int ImgStride;

	enum SRP_IMG_TYPE ImgType;
};

struct SRP_Addrs {
	unsigned int cgaAddr;
	unsigned int vliwAddr;
	unsigned int dataAddr;
	unsigned int imgAddr;
	unsigned int outAddr;
};

/**
 * @struct SRP_Params
 * @brief SRP Parameters structure
 *
 * @author Geunjae Yu
 * @note 	NONE
 */
struct SRP_Params {
	struct SRP_Code_Info codeInfo;

	struct SRP_Img_Info imgInfo;
	struct SRP_Img_Info outInfo;

	struct SRP_Combox_Info comboxInfo;

	enum SRP_STATE state;
	unsigned int timeOut;			 /**<  response waiting time out */
	SRP_RESULT result;
};

/**
 * @struct SRP_MSRAM_param
 * @brief SRP MSRAM Parameters structure
 *
 * @author NHK
 * @note 	NONE
 */
struct SRP_MSRAM_param {
	unsigned int offset;
	int value;
};


#endif   /* __SRP_TYPE_H__ */
