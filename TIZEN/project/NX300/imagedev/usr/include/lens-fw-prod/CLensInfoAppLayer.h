/////////////////////////////////////////////////////////////////////////////
//
//  CLensInfoAppLayer.h
//
//  SAMSUNG Digital Imaging CO.,LTD. PROPRIETARY INFORMATION.
//  The following contains information proprietary to
//  SAMSUNG Digital Imaging CO.,LTD., and may not be copied
//  nor disclosed except upon written agreement
//  by SAMSUNG Digital Imaging CO.,LTD..
//
//  Copyright (C) 2011 SAMSUNG Electronics CO.,LTD. All rights reserved.
//
//!	@file		CLensInfoAppLayer.h
//!	@brief
//!	@author		euihwa.noh
//!	@date		updating history
//! -			2011/02/10 1st version
/////////////////////////////////////////////////////////////////////////////

#ifndef __CLENSINFOAPPLAYER_H__
#define __CLENSINFOAPPLAYER_H__


#include <diosal/fx_semaphore.h>
#include "CLensInterface.h"
//class ISFileIO; 
#ifndef ULONG
#define ULONG	unsigned long
#endif	/* ULONG */

typedef enum {
    eLENS_OIS_OFF,
    eLENS_OIS_MODE1,
    eLENS_OIS_MODE2
}eLENS_OIS_MODE;

typedef enum {
    eLENS_FOCUS_LIMIT_INVALID        = 0,
    eLENS_FOCUS_AUTO_MACRO,
    eLENS_FOCUS_MACRO,
    eLENS_FOCUS_NORMAL,
    eLENS_FOCUS_LIMIT_MAX
}eLENS_FOCUS_LIMIT;

typedef enum {
    eLENS_APPMODE_INVALID        = -1,

    eLENS_APPMODE_SMARTAUTO      = 0,
    eLENS_APPMODE_PROGRAM        = 1,
    eLENS_APPMODE_Av             = 2,
    eLENS_APPMODE_Sv             = 3,
    eLENS_APPMODE_MANUAL         = 4,
    eLENS_APPMODE_I              = 5,
    eLENS_APPMODE_BULB           = 6,
    eLENS_APPMODE_SOUND_PICTURE  = 7,
    eLENS_APPMODE_BEAUTY         = 8,
    eLENS_APPMODE_PORTRAIT       = 9,
    eLENS_APPMODE_CHILDREN       = 10,
    eLENS_APPMODE_SPORTS         = 11,
    eLENS_APPMODE_BACKLIGHT      = 12,
    eLENS_APPMODE_CLOSEUP        = 13,
    eLENS_APPMODE_TEXT           = 14,
    eLENS_APPMODE_LANDSCAPE      = 15,
    eLENS_APPMODE_SUNSET         = 16,
    eLENS_APPMODE_DAWN           = 17,
    eLENS_APPMODE_BEACH_SNOW     = 18,
    eLENS_APPMODE_NIGHT          = 19,
    eLENS_APPMODE_FIREWORK       = 20,
    eLENS_APPMODE_MOVIE          = 21,
    eLENS_APPMODE_PANORAMA       = 22,
    eLENS_APPMODE_MAGIC          = 23,
    eLENS_APPMODE_SMARTFILTER    = 24,
    eLENS_APPMODE_3D             = 25,

    eLENS_APPMODE_MAX
}eLENS_APPMODE;

typedef enum{
	eLENS_FOCUS_MOVE = 0,
	eLENS_FOCUS_MOVE_NEAR_FAR = 1,
	eLENS_FOCUS_MOVE_FAR_NEAR = 2, 
}eLENS_FOCUS_MOVE_DIRECTION;

typedef enum{
	eLENS_ZOOM_MOVE = 0,
	eLENS_ZOOM_MOVE_WIDE_TELE = 1,
	eLENS_ZOOM_MOVE_TELE_WIDE = 2, 
}eLENS_ZOOM_MOVE_DIRECTION;

class CLensInfoAppLayer{

private:
	
