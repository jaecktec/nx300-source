#ifndef __OT_TYPEDEF_H__
#define __OT_TYPEDEF_H__


/*******************************************************************************
* Include
*******************************************************************************/

/*******************************************************************************
* Macro define
*******************************************************************************/
#ifndef NULL
#define NULL	0
#endif	/* NULL */

#define null 0


/*******************************************************************************
* Enum & Structure Define
*******************************************************************************/
#define ONCAMERA
#ifndef ONCAMERA
// 삼성카메라에 이미 정의되어있는 구조체로, PC에서 테스트를 위해서 동일하게 정의함.
typedef struct FDRECT
{
    long left;
    long top;
    long width;
    long height;
    unsigned char enable;
} FDRECT;
// 삼성카메라에 이미 정의되어있는 구조체로, PC에서 테스트를 위해서 동일하게 정의함.
typedef struct FD_INFO
{
    FDRECT boundRect[MAX_OBJ_NUM];  //얼굴좌표정보
    FDRECT eyeR[MAX_OBJ_NUM];       //오른쪽눈좌표정보
    FDRECT eyeL[MAX_OBJ_NUM];       //왼쪽눈좌표정보
    long angle[MAX_OBJ_NUM];        //얼굴각도 (0,-30,+30,-60,+60,-90,+90)
    long smile[MAX_OBJ_NUM];        //Smile 여부(score value:0~100)
    long blink[MAX_OBJ_NUM];        //블링크 여부(score value:0~100)
    long id[MAX_OBJ_NUM];			 //얼굴인인ID
    long select;                     //큰얼굴 (0/1/2…./9)
    long cnt;                        //얼굴개수 (1/2/3/…/10)
    unsigned char enable;            //얼굴유무 (0/1)
} FD_INFO;
#else
/**
@brief 사각형의 정보를 저장하는 구조체
*/
#if 1
typedef struct OT_RECT
{
	//! 사각형의 왼쪽 x 좌표값
    int left;
	//! 사각형의 위쪽 y 좌표값
    int top;
	//! 사각형의 오른쪽 x 좌표값
    int right;
	//! 사각형의 아래쪽 y 좌표값
    int bottom;
} OT_RECT;

#else
typedef struct RECT
{
	//! 사각형의 왼쪽 x 좌표값
    int left;
	//! 사각형의 위쪽 y 좌표값
    int top;
	//! 사각형의 오른쪽 x 좌표값
    int right;
	//! 사각형의 아래쪽 y 좌표값
    int bottom;
} RECT;

typedef struct OT_INFO
{
    RECT boundRect[MAX_OBJ_NUM];  //얼굴좌표정보
    int id[MAX_OBJ_NUM];
    int select;                     //선택 
    int cnt;                        //개수
} OT_INFO;
#endif
#endif
typedef struct tagOT_POINT {
    int x;
    int y;
} OT_POINT;

#ifndef ot_max
#define ot_max(a,b)            (((a) > (b)) ? (a) : (b))
#endif

#ifndef ot_min
#define ot_min(a,b)            (((a) < (b)) ? (a) : (b))
#endif

/*******************************************************************************
* typedefs
*******************************************************************************/
#undef UINT
typedef unsigned int UINT;

#if 0
#undef INT
typedef int INT;

#undef ULONG
typedef unsigned long ULONG;

#undef UCHAR
typedef unsigned char	UCHAR;

#undef USHORT
typedef unsigned short	USHORT;

#undef CHAR
typedef char	CHAR;

#undef SHORT
typedef short	SHORT;


#undef VOID
typedef void	VOID ;
#endif
#endif //__OT_TYPEDEF_H__

