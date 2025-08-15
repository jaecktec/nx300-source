/*
* Product: Samsung Multimedia Platform (SMP)
* Version: 1.0
* 
* Copyright (C) 2008-2010 DMC, Samsung Electronics, Inc.
*
* All right reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*
*/

/**
*
* @file		SMPDMRUI.h
* @brief	       
* @author	
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef __SMPDMRUI_H
#define __SMPDMRUI_H

#ifdef __cplusplus
extern "C" {
#endif
/*
* Generic Common Header - Containes SMPType.h SMPStructure.h SMPAppList.h
* Required for SMPRequest datatype declaration
*/
#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"  

/**
* @defgroup DMRUI DMR API functions
*/

/**
*	Set AVTransportURI callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRSetAVTransportURICallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	Get Media Info callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetMediaInfoCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	Get Transport Info callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetTransportInfoCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	Get Position Info callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetPositionInfoCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	Get Device capabilities callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetDeviceCapabilitiesCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	Get Transport settings callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetTransportSettingsCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	Set play mode callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRSetPlayModeCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR play callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRPlayCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR pause callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRPauseCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR stop callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRStopCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR seek callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRSeekCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR list preset callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRListPresetsCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR select preset callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRSelectPresetCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR Get Mute callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetMuteCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR set mute callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRSetMuteCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR get volume callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetVolumeCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR set volume callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRSetVolumeCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR get current connection id's callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetCurrentConnectionIDsCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	Get Current connection info callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetCurrentConnectionInfoCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	Get protocol info callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRGetProtocolInfoCallback)(IN SMPInt nConnectionId, IN SMPInt ActionId,  IN SMPRequest devRequest);

/**
*	DMR Handle exception callback
*	@ingroup DMRUI
*/
typedef SMPVoid  (*SMPDMRHandleExceptionCallback)(SMPAppList* pCpResponse, SMPInt nConnectionID);

/**
*	Structure that is used to initialize the DMR
*	@ingroup DMRUI
*/
typedef struct stSMPDMRInit {
	SMPDMRSetAVTransportURICallback   fnSetAVTransportURI;					/**< set AVTransport URI Callback*/
	SMPDMRGetMediaInfoCallback   fnGetMediaInfo;							/**< get Media information callback*/
	SMPDMRGetTransportInfoCallback  fnGetTransportInfo;						/**< get Transport info callback*/
	SMPDMRGetPositionInfoCallback  fnGetPositionInfo;						/**< get position info callback*/
	SMPDMRGetDeviceCapabilitiesCallback   fnGetDeviceCapabilities;			/**< get device capabilities callback*/
	SMPDMRGetTransportSettingsCallback  fnGetTransportSettings;				/**< get Transport settings callback*/
	SMPDMRSetPlayModeCallback  fnSetPlayMode;								/**< set play mode callback*/
	SMPDMRPlayCallback   fnPlay;											/**< play callback*/
	SMPDMRPauseCallback   fnPause;											/**< pause callback*/
	SMPDMRStopCallback   fnStop;											/**< stop callback*/
	SMPDMRSeekCallback   fnSeek;											/**< seek callback*/
	SMPDMRListPresetsCallback   fnListPresets;								/**< list preset callback*/
	SMPDMRSelectPresetCallback   fnSelectPreset;							/**< select preset callback*/
	SMPDMRGetMuteCallback   fnGetMute;										/**< get mute callback*/
	SMPDMRSetMuteCallback   fnSetMute;										/**< set mute callback*/
	SMPDMRGetVolumeCallback   fnGetVolume;									/**< get volume callback*/
	SMPDMRSetVolumeCallback   fnSetVolume;									/**< set volume callback*/
	SMPDMRGetCurrentConnectionIDsCallback   fnGetCurrentConnectionIDs;		/**< get current connection id's callback*/
	SMPDMRGetCurrentConnectionInfoCallback   fnGetCurrentConnectionInfo;	/**< get current connection info callback*/
	SMPDMRGetProtocolInfoCallback   fnGetProtocolInfo;						/**< get protocol info callback*/
	SMPDMRHandleExceptionCallback	fnHandleException;						/**<handle exception callback*/
} SMP_DMR_INIT_T;

/**
*	These error codes are return values of the DMR API's
*	@ingroup DMRUI
*/
typedef enum {
         SMP_DMR_COMMANDVALIDATION_ERROR = 402,						/**< dmr command validation error*/
         SMP_DMR_NOERROR,											/**< dmr no error*/
         SMP_DMR_ERROR_NOT_FOUND = 716,								/**< dmr error not found*/
         SMP_DMR_DOCUMENT_FORMAT_NOT_SUPPORTED = 720,				/**< document format not supported error code*/
         SMP_DMR_ATTRIBUTES_OR_VALUE_NOT_SUPPORTED = 721,			/**< atributes or value not supported error code*/
         SMP_DMR_CONFLICTING_ATTRIBUTES_ERROR = 724,				/**< dmr conflicting attributes error*/
         SMP_DMR_INTERNAL_ERROR = 760, 								/**< dmr internal error*/
         SMP_DMR_TEMPORARY_ERROR = 765,								/**< dmr temporary error*/
} SMP_DMR_ERROR_CODE;


