/////////////////////////////////////////////////////////////////////////////
//
//  LensInfoControl.h
//
//  SAMSUNG Digital Imaging CO.,LTD. PROPRIETARY INFORMATION.
//  The following contains information proprietary to
//  SAMSUNG Digital Imaging CO.,LTD., and may not be copied
//  nor disclosed except upon written agreement
//  by SAMSUNG Digital Imaging CO.,LTD..
//
//  Copyright (C) 2009 SAMSUNG Digital Imaging CO.,LTD. All rights reserved.
//
//!	@file		LensInfoControl.h
//!	@brief
//!	@author		euihwa.noh
//!	@date		updating history
//! -			2009/03/17 1st version
/////////////////////////////////////////////////////////////////////////////

#ifndef __LENS_PROPERTY_CONTROL_H__
#define __LENS_PROPERTY_CONTROL_H__

//#include "LensPlatformInterface.h"

#include "LensNotifier.h"
#include "LensDataTable.h"
#include "LensErrors.h"
//#include "LensProperty.h"
#include <diosal/fx_msgqueue.h>
#include <diosal/fx_semaphore.h>
#include <diosal/fx_eventflag.h>
#include <diosal/PlatDataTypes.h>


#define MAX_ZOOM_18_200		(23)
#define MAX_ZOOM			(18)
#define MAX_IMAGE_HIGHT		(8)
#define IMAGE_HIGHT			(4)
#define MAX_IRIS_CODE		(5)
#define MAX_DISTANCE_CODE	(3)
#define MAX_RAY_ANGLE_COUNT	(4)

class CLensInfoControl: public ILensNotifier
{
public:
	static CLensInfoControl* GetInstance(void);	

private:
	
	CLensInfoControl();
	virtual ~ CLensInfoControl();
	explicit CLensInfoControl(const CLensInfoControl &);
	CLensInfoControl & operator=(const CLensInfoControl &);	

public:

	enum{
		FROM_INFO,
		FROM_LENS,
		FROM_ASYNC
	};

