/////////////////////////////////////////////////////////////////////////////
//
//  LensDriveControl.h
//
//  SAMSUNG Digital Imaging CO.,LTD. PROPRIETARY INFORMATION.
//  The following contains information proprietary to
//  SAMSUNG Digital Imaging CO.,LTD., and may not be copied
//  nor disclosed except upon written agreement
//  by SAMSUNG Digital Imaging CO.,LTD..
//
//  Copyright (C) 2009 SAMSUNG Digital Imaging CO.,LTD. All rights reserved.
//
//!	@file		LensDriveControl.h
//!	@brief
//!	@author		euihwa.noh
//!	@date		updating history
//! -			2009/03/17 1st version
/////////////////////////////////////////////////////////////////////////////

#ifndef __LENS_DRIVE_CONTROL_H__
#define __LENS_DRIVE_CONTROL_H__

//#include "LensPlatformInterface.h"

#include "LensServiceCallbackId.h"
#include "LensNotifier.h"
#include <diosal/PlatDataTypes.h>

class ICallback;
class ILensNotifier; 

class CLensDriveControl 
{
public:
	static CLensDriveControl* GetInstance(void);	

private:
	
	CLensDriveControl();
	virtual ~ CLensDriveControl();
	explicit CLensDriveControl(const CLensDriveControl &);
	CLensDriveControl & operator=(const CLensDriveControl &);

public:

		// common status
	static const BYTE STATUS_UNKNOWN			=0x00;
	static const BYTE STATUS_NOT_INITIALIZE		=0x01;
	static const BYTE STATUS_INITIALIZING		=0x02;
	static const BYTE STATUS_STOP_READY			=0x03;
	static const BYTE STATUS_BUSY				=0x04;

			// Focus Actuator status
	static const BYTE FA_STATUS_MOVING			=0x20;
	static const BYTE FA_STATUS_MOVING_CONSTANT	=0x21;
	static const BYTE FA_STATUS_SELF_BRAKING	=0x22;
	static const BYTE FA_STATUS_BACKLASH_CANCEL	=0x23;
	static const BYTE FA_STATUS_DOING_MF		=0x24;
	static const BYTE FA_STATUS_DOING_ZOOM_T	=0x25;

			// OIS Actuator status
	static const BYTE OISA_STATUS_ACTIVATE		 	=0x20;
	static const BYTE OISA_STATUS_ACTIVATE_AF		=0x21;
	static const BYTE OISA_STATUS_ACTIVATE_EXPOSE 	=0x22;
	static const BYTE OISA_STATUS_GYROINIT			=0x23; 

//#ifdef LENS_2ND_PHASE
			// Zoom Actuator status
	static const BYTE ZOOM_STATUS_EXECEPTIONAL_POS	= 0x20; 
#ifdef LENS_SPEC_VER1014 
	static const BYTE ZOOM_STATUS_DOING_ELECTRIC_ZOOM =0x21; 
#endif
//#endif
#ifdef LENS_SPEC_VER1010
			// Three Dim  Actuator status
	static const BYTE TDA_STATUS_2D_MODE			=0x20;
	static const BYTE TDA_STATUS_3D_LEFT_OP_MODE	=0x21;
	static const BYTE TDA_STATUS_3D_RIGHT_OP_MODE	=0x22;
	static const BYTE TDA_STATUS_3D_BOTH_OP_MODE	=0x23; 
	static const BYTE TDA_STATUS_3D_BOTH_CL_MODE	=0x24;
#endif

			// status error
	static const BYTE STATUS_UNKNOWN_ERROR			=0xF0;
	static const BYTE STATUS_GENERAL_ERROR			=0xF1;
	static const BYTE STATUS_INTERNAL_COMM_ERROR 	=0xF2;
	static const BYTE STATUS_ELECTRICAL_ERROR		=0xF3;
	static const BYTE STATUS_MECHANICAL_ERROR		=0xF4;

	////////////////////////////////////////////////////////
	//|  7  |  6  |  5  |  4  |  3  |  2  |  1    |  0     |
	//|      Master Type      |   SYNC    |Abs/Rel|FAR/NEAR|
	////////////////////////////////////////////////////////
	
		 /* ---param def for DriveFocus--- */
	static const BYTE DF_MT_NORMAL              =0x10;  // (0001b) Normal Drive 
	static const BYTE DF_MT_ACSD                =0x20;  // (0010b) Accurate Constant Speed Drive
	static const BYTE DF_MT_DWAS	            =0x30;  // (0011b) Drive With Accurate Stop
	static const BYTE DF_MT_ACSDWAS 	        =0x40;  // (0100b) Accurate Constant Speed Drive With Accurate Stop
	static const BYTE DF_MT_DWBCAS			    =0x50;	// (0101b) Drive With Backlash Canceling Accurate Stop 
	static const BYTE DF_MT_IS  		        =0x60;  // (0110b) Immediate Stop
	static const BYTE DF_MT_ID 			        =0x70;  // (0111b) Initializing Drive