/********************************************
 *      Event Notification Functions (Renderer->DMR)       *
*********************************************/

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable CurrentTransportState is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param CurrentTransportState
*			[IN] new transport state of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	RealPlayerState = state;

	SMPDMRUpdateTransportState(nConnectionId, state);
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdateTransportState (SMPInt nConnectionId, SMPChar *CurrentTransportState);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable CurrentTransportStatus is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param CurrentTransportStatus
*			[IN] current transport status of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	TCHAR** CurrentTransportState;
	TCHAR** CurrentTransportStatus;
	TCHAR** CurrentSpeed;
	(*CurrentTransportState) = GetRealPlayerCurrentTransportState();
	(*CurrentTransportStatus) = GetRealPlayerCurrentTransportStatus();
	(*CurrentSpeed) = GetRealPlayerCurrentSpeed();

	SMPDMRUpdateTransportState(nConnectionId, GetRealPlayerCurrentTransportState()); 
	SMPDMRUpdateTransportStatus(nConnectionId, GetRealPlayerCurrentTransportStatus());
	SMPDMRUpdateTransportPlaySpeed(nConnectionId, GetRealPlayerCurrentSpeed()); 
}
* @endcode
*/
SMP_ERROR_CODE SMPDMRUpdateTransportStatus (SMPInt nConnectionId, SMPChar *CurrentTransportStatus);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable PlayMedium is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param PlayMedium
*			[IN] new play medium of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	TCHAR** NrTracks; 
	TCHAR** MediaDuration; 
	TCHAR** CurrentURI; 
	TCHAR** CurrentURIMetaData; 
	TCHAR** NextURI; 
	TCHAR** NextURIMetaData; 
	TCHAR** PlayMedium; 
	TCHAR** RecordMedium; 
	TCHAR** WriteStatus;
	
	(*NrTracks) = GetRealPlayerNrTracks();
	(*MediaDuration) = GetRealPlayerMediaDuration();
	(*CurrentURI) = GetRealPlayerCurrentURI();
	(*CurrentURIMetaData) = GetRealPlayerCurrentURIMetaData();
	(*NextURI) = GetRealPlayerNextURI();
	(*NextURIMetaData) = GetRealPlayerNextURIMetaData();
	(*PlayMedium) = GetRealPlayerPlayMedium();
	(*RecordMedium) = GetRealPlayerRecordMedium();
	(*WriteStatus) = GetRealPlayerWriteStatus(); 

	SMPDMRUpdateNumberOfTracks(nConnectionId, GetRealPlayerNrTracks());
	SMPDMRUpdateCurrentMediaDuration(nConnectionId,  GetRealPlayerMediaDuration());
	SMPDMRUpdateAVTransportURI(nConnectionId, GetRealPlayerCurrentURI()); 
	SMPDMRUpdateAVTransportURIMetaData(nConnectionId, GetRealPlayerCurrentURIMetaData());
	SMPDMRUpdateNextAVTransportURI(nConnectionId, GetRealPlayerNextURI()); 
	SMPDMRUpdateNextAVTransportURIMetaData(nConnectionId, GetRealPlayerNextURIMetaData());
	SMPDMRUpdatePlaybackStorageMedium(nConnectionId, GetRealPlayerPlayMedium());
	SMPDMRUpdateRecordMediumWriteStatus(nConnectionId, GetRealPlayerWriteStatus());
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdatePlaybackStorageMedium (SMPInt nConnectionId, SMPChar *PlayMedium);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable PlayMedia is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param PlayMedia
*			[IN] new play media of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	TCHAR** PlayMedia; 
	TCHAR** RecMedia; 
	TCHAR** RecQualityModes; 
	(*PlayMedia) = GetRealPlayerPlayMedia();
	(*RecMedia) = GetRealPlayerRecMedia();
	(*RecQualityModes) = GetRealPlayerRecQualityModes();

	SMPDMRUpdatePossiblePlaybackStorageMedia(nConnectionId, GetRealPlayerPlayMedia()); 
	SMPDMRUpdatePossibleRecordStorageMedia(nConnectionId, GetRealPlayerRecMedia());
	SMPDMRUpdatePossibleRecordQualityModes(nConnectionId, GetRealPlayerRecQualityModes());
	
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdatePossiblePlaybackStorageMedia (SMPInt nConnectionId, SMPChar *PlayMedia);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable RecMedia is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param RecMedia
*			[IN] new record storage media of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdatePossiblePlaybackStorageMedia()
*/ 
SMP_ERROR_CODE SMPDMRUpdatePossibleRecordStorageMedia (SMPInt nConnectionId, SMPChar *RecMedia);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable PlayMode is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param PlayMode
*			[IN] new play mode of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	if(gPlaymode != NewPlayMode)
	{
		TCHAR* NewPlayMode;
		wcscpy_s(gPlaymode, NewPlayMode);
		SetRealPlayerPlaymode(gPlaymode);
		SMPDMRUpdateCurrentPlayMode(nConnectionId, GetRealPlayerPlaymode());

		SetUpdateAVTS((*InstanceID), GetRealPlayerNrTracks(), GetRealPlayerMediaDuration(), GetRealPlayerCurrentURI(), GetRealPlayerCurrentURIMetaData(), GetRealPlayerNextURI(), GetRealPlayerNextURIMetaData(), GetRealPlayerPlayMedium(), GetRealPlayerWriteStatus(), GetRealPlayerCurrentTransportState(), GetRealPlayerCurrentTransportStatus(), GetRealPlayerCurrentSpeed(), GetRealPlayerTracks(), GetRealPlayerTrackDuration(), GetRealPlayerTrackMetaData(), GetRealPlayerTrackURI(), GetRealPlayerPlayMedia(), GetRealPlayerRecMedia(), GetRealPlayerRecQualityModes(), GetRealPlayerPlayMode(), GetRealPlayerRecQualityMode());
		SMPDMRUpdateLastChangeAVT(nConnectionId, GetUpdateAVTS());
	}
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdateCurrentPlayMode (SMPInt nConnectionId, SMPChar *PlayMode);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable CurrentSpeed is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param CurrentSpeed
*			[IN] new play speed of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdateTransportStatus()
*/ 
SMP_ERROR_CODE SMPDMRUpdateTransportPlaySpeed (SMPInt nConnectionId, SMPChar *CurrentSpeed);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable WriteStatus is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param WriteStatus
*			[IN] new record medium write status of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdatePlaybackStorageMedium()
*/ 
SMP_ERROR_CODE SMPDMRUpdateRecordMediumWriteStatus (SMPInt nConnectionId, SMPChar *WriteStatus);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable RecQualityModes is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param RecQualityModes
*			[IN] new record quality modes of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdatePossiblePlaybackStorageMedia()
*/ 
SMP_ERROR_CODE SMPDMRUpdatePossibleRecordQualityModes (SMPInt nConnectionId, SMPChar *RecQualityModes);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable RecQualityMode is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param RecQualityMode
*			[IN] new record quality mode of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	TCHAR** PlayMode;
	TCHAR** RecQualityMode;
	(*PlayMode) = GetRealPlayerPlayMode();
	(*RecQualityMode) = GetRealPlayerRecQualityMode();
	
	SMPDMRUpdateCurrentPlayMode(nConnectionId, GetRealPlayerPlayMode());
	SMPDMRUpdateCurrentRecordQualityMode(nConnectionId, GetRealPlayerRecQualityMode());

	SetUpdateAVTS((*InstanceID), GetRealPlayerNrTracks(), GetRealPlayerMediaDuration(), GetRealPlayerCurrentURI(), GetRealPlayerCurrentURIMetaData(), GetRealPlayerNextURI(), GetRealPlayerNextURIMetaData(), GetRealPlayerPlayMedium(), GetRealPlayerWriteStatus(), GetRealPlayerCurrentTransportState(), GetRealPlayerCurrentTransportStatus(), GetRealPlayerCurrentSpeed(), GetRealPlayerTracks(), GetRealPlayerTrackDuration(), GetRealPlayerTrackMetaData(), GetRealPlayerTrackURI(), GetRealPlayerPlayMedia(), GetRealPlayerRecMedia(), GetRealPlayerRecQualityModes(), GetRealPlayerPlayMode(), GetRealPlayerRecQualityMode());
	SMPDMRUpdateLastChangeAVT(nConnectionId, GetUpdateAVTS());
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdateCurrentRecordQualityMode (SMPInt nConnectionId, SMPChar *RecQualityMode);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable NrTracks is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param NrTracks
*			[IN] number of tracks of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdatePlaybackStorageMedium()
*/ 
SMP_ERROR_CODE SMPDMRUpdateNumberOfTracks (SMPInt nConnectionId, SMPChar * NrTracks);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable Track is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param Track
*			[IN] new track of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	(*Tracks) = GetRealPlayerTracks();
	(*TrackDuration) = GetRealPlayerTrackDuration();
	(*TrackMetaData) = GetRealPlayerTrackMetaData();
	(*TrackURI) = GetRealPlayerTrackURI();
	(*RelTime) = GetRealPlayerRelTime();
	(*AbsTime) = GetRealPlayerAbsTime();
	(*RelCount) = GetRealPlayerRelCount();
	(*AbsCount) = GetRealPlayerAbsCount();

	SMPDMRUpdateCurrentTrack(nConnectionId, GetRealPlayerTracks()); 
	SMPDMRUpdateCurrentTrackDuration(nConnectionId, GetRealPlayerTrackDuration());
	SMPDMRUpdateCurrentTrackURI(nConnectionId, GetRealPlayerTrackMetaData()); 
	SMPDMRUpdateCurrentTrackMetaData(nConnectionId, GetRealPlayerTrackURI());
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdateCurrentTrack (SMPInt nConnectionId, SMPChar * Track);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable TrackDuration is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param TrackDuration
*			[IN] new track duration of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdateCurrentTrack()
*/ 
SMP_ERROR_CODE SMPDMRUpdateCurrentTrackDuration (SMPInt nConnectionId, SMPChar *TrackDuration);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable MediaDuration is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param MediaDuration
*			[IN] new media duration of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdatePlaybackStorageMedium()
*/ 
SMP_ERROR_CODE SMPDMRUpdateCurrentMediaDuration (SMPInt nConnectionId, SMPChar *MediaDuration);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable TrackURI is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param TrackURI
*			[IN] new track uri of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdateCurrentTrack()
*/ 
SMP_ERROR_CODE SMPDMRUpdateCurrentTrackURI (SMPInt nConnectionId, SMPChar *TrackURI);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable TrackMetaData is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param TrackMetaData
*			[IN] new track meta data of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdateCurrentTrack()
*/ 
SMP_ERROR_CODE SMPDMRUpdateCurrentTrackMetaData (SMPInt nConnectionId, SMPChar *TrackMetaData);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable CurrentURI is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param CurrentURI
*			[IN] new av transport uri of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdatePlaybackStorageMedium()
*/ 
SMP_ERROR_CODE SMPDMRUpdateAVTransportURI (SMPInt nConnectionId, SMPChar *CurrentURI);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable CurrentURIMetaData is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param CurrentURIMetaData
*			[IN] new av transport uri metadata of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdatePlaybackStorageMedium()
*/ 
SMP_ERROR_CODE SMPDMRUpdateAVTransportURIMetaData (SMPInt nConnectionId, SMPChar *CurrentURIMetaData);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable NextURI is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param NextURI
*			[IN] next av transport uri of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdatePlaybackStorageMedium()
*/ 
SMP_ERROR_CODE SMPDMRUpdateNextAVTransportURI (SMPInt nConnectionId, SMPChar *NextURI);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable NextURIMetaData is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param NextURIMetaData
*			[IN] next av transport uri metadata of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdatePlaybackStorageMedium()
*/ 
SMP_ERROR_CODE SMPDMRUpdateNextAVTransportURIMetaData (SMPInt nConnectionId, SMPChar *NextURIMetaData);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable Actions is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param Actions
*			[IN] new transport action of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
*/ 
SMP_ERROR_CODE SMPDMRUpdateCurrentTransportActions (SMPInt nConnectionId, SMPChar *Actions);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable Sink is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param Sink
*			[IN] new sink protocol info of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	TCHAR** Sink;
	(*Sink) = GetRealPlayerSink();	

	SMPDMRUpdateSinkProtocolInfo(nConnectionId, GetRealPlayerSink());
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdateSinkProtocolInfo (SMPInt nConnectionId, SMPChar *Sink);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable ConnectionIDs is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param ConnectionIDs
*			[IN] new connection id of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	 TCHAR** ConnectionIDs;
	(*ConnectionIDs) = GetRealPlayerConnectionIDs();
	SMPDMRUpdateCurrentConnectionIDs(nConnectionId, GetRealPlayerConnectionIDs());
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdateCurrentConnectionIDs (SMPInt nConnectionId, SMPChar *ConnectionIDs);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable CurrentPresetNameList is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param CurrentPresetNameList
*			[IN] new preset name list of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	TCHAR** CurrentPresetNameList;
	(*CurrentPresetNameList) = GetRealPlayerCurrentPresetNameList();
	SMPDMRUpdatePresetNameList(nConnectionId, GetRealPlayerCurrentPresetNameList());
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdatePresetNameList (SMPInt nConnectionId, SMPChar *CurrentPresetNameList);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable CurrentMute is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param CurrentMute
*			[IN] new mute state of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	TCHAR** CurrentMute;
	TCHAR* Channel;
	RealPlayerChannel = Channel;
	(*CurrentMute) = GetRealPlayerCurrentMute();
	SMPDMRUpdateMute(nConnectionId, GetRealPlayerCurrentMute());
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdateMute (SMPInt nConnectionId, SMPChar * CurrentMute);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable CurrentVolume is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param CurrentVolume
*			[IN] current volume of the DMR
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	TCHAR** CurrentVolume;
	TCHAR* Channel;
	RealPlayerChannel = Channel;
	(*CurrentVolume) = GetRealPlayerCurrentVolume();
	SMPDMRUpdateVolume(nConnectionId, GetRealPlayerCurrentVolume());
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdateVolume (SMPInt nConnectionId, SMPChar * CurrentVolume);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable LastChangeAVT is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param pStateVariableVal
*			[IN] state variable value that indicate the last change av transport value
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p> See the example for SMPDMRUpdateCurrentPlayMode()
*/ 
SMP_ERROR_CODE SMPDMRUpdateLastChangeAVT( IN SMPInt nConnectionId,IN SMPChar *pStateVariableVal);

