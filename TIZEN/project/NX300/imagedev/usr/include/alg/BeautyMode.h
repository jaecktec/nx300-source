//==============================================================================
// BeautyMode.h - 2008.07.28 - Kim, Seunghun
//==============================================================================
#ifndef	__BEAUTYMODE_H
#define	__BEAUTYMODE_H

/*====== define return value ======*/
typedef enum _BEAUTYMODE_ERR_DEFINE
{
	BEAUTYMODE_ERR_TYPE_NORMAL_RESULT,				// 정상 처리
	BEAUTYMODE_ERR_TYPE_EYE_CNT_ZERO,				// EYE정보 이상
	BEAUTYMODE_ERR_TYPE_IN_IMG_WIDTH_SHORT,			// Input Image의 가로 길이가 너무 작은 경우, 처리 안함
	BEAUTYMODE_ERR_TYPE_IN_IMG_HEIGHT_SHORT,		// Input Image의 세로 길이가 너무 작은 경우, 처리 안함
	BEAUTYMODE_ERR_TYPE_IN_IMG_WIDTH_ODD,			// Input Image의 가로 길이가 홀수인 경우, 처리 안함
	BEAUTYMODE_ERR_TYPE_IN_IMG_HEIGHT_ODD,			// Input Image의 세로 길이가 홀수인 경우, 처리 안함
	BEAUTYMODE_ERR_TYPE_UNKNOWN_RETOUCHLEVEL,		// RetouchLevel입력레벨 범위가 아님.
} BEAUTYMODE_ERR_DEFINE;

typedef enum _YBR_IMAGE_TYPE 
{ 
	YBR422_2CH, //YYYY....YYYYUVUV....UVUV		-> D3,D4
	YBR422_3CH, //YYYY....YYYYUU....UUVV....VV	-> Fujitsu
} YBR_IMAGE_TYPE;

typedef struct
{
	unsigned long image_type;	// YBR422_2CH, YBR422_3CH
    unsigned long width;		// 영상 가로축 길이, Ydata기준
	unsigned long height;		// 영상 세로축 길이, Ydata기준
	unsigned long ch1_row_size;	// YBR422_2CH  : width+nullpixelsize, YBR422_3CH : width+nullpixelsize
	unsigned long ch2_row_size;	// YBR422_2CH : width+nullpixelsize , YBR422_3CH : width/2+nullpixelsize
	unsigned long ch3_row_size;	// YBR422_2CH : no use, YBR422_3CH : width/2+nullpixelsize
    unsigned char *data_ch1;	// YBR422_2CH : YYYY ,  YBR422_3CH : YYYY
	unsigned char *data_ch2;	// YBR422_2CH : UVUV,   YBR422_3CH : UUUU
	unsigned char *data_ch3;	// YBR422_2CH : no use, YBR422_3CH : VVVV
} YBR_IMGDATA;

typedef struct
{
    signed long left;
    signed long top;
    signed long width;
    signed long height;
	signed long enable;
}BEAUTY_RECT;

typedef struct
{
	unsigned long y_min;
	unsigned long y_max;
	unsigned long cb_min;
	unsigned long cb_max;
	unsigned long cr_min;
	unsigned long cr_max;
}COLOR_RANGE;

#define MAX_NUM_PAIR_OF_EYE	10
typedef struct
{
    BEAUTY_RECT Leye[MAX_NUM_PAIR_OF_EYE];
    BEAUTY_RECT Reye[MAX_NUM_PAIR_OF_EYE];
    signed long rotation[MAX_NUM_PAIR_OF_EYE];
    signed long cnt;
}BEAUTY_EYE_INFO;

typedef unsigned long	BEAUTYMODE_ERR_TYPE;

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */
	// 처리결과에 의문이 있을시 함수 리턴값을 BEAUTYMODE_ERR_DEFINE에서 참조.
	// 입력 및 출력 YBR_IMGDATA 구조체 참조.
	// RetouchLevel : 0~36
	// FD정보 사용시 BEAUTY_EYE_INFO 구조체 변수 입력
	
	// FD+ED가 없는 경우 사용. 카메라에서는 사용하지 않음.
	BEAUTYMODE_ERR_TYPE SEC_Face_Retouch(YBR_IMGDATA *Img, unsigned long RetouchLevel);
	// 카메라 적용시 사용할 함수. FD+ED가 선행되어야 함.
	BEAUTYMODE_ERR_TYPE SEC_Face_Retouch_FD(YBR_IMGDATA *Img, BEAUTY_EYE_INFO *eyeInfo, unsigned long RetouchLevel);
	// 사용 안함. 디버그용 함수
	BEAUTYMODE_ERR_TYPE Skin_Segmentation(YBR_IMGDATA *Img, BEAUTY_EYE_INFO *eyeInfo);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __BEAUTYMODE_H */
//==============================================================================
// End of BeautyMode.h
//==============================================================================