	CLensInfoAppLayer();
	virtual ~ CLensInfoAppLayer();
	explicit CLensInfoAppLayer(const CLensInfoAppLayer &);
	CLensInfoAppLayer & operator=(const CLensInfoAppLayer &);
	
	
public: // atribute
	
	typedef struct {
		unsigned char		bLensSpecID;
		bool				blAFAvailable;
		bool				blOISAvaiable; 
		bool				blContrastAvailable; 
		bool  				blZoomLens;
        bool                blZoomFunction;         //hs-.kim_131024 
		bool 				blMFSwitch;
		bool 				blOISSwitch;
		bool 				blIFunction;
		bool 				blFocusLimitSwitch;  	//euihwa.noh_110610
		bool 				blFocusLimitAvailable;  //euihwa.noh_110614
		bool				blFTMFEnable; 			//euihwa.noh_110615
#ifdef LENS_SPEC_VER1018
		bool 				blDistanceBarEnable;
		bool				blMFSensSetAvailable; 
		
#endif		
		bool				bl3DAvailable; 			//david.jo_120905
		unsigned int 		wFocusMax;				//david.jo_120912 
		unsigned int 		wFocusMin; 				//david.jo_120912
		unsigned char 		bLDCStatus; 
		unsigned char 		bLensSegment;
		unsigned char		bISettingInfo; 
		char				cFwVerson[20];
#ifdef LENS_SPEC_VER1018		
		bool 				blDISDisableLens; 		
#endif
        BYTE                Reserved[16];
	}tagLENSINFO;
	
	typedef struct {
	    int		iMFOperateMode;
	    int		iAFSwitchMode;
	    int		iCommunicationMode;
	    int		iLensLockedMode;
	    int		iCommicationError;
	    int		iFatalError;
	    int		iIFuncControlMode;
	    int		iOISSwitchMode;
	    int		iZoomPoint;
	    int		iIrisPoint;
	    int		iFocusLimitMode;
	    int		iUpgradePocess;
	    int		iFocusPosition;
				int 	iFocusInitialized;  //euihwa.noh_110803
		int 	i3DSWitchMode;  
		unsigned int 	wAFMax;					//david.jo_121002
		unsigned int 	wAFMin; 				//david.jo_121002
		unsigned int    wFocalMax;              //hs-.kim_131119
		unsigned int    wFocalMin;              //hs-.kim_131119
		unsigned int    wCurFocal;              //hs-.kim_131119
#ifdef LENS_SPEC_VER1018		
		int 	iwZoomPointDetail; 
		BYTE	bFocusMoveDirection;
		BYTE	bZoomMoveDirection;
#endif
		unsigned int 	wAFOverMax;
		unsigned int 	wAFOverMin;
	} tagLENSPropertyINFO;


public:	

	static CLensInfoAppLayer* GetInstance(void); 

	void Initialize(void); 
	void Write(tagLENSINFO *pInfo);
	void Read(tagLENSINFO *pInfo); 

	int	SetLensProperty(int id, int status, void *pParam);
	void GetLensProperty(tagLENSPropertyINFO *pPropertyInfo);
	void ClearLensProperty(void);
	void GetSpecificAFPositionRange(void);
    void GetFocalLengthInfo(void);

	int GetFWVersion(const char **ppChar);
	int GetModel(const char **ppChar);
    int GetCurrentZoomPoint(void);

	int UpdateStart(void);

	int GetNEWFWInfo(char *pcFWVersion, ULONG ulFWStrlen, char *pcModel, ULONG ulModelStrlen);

	bool IsLensReady(); 
	bool IsLensAttach();

	void EnterSleepSeq(void);
	void AwakeSleepSeq(void);
	void Off(void); 

	void Reset(void); 

	void SetUIEventCallbackAvailable(bool blAvailable); 
	bool GetUIEventCallbackAvailable(void); 
	void SetOISType(int iOisType);
	int  GetOISType(void);

private:

	tagLENSINFO Info; 
	tagLENSPropertyINFO m_stPropertyInfo;
	fx_semaphore m_Semaphore; 
	bool m_blUICallbackAvailable; 
	int	 m_iOisType;
};
#endif