/**
* Notifies the DMR stack the status of the Renderer System. This function should be called every time
* the variable LastChangeRCS is updated.
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param pStateVariableVal
*			[IN] state variable value that indicate the LastChangeRCS value
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
{
	TCHAR* Channel;
	TCHAR* DesiredVolume;
	if(Channel == NULL)
		return FALSE;
	wcscpy_s(gChannel, Channel);
	SetRealPlayerChannel(gChannel);
	if(wcsnicmp(gChannel, _T("Master"), wcslen(_T("Master"))) == 0)
	{
		wcscpy_s(gVolumeMaster, DesiredVolume);
		SetRealPlayerVolume(gVolumeMaster);
	}
	else if(wcsnicmp(gChannel, _T("LF"), wcslen(_T("LF"))) == 0)
	{
		wcscpy_s(gVolumeLF, DesiredVolume);
		SetRealPlayerVolume(gVolumeLF);
	}
	else
	{
		wcscpy_s(gVolumeRF, DesiredVolume);
		SetRealPlayerVolume(gVolumeRF);
	}
	SMPDMRUpdateVolume(nConnectionId, GetRealPlayerVolume());

	SetUpdateRCS((*InstanceID), GetRealPlayerCurrentPresetNameList(), GetRealPlayerCurrentChannel(), GetRealPlayerCurrentMute(), GetRealPlayerCurrentVolume());
	SMPDMRUpdateLastChangeRCS(nConnectionId, GetUpdateRCS());

	return TRUE;
}
* @endcode
*/ 
SMP_ERROR_CODE SMPDMRUpdateLastChangeRCS( IN SMPInt nConnectionId,IN SMPChar *pStateVariableVal);