	static const BYTE DF_MT_ENP					=0x80;  // Drive to move the focusing lens to the exact nearest position. 
	static const BYTE DF_MT_FNP					=0x90;  // Drive to move the focusing lens to the exact farest position. 

 		/* ---param def for DriveOIS--- */
	static const BYTE DOIS_MT_CENTERING_1		=0x40;  // OIS Centering 1 - 0x0311 
	static const BYTE DOIS_MT_CENTERING_2		=0x50;	// OIS Centering 2 - 0x0311 + Rough OIS Enable
	static const BYTE DOIS_MT_CENTERING_3		=0x60;  // OIS Centering 3 - 0x0411 
	static const BYTE DOIS_MT_CENTERING_4		=0x70;	// OIS Centering 4 - 0x0311 + Movie OIS Enable
	static const BYTE DOIS_MT_ID				=0x30;  // OIS Initialize drive
	static const BYTE DOIS_MT_STIL_ENABLE		=0x80;  // - 0x1498 + Rough OIS Enable
	static const BYTE DOIS_MT_ROUGH_ENABLE		=0x90;  // - 0x0012 ~ 0x0f12
	static const BYTE DOIS_MT_FINE_ENABLE		=0xa0;  // - 0x009c
	static const BYTE DOIS_MT_MOVIE_ENABLE		=0xb0;  // - 0x1012

// neh 090910-[
	static const BYTE DOIS_MT_CENTERING_5		=0xc0;  // - 0x3091
	static const BYTE DOIS_MT_CENTERING_6		=0xf0;  // - 0x0511
	static const BYTE DOIS_MT_STOP_CENTERING	=0xd0;  // - 0x0010
	static const BYTE DOIS_MT_GYRO_OFF			=0xe0;  // - 0x0611
// neh 090910-]
	static const BYTE OIS_NO_DRIVE 				=0xff; 


	static const BYTE DOIS_MT_CENTER_SEARCH		=0xf0;  //  

		/* ---param def for DriveIris--- */
	static const BYTE DI_MT_ACSD	 			=0x20;  // (0010b) Accurate Constant Speed Drive 
	static const BYTE DI_MT_ACSDWAS				=0x40;  // (0100b) Accurate Constant Speed Drive With Accurate Stop
	static const BYTE DI_MT_DWPIAS				=0x50;  // (0101b) Drive With PI-resetting Accurate Stop
	static const BYTE DI_MT_IS					=0x60;  // (0110b) Immediate Stop
	static const BYTE DI_MT_ID					=0x70;  // (0111b) Initializing Drive
	static const BYTE DI_SYNC_ON				=0x04;  // (00b)   Iris starts moving immediately ignoring SYNC signal.
	static const BYTE DI_SYNC_OFF				=0x00;   // (01b)  Iris starts moving at the next rising edge of SYNC signal.
#ifdef LENS_SPEC_VER1010
		/* ---param def for DriveThreeDim --- */
	static const BYTE DTD_MT_2D					=0x00;	// (0000b) Prepare 2D image captureing
	static const BYTE DTD_MT_3D_LOPEN			=0x10;	// (0001b) Prepare 3D image capturing, keeping left side of lens opened.	
	static const BYTE DTD_MT_3D_ROPEN			=0x20;	// (0010b) Prepare 3D image capturing, keeping right side of lens opened.
	static const BYTE DTD_MT_3D_BOPEN			=0x30;	// (0011b) Prepare 3D image capturing, keeping both side of lens opened
	static const BYTE DTD_MT_3D_BCLOSE			=0x40;	// (0100b) Prepare 3D image capturing, keeping both side of lens closed
	static const BYTE DTD_MT_BUTTERFLY			=0x50;	// (0101b) Prepare 3D image capturing, butterfly action
#endif

#ifdef LENS_SPEC_VER1014
	static const BYTE TRACKING_EVENT_SUSPENDED 	= 0x00;
	static const BYTE TRACKING_EVENT_RESUMED 	= 0x01;
	static const BYTE TRACKING_EVENT_NO_ACTION 	= 0x02;
#endif

#ifdef LENS_SPEC_VER1018
	static const BYTE DZ_NORMAL_DRIVE	= 0x20;  // (0010b) normal drive This operation makes the unit drive the zoom to the designated position of Prm3 = "Amount" with the speed of Prm2 = "Speed."
	static const BYTE DZ_IS				= 0x60;  // (0110b) Immediate stop. Zoom driving action must be stopped immediately, ignoring the other parameters.
	static const BYTE DZ_ID				= 0x70;  // (0111b) Initializing drive. Automatic initialization of the position is done by the unit itself. The other parameters must be ignored, and the target position is decided with the specified value of the lens unit product specifications.
#endif

#ifdef LENS_SPEC_VER1020
	static const BYTE PLAI_ZOOM_DIRECTION_WIDE_TELE = 0x00; // Prohibit Lens Actuator Init Zoom Direction wide -> tele 
	static const BYTE PLAI_ZOOM_DIRECTION_TELE_WIDE = 0x01; // Prohibit Lens Actuator Init Zoom Direction tele -> wide
#endif

