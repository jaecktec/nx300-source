#ifndef __ARCSOFT_3D_PANORAMA_ARCSOFT_H__
#define __ARCSOFT_3D_PANORAMA_ARCSOFT_H__



#include "amcomdef.h"
#include "asvloffscreen.h"


#ifdef __cplusplus
extern "C" {
#endif

#define DIR_NONE		0
#define DIR_TO_LEFT		1
#define DIR_TO_RIGHT	2
#define DIR_TO_UP		3
#define DIR_TO_DOWN		4

MRESULT A3DPanorama_Create(MByte* pWorkBuf, MDWord dwBufSize, MLong lPreWidth, MLong lPreHeight,MLong lWidth, MLong lHeight);
MRESULT A3DPanorama_Process(ASVLOFFSCREEN* pFullImg, ASVLOFFSCREEN* pSmallImg, MLong *pDir, MPOINT* pMove, MLong *pMakeStitchFlag, MLong *pAngle);
MRESULT A3DPanorama_Stitch(ASVLOFFSCREEN* pResultImg);
void	A3DPanorama_Destroy(void);

#ifdef __cplusplus
}
#endif

#endif /*__ARCSOFT_3D_PANORAMA_ARCSOFT_H__*/