	INT GetSpecificDataLength(INT iIndex, ULONG *pulLength);
	INT GetSpecificDataNum(INT iIndex, ULONG *pulNum);

// Get General Data
	INT GetGeneralStandardVer(const WORD **ppwData); 
	INT GetGeneralManufacturer(const char **ppsData); 
	INT GetGeneralUserDisplayModel(const char **ppsData); 
	INT GetGeneralModel(const char **ppsData); 
	INT GetGeneralDeviceVersion(const char **ppsData); 
	INT GetGeneralSerialNumber(const char **ppsData); 

// Get Lens ID & Lens Type	
	INT GetSpecificLensID(const WORD **ppwData);
	INT GetSpecificLensTypeOptical(const BYTE *pbData);
	INT GetSpecificLensTypeMecha(const BYTE *pbData); 
	INT GetSpecificLensTypeAccessary(const BYTE *pbData);
	INT GetSpecificLensTypeAFFunction(const BYTE *pbData);
	INT GetSpecificLensTypeAFActuator(const BYTE *pbData);
	INT GetSpecificLensTypeFocusLimit(const BYTE *pbData);
	INT GetSpecificLensTypeZoomFunction(const BYTE *pbData); 
	INT GetSpecificLensTypeZoomActuator(const BYTE *pbData); 
	INT GetSpecificLensTypeIrisFunction(const BYTE *pbData);
	INT GetSpecificLensTypeOISFunction(const BYTE *pbData);
	INT GetSpecificLensTypeOISSystem(const BYTE *pbData);
	INT GetSpecificLensTypeOperationSW(const BYTE *pbData);
	INT GetSpecificLensTypeMovieEnable(const BYTE *pbData);
	INT GetSpecificLensTypeLDC(const BYTE *pbData); 
	INT GetSpecificLensTypeLensSegment(const BYTE *pbData); 
	INT GetSpecificLensTypeISetting(const BYTE *pbData); 
	INT GetSpecificLensTypeReserved(const BYTE *pbData); 

// Get Specific Data 	
	INT GetSpecificCommunicationClock(const WORD **ppwData);
	INT GetSpecificFocusingSpeed(const BYTE **ppbData);
	INT GetSpecificAFInfPosition(const WORD **ppwData);
	INT GetSpecificAFInfPositionTemp(const BYTE **ppbData);
	INT GetSpecificFocusingAmount(const WORD **ppwData);
	INT GetSpecificAFNearestMechaLimit(const WORD **ppwData);
	INT GetSpecificFocusPaticularAttribute(const BYTE **ppbData);
	INT GetSpecificFocusBackLash(const BYTE **ppbData); 
	INT GetSpecificIrisSpeed(const WORD **ppwData);
	INT GetSpecificActualFocalLength(const WORD **ppwData);
	INT GetSpecificNominalFocalLength(const WORD **ppwData);
	INT GetSpecificWideActualFNumber(const BYTE **ppbData);
	INT GetSpecificOpenActualFNumber(const BYTE **ppbData);
	INT GetSpecificNorminalFNumber(const BYTE **pbData);
	INT GetSpecificOISCompensationAbility(const BYTE **pbData);
	INT GetSpecificKValue(const WORD **ppwData);
	INT GetSpecificDValue(const ULONG **ppulData);
	INT GetSpecificDeltaIB(const WORD **ppwData);
	INT GetSpecificDeltaIBOffsetCoeff(const float **ppwData);
	INT GetSpecificTNumber(const BYTE **ppbData);
	INT GetSpecificExtPupilPosition(const WORD **ppwData);
	INT GetSpecificImageCircle(const WORD **ppwData);
	INT GetSpecificRelativeIlluminance(const WORD **ppwData);
	INT GetSpecificDistortion(const float **ppfData);
	INT GetSpecificLateralChromaticAberration(const float **ppfData);
	INT GetSpecificColorContribution(const WORD **ppwData);
	INT GetSpecificeDeltaIBF(const WORD **ppfData);

#ifdef LENS_SPEC_VER1007
	INT GetSpecificDeltaAVCoeff(const float **ppfData);
	INT GetSpecificFalseIrisCoeff(const float **ppfData);
	INT GEtSpecificWideActualFNumberFI(const BYTE **pbData);
	INT GetSpecificOpenActualFnumberFI(const BYTE **pbData); 
#endif
#ifdef LENS_SPEC_VER1008
	INT GetSpecificFocusRangeInfo(const ULONG **pbData); 
#endif

#ifdef LENS_SPEC_VER1009
	INT GetSpecificFocusLimitInfo(const ULONG **pbData); 
#endif
#ifdef LENS_SPEC_VER1011A
	INT GetSpecificExtPupilPositionDt(const ULONG **pbData);
	INT GetSpecificRayAngleExtPupil(const ULONG **pbData);
#endif
#ifdef LENS_SPEC_VER1012
	INT GetSpecificRelativeIlluminance3D(const ULONG **pbData);
	INT GetSpecificWideActualFNumber3D(const BYTE **pbData);
	INT GetSpecificOpenActualFNumber3D(const BYTE **pbData);
	INT GetSpecificNorminalFNumber3D(const BYTE **pbData);
	INT GetSpecificTNumber3D(const BYTE **pbData);
	INT GetSpecificColorContribution3D(const WORD **ppwData);
#endif
#ifdef LENS_SPEC_VER1014
	INT GetSpecificZoomSpeed(const WORD **ppwData);
#endif
#ifdef LENS_SPEC_VER1015
	INT GetSpecificFocusRangeInfoDupl(const ULONG **pbData);
#endif

// Get Property Data
	INT GetPropertyCommunicationMode(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyElectricMFPermission(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyFocusMode(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyFocusLimit(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyTiltFunction(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyShiftFunction(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyZoomPoint(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyIrisPoint(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyOISAvailability(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyTemperature(WORD *pwData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyFocusPosition(WORD *pwData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyZoomTrackingPermission(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyOperationMethodPermission(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetPropertyMFRingEventProhibition(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL); 
#ifdef LENS_SPEC_VER1010
	INT GetPropertyThreeDimApparatus(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL); 
#endif
#ifdef LENS_SPEC_VER1015
	INT GetPropertyZoomPointDt(WORD *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);

#endif

#ifdef LENS_SPEC_VER1018
	INT GetZoomSpeed(WORD *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT GetMFSensitivity(BYTE *pbData, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
#endif

// Set Property Data 
	INT SetPropertyCommunicationMode(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyElectricMFPermission(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyFocusMode(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyFocusLimit(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyTiltFunction(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyShiftFunction(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyZoomPoint(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyIrisPoint(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyOISAvailability(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyTemperature(WORD Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyFocusPosition(WORD Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyZoomTrackingPermission(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyOperationMethodPermission(BYTE Data, ILensNotifier *pNotify = NULL);
	INT SetPropertyMFRingEventProhibition(BYTE Data, ILensNotifier *pNotify = NULL); 
#ifdef LENS_SPEC_VER1010
	INT SetPropertyThreeDimApparatus(BYTE Data, ILensNotifier *pNotify = NULL);
#endif

#ifdef LENS_SPEC_VER1014
	INT SetPropertyElectricZoomPermission(BYTE Data, ILensNotifier *pNotify = NULL);
#endif

#ifdef LENS_SPEC_VER1015
	INT SetPropertyZoomPointDt(WORD Data, ILensNotifier *pNotify = NULL);
#endif

#ifdef LENS_SPEC_VER1018
	INT SetPropertyZoomSpeed(WORD Data, bool IsMovie, ILensNotifier *pNotify = NULL);
	INT	SetPropertyMFSensitivity(BYTE Data, ILensNotifier * pNotify = NULL); 
#endif
	
	INT RegisterCallback(ULONG lId, ICallback *pCallback); 
	
	INT UnRegisterCallback(ULONG lId, ICallback *pCallback);
	void response_notifier( ULONG iCode=0, ULONG lParam = 0L );
	void complete_notifier( ULONG iCode=0, ULONG lParam = 0L ){}
	void complete_notifier2( ULONG iCode=0, ULONG lParam = 0L ){}

	void DebugDisplay(int iProperty, bool blSet, BYTE *pbData); 

	INT  GetCurrentNominalFocalLength(WORD *pwFocalLength,INT iWhere = FROM_LENS); 

	//for AF
	ULONG getActualFocalLengthForAF();
	UINT8 getActualFNumberForAF();
	UINT16 getKValueForAF(int iDivideNumber, int iDistanceCode);
	INT getDValueForAF(ULONG* a, ULONG* b);

    UINT16 getFocalLengthMaxForDt();
    UINT16 getFocalLengthMinForDt();
    UINT16 getCurrentFocalLengthForDt();
    UINT16 getInfPositionForAF();
    UINT16 getInfPositionForAF(BYTE bCurZoomPoint);
	signed char getInfPositionTempForAF();
    UINT16 getNearPositionForAF();
    UINT16 getNearPositionForAF(BYTE bCurZoomPoint);
	signed char getNearPositionTempForAF();
    UINT16 getInfPositionForDt();
    UINT16 getNearPositionForDt();
	void getFocusDriveAttributeForAF(SHORT* focusDriveAttribute);
	void getDeltaIBForAF(SHORT* deltaIb);
	//for AF

	//for SD
	int GetDistance();
	int GetDistanceMF();
	//for SD

	//For IPC
	void getDistortionForIPC( float* S, float* K1, float* K2 );			//$H0001 Lens Distortion
	void getChromaticAberrationForIPC( float* C_Red, float* F_Blue );	//$H0001 Chomatic Aberation
	void getRelativeIlluminanceForIPC( USHORT* Illuminance );			//$H0001 RelativeIlluminance (Lens Shading)
	UINT8 getCurrentOpenApetureForIPC( void );							//$H0001 Current Zoom Open Aperture
#ifdef LENS_SPEC_VER1011A
	//For Color Shading Date
	signed short* UnpackData(void);
	int		SetExtPupilDataTable(void);
	int 	SetRayAngleDataTable(void);
	signed short* GetExtPupilDataTable(void)	{return m_ExtPupilDT;};
	signed short* GetRayAngleDataTable(void)	{return m_RayAngleDT;};
	void ClearExtPupilDataTable(void);
	void ClearRayAngleDataTable(void);
	int GetRayAngle(double* pdexDP, double* pdOut_UPA, double* pdOut_UDA, int iFno = 0);
#endif
	UINT16 get80FInfinity(void);
	bool IsLensAttached(void);
	
private:
	INT getGeneralData(INT iIndex, void *pData, ULONG ulLength); 
	INT getGeneralData(INT iIndex, const void **ppData); 
	INT getLensType(INT iIndex, void *pData); 
	
	INT getCurrentPropertyValue(INT iIndex, void *pValue, INT iWhere = FROM_INFO, ILensNotifier *pNotify = NULL);
	INT setCurrentPropertyValue(INT iIndex, void *pValue, ILensNotifier *pNotify = NULL);

	INT getSpecificData(INT iIndex, void *pData);
	INT getSpecificData(INT iIndex, const void **ppData);
	
	INT setSpecificData(WORD wCmd, ULONG ulLength, const BYTE *pData, BYTE bWhere, ILensNotifier *pNotify);
	INT setPropertyData(WORD wCmd, BYTE bLength, BYTE *pData, ILensNotifier *pNotify);
	INT getPropertyData(WORD wCmd, BYTE bLength, BYTE *pData, ILensNotifier *pNotify);
	WORD getPropertyCode(INT iIndex);
	WORD getPropertyDataLen(INT iIndex);
	WORD getSpecificCode(INT iIndex);

	int CheckStatus(void);
	int CheckGeneral(void);


	
private:


	enum
	{
		SET,
		GET
	};
	
	static const ULONG WAIT_RESPONSE = 0x0001; 

	BYTE 			m_Data[20]; 
	unsigned int 	m_DataLen; 
	WORD 			m_wGetProperty;
	
	s_eventID		m_cEventFlag; 
	ULONG			m_ulError; 
	INT				m_iSet; 
	fx_semaphore		m_cSemaphore; 
#ifdef LENS_SPEC_VER1012
	signed short*	m_ExtPupilDT;
	signed short*	m_RayAngleDT;
#endif
}; 


#endif