	typedef struct __attribute__((packed))
	{
		union {
			BYTE byte;
			struct {
				BYTE master_type:4;
				BYTE sync:2;      
				BYTE abs_rel:1;
				BYTE near_far:1;  
			} bit;
		} driving_type;
		BYTE speed;
		WORD amount;
	} DriveFocusParam;

	typedef struct __attribute__((packed))
	{
		union {
			BYTE byte;
			struct {
				BYTE master_type:4;
				BYTE sync:2;      
				BYTE abs_rel:1;
				BYTE open_close:1;  
			} bit;
		} driveType;
		BYTE speed;
		BYTE fnumber;
	}DriveIrisParam;

	typedef struct __attribute__((packed))
	{
		union{
			BYTE byte;
			struct{
				BYTE MasterType : 4;
				BYTE Reserved : 4;
			}bit; 
		}driveType; 
		BYTE bReserved1;
		WORD wReserved2; 
	}DriveOISParam; 
#ifdef LENS_SPEC_VER1014
	typedef struct __attribute__((packed))
	{
		union {
			BYTE byte;
			struct {
				BYTE master_type:4;
				BYTE rsvd1:2;      
				BYTE rsvd2:1;
				BYTE rsvd3:1;  
			} bit;
		} driving_type;
		BYTE speed;
		WORD amount;
	}DriveZoomParam; 
typedef struct __attribute__((packed))
	{
		WORD Prm1; 
	}SuspendTrackingActionsParam; 

typedef struct __attribute__((packed))
	{
		WORD Prm1; 
	}ResumeTrackingActionsParam; 

#else
	typedef struct __attribute__((packed))
	{
		WORD ZoomPoint; 
	}DriveZoomParam; 
#endif
#ifdef LENS_SPEC_VER1010
	typedef struct __attribute__((packed))
	{
		union {
			BYTE byte;
			struct {
				BYTE master_type:4;
				BYTE sync:2;      
				BYTE falling_rising:1;
				BYTE left_right:1;  
			} bit;
		} driveType;
		BYTE butterfly_delay_h;
		BYTE butterfly_delay_l;
	}DriveThreeDimParam; 
#endif

#ifdef LENS_SPEC_VER1020
	typedef struct __attribute__((packed))
	{
		WORD FocusPostion;
		WORD ZoomPosition; 
		BYTE ZoomDirection; 
	}ProhibitLensActuatorInit; 
#endif

	typedef struct __attribute__((packed))
	{
		BYTE bStatus; 
		WORD wData; 
	}ActuatorStatus; 

	typedef struct __attribute__((packed))
	{
		WORD wPosition;
		BYTE FocusStatus;
		BYTE IrisStatus;
	}SyncEvent;


public:

	void Initialize(); 
	INT SetSyncOn(void);
	INT SetSyncOff(void);	
	INT DriveFocus(DriveFocusParam *pFocusParam, ILensNotifier *pnoti);
	INT DriveIris(DriveIrisParam *pIrisParam, ILensNotifier *pNoti = NULL); 
	INT DriveOIS(DriveOISParam *pOISParam, ILensNotifier *pNoti = NULL, bool blForce = false); 
	#ifdef LENS_SPEC_VER1014
	INT DriveZoom(DriveZoomParam *pZoomParam, ILensNotifier *pnoti = NULL); 
	INT SuspendTrackingActions(SuspendTrackingActionsParam * Param, ILensNotifier *pnoti = NULL); 
	INT ResumeTrackingActions(ResumeTrackingActionsParam * Param, ILensNotifier *pnoti = NULL); 
	#else
	INT DriveZoom(); 
	#endif
	#ifdef LENS_SPEC_VER1010
	INT DriveThreeDimApparatus(DriveThreeDimParam * pThreeDimParam, ILensNotifier *pnoti = NULL); 
	#endif	
	INT RegisterCallback(ULONG lId, ICallback *pCallback); 
	void ResetInfo(void) {m_bLastOISDriveType = OIS_NO_DRIVE; }

	INT UnRegisterCallback(ULONG lId, ICallback *pCallback);
	WORD GetPosition(); 
	INT GetFocusPositionRange(WORD *pwMax, WORD *pwMin); 
	INT GetIrisPointRange(BYTE *pwMax, BYTE *pwMin); 
	INT GetZoomPointRange(BYTE *pwMax, BYTE *pwMin); 
	bool GetSyncAuthority(void);
	BYTE GetSyncStatus(void);

	bool IsIrisControlIdle(void); 

private:


	static const BYTE IRIS_SYNC_SIGNAL_AUTHORITY = 0x01;
	static const BYTE FOCUS_SYNC_SIGNAL_AUTHORITY = 0x02;
	

	BYTE 				m_bSyncSignalAuthority; 
	BYTE				m_bLastOISDriveType; 
}; 

#endif