/********************************************
*      Action Response Functions (Renderer-->DMR)         *
*********************************************/

/**
* Send Response for Set AVTransport URI
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* CurrentURI = NULL; 
		char* CurrentURIMetaData = NULL; 

		if (TRUE == HSmpDMRValidateCommand(_T("SetAVTransportURI"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetCurrentURI(argList, &CurrentURI);
			HSmpDMRGetCurrentURIMetaData(argList, &CurrentURIMetaData);
			
			if(SetAVTransportURIToPlayer(nConnectionId, &InstanceID, CurrentURI, CurrentURIMetaData) == FALSE)
			{
				SMPDMRResponseSetAVTransportURI(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR); 
				RenderStop(nConnectionId, nActionId, argList);
				return;
			}
			SMPDMRResponseSetAVTransportURI(nConnectionId, nActionId, SMP_DMR_NOERROR);
			RenderStop(nConnectionId, nActionId, argList);
		}
		else 
		{
			SMPDMRResponseSetAVTransportURI(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR); 
		}
	}
* @endcode
*/ 
SMP_ERROR_CODE  SMPDMRResponseSetAVTransportURI (IN SMPInt nConnectionId, IN SMPInt nActionId, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for Get Media Info
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param NrTracks
*			[IN] number of tracks
*	@param MediaDuration
*			[IN] duration of media
*	@param CurrentURI
*			[IN] currently playing URI
*	@param CurrentURIMetaData
*			[IN] currently playing URI metadata
*	@param NextURI
*			[IN] next URI
*	@param NextURIMetaData
*			[IN] next URI metadata
*	@param PlayMedium
*			[IN] play medium
*	@param RecordMedium
*			[IN] record medium
*	@param WriteStatus
*			[IN] write status
*	@param nErr
*			[IN] error code
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* NrTracks = NULL;
		char* MediaDuration = NULL;
		char* CurrentURI = NULL;
		char* CurrentURIMetaData = NULL;
		char* NextURI = NULL;
		char* NextURIMetaData = NULL;
		char* PlayMedium = NULL;
		char* RecordMedium = NULL;
		char* WriteStatus = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetMediaInfo"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);

			GetMediaInfoFromPlayer(nConnectionId, &InstanceID, &NrTracks, &MediaDuration, &CurrentURI, &CurrentURIMetaData, 
									&NextURI, &NextURIMetaData, &PlayMedium, &RecordMedium, &WriteStatus);

			SMPDMRResponseGetMediaInfo(nConnectionId, nActionId, NrTracks, MediaDuration, CurrentURI, CurrentURIMetaData, NextURI, 
										NextURIMetaData, PlayMedium, RecordMedium, WriteStatus, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetMediaInfo(nConnectionId, nActionId, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
	}
* @endcode
*/ 
SMP_ERROR_CODE  SMPDMRResponseGetMediaInfo (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar * NrTracks, IN SMPChar *MediaDuration, 
											IN SMPChar *CurrentURI, IN SMPChar *CurrentURIMetaData, IN SMPChar *NextURI, 
											IN SMPChar *NextURIMetaData, IN SMPChar *PlayMedium, IN SMPChar *RecordMedium, 
											IN SMPChar *WriteStatus, SMP_DMR_ERROR_CODE nErr);
											
/**
* Send Response for Get Transport Info
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param CurrentTransportState
*			[IN] current transport state
*	@param CurrentTransportStatus
*			[IN] current transport status 
*	@param CurrentSpeed
*			[IN] current play speed 
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* CurrentTransportState = NULL;
		char* CurrentTransportStatus = NULL;
		char* CurrentSpeed = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetTransportInfo"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			
			GetTransportInfoFromPlayer(nConnectionId, &InstanceID, &CurrentTransportState, &CurrentTransportStatus, &CurrentSpeed);

			SMPDMRResponseGetTransportInfo(nConnectionId, nActionId, CurrentTransportState, CurrentTransportStatus, CurrentSpeed, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetTransportInfo(nConnectionId, nActionId, NULL, NULL, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
	}
* @endcode
*/ 
SMP_ERROR_CODE  SMPDMRResponseGetTransportInfo (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar *CurrentTransportState, 
												IN SMPChar *CurrentTransportStatus, IN SMPChar *CurrentSpeed, SMP_DMR_ERROR_CODE nErr);
												
/**
* Send Response for Get position Info
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param Track
*			[IN] current track
*	@param TrackDuration
*			[IN] track duration 
*	@param TrackMetaData
*			[IN] track meta data
*	@param TrackURI
*			[IN] track uri
*	@param RelTime
*			[IN] relative time of track
*	@param AbsTime
*			[IN] absolute time of track
*	@param RelCount
*			[IN] relative count of track
*	@param AbsCount
*			[IN] absolute count of track
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* Tracks = NULL;
		char* TrackDuration = NULL;
		char* TrackMetaData = NULL;
		char* TrackURI = NULL;
		char* RelTime = NULL;
		char* AbsTime = NULL;
		char* RelCount = NULL;
		char* AbsCount = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetPositionInfo"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			
			GetPositionInfoFromPlayer(nConnectionId, &InstanceID, &Tracks, &TrackDuration, &TrackMetaData, &TrackURI, &RelTime, &AbsTime, &RelCount, &AbsCount);

			SMPDMRResponseGetPositionInfo(nConnectionId, nActionId, Tracks, TrackDuration, TrackMetaData, TrackURI, RelTime, AbsTime, RelCount, AbsCount, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetPositionInfo(nConnectionId, nActionId, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, SMP_DMR_COMMANDVALIDATION_ERROR); 
		}
	}
* @endcode
*/ 												
SMP_ERROR_CODE  SMPDMRResponseGetPositionInfo (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar * Track, IN SMPChar *TrackDuration, 
												IN SMPChar *TrackMetaData, IN SMPChar *TrackURI, IN SMPChar *RelTime, IN SMPChar *AbsTime, 
												IN SMPChar * RelCount, IN SMPChar * AbsCount,  SMP_DMR_ERROR_CODE nErr);
												
/**
* Send Response for Get Device capabilities
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param PlayMedia
*			[IN] play media
*	@param RecMedia
*			[IN] recording media
*	@param RecQualityModes
*			[IN] recording quality modes
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* PlayMedia = NULL;
		char* RecMedia = NULL;
		char* RecQualityModes = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetDeviceCapabilities"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);

			GetDeviceCapabilitiesFromPlayer(nConnectionId, &InstanceID, &PlayMedia, &RecMedia, &RecQualityModes);

			SMPDMRResponseGetDeviceCapabilities(nConnectionId, nActionId, PlayMedia, RecMedia, RecQualityModes, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetDeviceCapabilities(nConnectionId, nActionId, NULL, NULL, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
	}
* @endcode
*/												
SMP_ERROR_CODE  SMPDMRResponseGetDeviceCapabilities (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar *PlayMedia, IN SMPChar *RecMedia, 
														IN SMPChar *RecQualityModes, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for Get Transport settings
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param PlayMode
*			[IN] play mode
*	@param RecQualityMode
*			[IN] recording quality mode
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* PlayMode = NULL;
		char* RecQualityMode = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetTransportSettings"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);

			GetTransportSettingsFromPlayer(nConnectionId, &InstanceID, &PlayMode, &RecQualityMode);

			SMPDMRResponseGetTransportSettings(nConnectionId, nActionId, PlayMode, RecQualityMode, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetTransportSettings(nConnectionId, nActionId, NULL, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
	}
* @endcode
*/
SMP_ERROR_CODE  SMPDMRResponseGetTransportSettings (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar *PlayMode, IN SMPChar *RecQualityMode, 
													SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for Set play mode
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* NewPlayMode = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("SetPlayMode"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetNewPlayMode(argList, &NewPlayMode);
			
			SetPlayModeToPlayer(nConnectionId, &InstanceID, NewPlayMode);
			
			SMPDMRResponseSetPlayMode(nConnectionId, nActionId, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseSetPlayMode(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/													
SMP_ERROR_CODE  SMPDMRResponseSetPlayMode (IN SMPInt nConnectionId, IN SMPInt nActionId, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for play
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* Speed = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("Play"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetSpeed(argList, &Speed);

			nConnectionIdTest = nConnectionId;

			if(ControlPlayer(nConnectionId, &InstanceID, PLAYPLAYER, Speed) == FALSE)
			{
				SMPDMRResponsePlay(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
				HSmpDMRReleaseResources(argList);
				return;
			}
			SMPDMRResponsePlay(nConnectionId, nActionId, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponsePlay(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponsePlay (IN SMPInt nConnectionId, IN SMPInt nActionId, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for pause
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
* @endcode
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 

		if (TRUE == HSmpDMRValidateCommand(_T("Pause"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);

			if(ControlPlayer(nConnectionId, &InstanceID, PAUSEPLAYER, NULL) == FALSE)
			{
				SMPDMRResponsePause(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
				HSmpDMRReleaseResources(argList);
				return;
			}
			SMPDMRResponsePause(nConnectionId, nActionId, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponsePause(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponsePause (IN SMPInt nConnectionId, IN SMPInt nActionId, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for stop
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 

		if (TRUE == HSmpDMRValidateCommand(_T("Stop"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);

			if(ControlPlayer(nConnectionId, &InstanceID, STOPPLAYER, NULL) == FALSE)
			{
				SMPDMRResponseStop(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
				HSmpDMRReleaseResources(argList);
				return;
			}
			SMPDMRResponseStop(nConnectionId, nActionId, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseStop(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseStop (IN SMPInt nConnectionId, IN SMPInt nActionId, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for seek
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL;
		char* Unit = NULL;
		char* Target = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("Seek"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetUnit(argList, &Unit);
			HSmpDMRGetTarget(argList, &Target);

			if(SeekFromRender(nConnectionId, Unit, Target) == 0)
			{
				SMPDMRResponseSeek(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
				HSmpDMRReleaseResources(argList);
				return;
			}
			SMPDMRResponseSeek(nConnectionId, nActionId, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseSeek(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseSeek (IN SMPInt nConnectionId, IN SMPInt nActionId, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for list presets
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param CurrentPresetNameList
*			[IN] current preset name list
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* CurrentPresetNameList = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("ListPresets"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);

			GetListPresetsFromPlayer(nConnectionId, &InstanceID, &CurrentPresetNameList);

			SMPDMRResponseListPresets(nConnectionId, nActionId, CurrentPresetNameList, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseListPresets(nConnectionId, nActionId, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseListPresets (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar *CurrentPresetNameList, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for select preset
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* PresetName = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("SelectPreset"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetPresetName(argList, &PresetName);

			if(SelectPresetFromRender(nConnectionId, PresetName) == FALSE)
			{
				SMPDMRResponseSelectPreset(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
				HSmpDMRReleaseResources(argList);
				return;
			}
			SMPDMRResponseSelectPreset(nConnectionId, nActionId, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseSelectPreset(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseSelectPreset (IN SMPInt nConnectionId, IN SMPInt nActionId, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for Get Mute
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param CurrentMute
*			[IN] current mute
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* Channel = NULL;
		char* CurrentMute = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetMute"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetChannel(argList, &Channel);

			GetMuteFromPlayer(nConnectionId, &InstanceID, &CurrentMute, Channel);

			if(GetMuteFromRender(nConnectionId, Channel) == FALSE)
			{
				SMPDMRResponseGetMute(nConnectionId, nActionId, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
				HSmpDMRReleaseResources(argList);
				return;
			}
			SMPDMRResponseGetMute(nConnectionId, nActionId, CurrentMute, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetMute(nConnectionId, nActionId, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseGetMute (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar * CurrentMute, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for Set Mute
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* Channel = NULL;
		char* DesiredMute = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("SetMute"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetChannel(argList, &Channel);
			HSmpDMRGetDesiredMute(argList, &DesiredMute);

			if(SetMuteFromRender(nConnectionId, &InstanceID, Channel, DesiredMute) == FALSE)
			{
				SMPDMRResponseSetMute(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
				HSmpDMRReleaseResources(argList);
				return;
			}
			SMPDMRResponseSetMute(nConnectionId, nActionId, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseSetMute(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseSetMute (IN SMPInt nConnectionId, IN SMPInt nActionId, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for Get volume
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param CurrentVolume
*			[IN] current volume
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* Channel = NULL;
		char* CurrentVolume = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetVolume"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetChannel(argList, &Channel);

			GetVolumeFromPlayer(nConnectionId, &InstanceID, &CurrentVolume, Channel);

			if(GetVolumeFromRender(nConnectionId, Channel) == FALSE)
			{
				SMPDMRResponseGetVolume(nConnectionId, nActionId, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
				HSmpDMRReleaseResources(argList);
				return;
			}
			SMPDMRResponseGetVolume(nConnectionId, nActionId, CurrentVolume,SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetVolume(nConnectionId, nActionId, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseGetVolume (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar * CurrentVolume, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for set volume
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* InstanceID = NULL; 
		char* Channel = NULL;
		char* DesiredVolume = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("SetVolume"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetChannel(argList, &Channel);
			HSmpDMRGetDesiredVolume(argList, &DesiredVolume);
			
			if(SetVolumeFromRender(nConnectionId, &InstanceID, Channel, DesiredVolume) == FALSE)
			{
				SMPDMRResponseSetVolume(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
				HSmpDMRReleaseResources(argList);
				return;
			}
			SMPDMRResponseSetVolume(nConnectionId, nActionId, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseSetVolume(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseSetVolume (IN SMPInt nConnectionId, IN SMPInt nActionId, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for set volume
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param ConnectionIDs
*			[IN] connection id's
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* ConnectionIDs = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetCurrentConnectionIDs"), argList)) 
		{
			GetCurrentConnectionIDsFromPlayer(nConnectionId, &ConnectionIDs);
			SMPDMRResponseGetCurrentConnectionIDs(nConnectionId, nActionId, ConnectionIDs, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetCurrentConnectionIDs(nConnectionId, nActionId, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseGetCurrentConnectionIDs (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar *ConnectionIDs, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for set volume
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param RcsID
*			[IN] rendering control service id
*	@param AVTransportID
*			[IN] AV Transport id
*	@param PeerConnectionID
*			[IN] peer connection id
*	@param ProtocolInfo
*			[IN] protocol info
*	@param PeerConnectionManager
*			[IN] peer connection manager
*	@param Direction
*			[IN] direction
*	@param Status
*			[IN] status
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* ConnectionID = NULL; 
		char* RcsID = NULL;
		char* AVTransportID = NULL;
		char* PeerConnectionID = NULL;
		char* ProtocolInfo = NULL;
		char* PeerConnectionManager = NULL;
		char* Direction = NULL;
		char* Status = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetCurrentConnectionInfo"), argList)) 
		{
			HSmpDMRGetConnectionID(argList, &ConnectionID);
			GetCurrentConnectionInfoFromPlayer(nConnectionId, &RcsID, &AVTransportID, &PeerConnectionID, &ProtocolInfo, &PeerConnectionManager, &Direction, &Status);
			SMPDMRResponseGetCurrentConnectionInfo(nConnectionId, nActionId, RcsID, AVTransportID, PeerConnectionID, ProtocolInfo, PeerConnectionManager, Direction, 
													Status, SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetCurrentConnectionInfo(nConnectionId, nActionId, NULL, NULL, NULL, NULL, NULL, NULL, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/	
SMP_ERROR_CODE  SMPDMRResponseGetCurrentConnectionInfo (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar * RcsID, 
														IN SMPChar * AVTransportID, IN SMPChar * PeerConnectionID, 
														IN SMPChar *ProtocolInfo, IN SMPChar *PeerConnectionManager, 
														IN SMPChar *Direction, IN SMPChar *Status, SMP_DMR_ERROR_CODE nErr);

/**
* Send Response for set volume
*	@param nConnectionId
*			[IN] connection id of the DMR
*	@param nActionId
*			[IN] action id
*	@param Sink
*			[IN] sink
*	@param nErr
*			[IN] error code if the action failed
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void XXX(int nConnectionId, int nActionId, SMPRequest argList)
	{
		char* Sink = NULL;

		if (TRUE == HSmpDMRValidateCommand(_T("GetProtocolInfo"), argList)) 
		{
			GetProtocolInfoFromPlayer(nConnectionId, &Sink);
			SMPDMRResponseGetProtocolInfo(nConnectionId, nActionId, Sink,  SMP_DMR_NOERROR);
		}
		else
		{
			SMPDMRResponseGetProtocolInfo(nConnectionId, nActionId, NULL, SMP_DMR_COMMANDVALIDATION_ERROR);
		}
		HSmpDMRReleaseResources(argList);
	}
* @endcode
*/															
SMP_ERROR_CODE  SMPDMRResponseGetProtocolInfo (IN SMPInt nConnectionId, IN SMPInt nActionId, IN SMPChar *Sink, SMP_DMR_ERROR_CODE nErr);


/**********************************************
*      Initaliztion and Stopping Functions    *
**********************************************/
/**
* This function used to initialize the DMR
*	@param stSMPDMRInit
*			[IN] initialization structure that contains the DMR initialize info
*	@param pnConnectionId
*			[IN] connection id
*	@param pDeviceDescripPath
*			[IN] dmr device description path
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void InitializeDMR()
	{
		SMPStateVarContainer pStateContainer = NULL;

		SMP_DMR_INIT_T  stCallbacks = {
		...
			};

		SMPDMRInitialize ( &stCallbacks, &gDMRConnectionID, DMR_DESCRIPTION_FILE_PATH);
		HSmpDMRCreateStateVarContainer(&pStateContainer);

		...
		
		SMPDMRStart (gDMRConnectionID , pStateContainer);
	}
* @endcode
*/		
SMP_ERROR_CODE SMPDMRInitialize (SMP_DMR_INIT_T *stSMPDMRInit, OUT SMPInt *pnConnectionId, SMPChar* pDeviceDescripPath);

/**
* This function used to terminate the DMR
*	@param nConnectionId
*			[IN] connection id
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	void TerminateDMR()
	{
		...
		SMPDMRStop(gDMRConnectionID);
		SMPDMRTerminate(gDMRConnectionID);
	}
* @endcode
*/		
SMP_ERROR_CODE SMPDMRTerminate(SMPInt nConnectionId);

/**
* This function used to start the DMR
*	@param nConnectionId
*			[IN] connection id
*	@param pCurrState
*			[IN] current state of the renderer
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b> See example for SMPDMRInitialize()
*
*/	
SMP_ERROR_CODE SMPDMRStart(SMPInt nConnectionId, SMPStateVarContainer pCurrState);

/**
* This function used to stop the DMR
*	@param nConnectionId
*			[IN] connection id
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b> See example for SMPDMRTerminate()
*
*/	
SMP_ERROR_CODE SMPDMRStop(SMPInt nConnectionId);

/**
* This function used to stop the DMR
*	@param InstanceID
*			[IN] instance id
*	@param NrTracks
*			[IN] number of tracks
*	@param MediaDuration
*			[IN] media duration
*	@param CurrentURI
*			[IN] current uri
*	@param CurrentURIMetaData
*			[IN] current URI meta data
*	@param NextURI
*			[IN] next uri
*	@param NextURIMetaData
*			[IN] next URI metadata
*	@param PlayMedium
*			[IN] play medium
*	@param WriteStatus
*			[IN] write status
*	@param CurrentTransportState
*			[IN] current transport state
*	@param CurrentTransportStatus
*			[IN] current transport status
*	@param CurrentSpeed
*			[IN] current speed
*	@param Tracks
*			[IN] tracks
*	@param TrackDuration
*			[IN] track duration
*	@param TrackMetaData
*			[IN] track meta data
*	@param TrackURI
*			[IN] track URI
*	@param PlayMedia
*			[IN] play media
*	@param RecMedia
*			[IN] recording media
*	@param RecQualityModes
*			[IN] recording quality modes
*	@param PlayMode
*			[IN] paly mode
*	@param RecQualityMode
*			[IN] recording quality mode
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	bool XXX(int nConnectionId, char** InstanceID, char* CurrentURI, char* CurrentURIMetaData)
	{
		if(gCurrentURI != NULL)
		{
			SetPlayerState(nConnectionId, _T("STOPPED"));
			strcpy(gCurrentURI, CurrentURI);
			SetRealPlayerCurrentURI(gCurrentURI);
			strcpy(gCurrentURIMetaData, CurrentURIMetaData);
			SetRealPlayerCurrentURIMetaData(gCurrentURIMetaData);
			SMPDMRUpdateAVTransportURI(nConnectionId, GetRealPlayerCurrentURI()); 
			SMPDMRUpdateAVTransportURIMetaData(nConnectionId, GetRealPlayerCurrentURIMetaData());

			SetUpdateAVTS((*InstanceID), GetRealPlayerNrTracks(), GetRealPlayerMediaDuration(), GetRealPlayerCurrentURI(), GetRealPlayerCurrentURIMetaData(),
							GetRealPlayerNextURI(), GetRealPlayerNextURIMetaData(), GetRealPlayerPlayMedium(), GetRealPlayerWriteStatus(), 
							GetRealPlayerCurrentTransportState(), GetRealPlayerCurrentTransportStatus(), GetRealPlayerCurrentSpeed(), GetRealPlayerTracks(), 
							GetRealPlayerTrackDuration(), GetRealPlayerTrackMetaData(), GetRealPlayerTrackURI(), GetRealPlayerPlayMedia(), GetRealPlayerRecMedia(), 
							GetRealPlayerRecQualityModes(), GetRealPlayerPlayMode(), GetRealPlayerRecQualityMode());
			SMPDMRUpdateLastChangeAVT(nConnectionId, GetUpdateAVTS());
		}
		else
		{
		...
		}
		return TRUE;
	}
* @endcode
*/	
int SetUpdateAVTS(SMPChar* InstanceID, SMPChar* NrTracks, SMPChar* MediaDuration, SMPChar* CurrentURI, 
					SMPChar* CurrentURIMetaData, SMPChar* NextURI, SMPChar* NextURIMetaData, SMPChar* PlayMedium, 
					SMPChar* WriteStatus, SMPChar* CurrentTransportState, SMPChar* CurrentTransportStatus, 
					SMPChar* CurrentSpeed, SMPChar* Tracks, SMPChar* TrackDuration, SMPChar* TrackMetaData, 
					SMPChar* TrackURI, SMPChar* PlayMedia, SMPChar* RecMedia, SMPChar* RecQualityModes, 
					SMPChar* PlayMode, SMPChar* RecQualityMode);

/**
* This function used to get update of AVTS
*	@return 
*		updates of AVTS
*	@ingroup DMRUI
* <p><b>Example: </b> See the example for SetUpdateAVTS()
*
*/						
SMPChar* GetUpdateAVTS();

/**
* This function used to set update for RCS
*	@param InstanceID
*			[IN] instacnce Id
*	@param CurrentPresetNameList
*			[IN] current preset name list
*	@param CurrentChannel
*			[IN] current channel
*	@param CurrentMute
*			[IN] current mute
*	@param CurrentVolume
*			[IN] current volume
*	@return 
*		SMP_DMR_NOERROR on success or errorcode on failure
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	bool XXX(int nConnectionId, char** InstanceID, char* Channel, char* DesiredVolume)
	{
		if(Channel == NULL)
			return FALSE;
		strcpy(gChannel, Channel);
		SetRealPlayerChannel(gChannel);
		if(strncmp(gChannel, _T("Master"), strlen(_T("Master"))) == 0)
		{
			strcpy(gVolumeMaster, DesiredVolume);
			SetRealPlayerVolume(gVolumeMaster);
		}
		else if(strncmp(gChannel, _T("LF"), strlen(_T("LF"))) == 0)
		{
			strcpy(gVolumeLF, DesiredVolume);
			SetRealPlayerVolume(gVolumeLF);
		}
		else
		{
			strcpy(gVolumeRF, DesiredVolume);
			SetRealPlayerVolume(gVolumeRF);
		}
		
		SMPDMRUpdateVolume(nConnectionId, GetRealPlayerVolume());

		SetUpdateRCS((*InstanceID), GetRealPlayerCurrentPresetNameList(), GetRealPlayerCurrentChannel(), GetRealPlayerCurrentMute(), GetRealPlayerCurrentVolume());
		SMPDMRUpdateLastChangeRCS(nConnectionId, GetUpdateRCS());

		return TRUE;
	}
* @endcode
*/	
int SetUpdateRCS(SMPChar* InstanceID, SMPChar* CurrentPresetNameList, SMPChar* CurrentChannel, SMPChar* CurrentMute, SMPChar* CurrentVolume);

/**
* This function used to get update of Rendering Control Service
*	@return 
*		updates of RCS
*	@ingroup DMRUI
* <p><b>Example: </b> See the example for SetUpdateRCS()
*
*/	
SMPChar* GetUpdateRCS();

/**
* This function used to generate last change
*	@param servicetype
			[IN] service type 
*	@param pArgumentList
*			[IN] argument list containing the last change
*	@param pRCSChannel
*			[IN] rendering control service channel
*	@return 
*		Last change
*	@ingroup DMRUI
* <p><b>Example: </b></p>
* @code
	{
		SMPResponse pArgumentList;
		SMPStArgument*  tempArgStore;

		if ( NULL == (pArgumentList = HSmpCDAllocResponseResources()))
		{
			return 0;
		}

		tempArgStore = DMRCreateArgument(INSTANCE_ID, InstanceID);
		if ( NULL == tempArgStore )
		{
			DMRArgListFreeAllItem(pArgumentList);
			return 0;
		}
		DMRArgListAddItem(pArgumentList, (SMPVoid *) tempArgStore);

		tempArgStore = DMRCreateArgument(PRESET_NAME_LIST, CurrentPresetNameList);
		if ( NULL == tempArgStore )
		{
			DMRArgListFreeAllItem(pArgumentList);
			return 0;
		}
		DMRArgListAddItem(pArgumentList, (SMPVoid *) tempArgStore);

		tempArgStore = DMRCreateArgument(MUTE, CurrentMute);
		if ( NULL == tempArgStore )
		{
			DMRArgListFreeAllItem(pArgumentList);
			return 0;
		}
		DMRArgListAddItem(pArgumentList, (SMPVoid *) tempArgStore);

		tempArgStore = DMRCreateArgument(VOLUME, CurrentVolume);
		if ( NULL == tempArgStore )
		{
			DMRArgListFreeAllItem(pArgumentList);
			return 0;
		}
		DMRArgListAddItem(pArgumentList, (SMPVoid *) tempArgStore);

		if( gLastChangeRCS )
		{
			delete gLastChangeRCS;
			gLastChangeRCS = NULL;
		}

		gLastChangeRCS = GenerateLastChange( LAST_CHANGE_RCS, pArgumentList, CurrentChannel);

		DMRArgListFreeAllItem(pArgumentList);
		return 1;
	}
* @endcode
*/	
SMPChar* GenerateLastChange(IN const SMPChar* servicetype, IN SMPResponse pArgumentList, IN SMPChar* pRCSChannel);

#ifdef __cplusplus
	}
#endif

#endif // __SMPDMRUI_H

