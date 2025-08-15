/*
* Copyright (c) 2008 TN R&D center, Samsung Electronics, Inc.
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*/

/**
*/

#ifndef DMRSUPPORT_H
#define DMRSUPPORT_H

#include "SMPGenericCommon.h"
#include "SMPString.h"

/* Service Name */
#define  RC_SERVICETYPE 				_T("urn:schemas-upnp-org:service:RenderingControl")
#define  CM_SERVICETYPE 				_T("urn:schemas-upnp-org:service:ConnectionManager")
#define  AVT_SERVICETYPE 				_T("urn:schemas-upnp-org:service:AVTransport")

/* Action Names */
#define SET_AVTRANSPORT_URI 					_T("SetAVTransportURI")
#define GET_MEDIA_INFO 							_T("GetMediaInfo")
#define GET_TRANSPORT_INFO 						_T("GetTransportInfo")
#define GET_POSITION_INFO 						_T("GetPositionInfo")
#define GET_DEVICE_CAPABILITIES 				_T("GetDeviceCapabilities")
#define GET_TRANSPORT_SETTINGS 					_T("GetTransportSettings")
#define SET_PLAY_MODE							_T("SetPlayMode")
#define PLAY									_T("Play")
#define PAUSE									_T("Pause")
#define STOP									_T("Stop")
#define SEEK									_T("Seek")
#define LIST_PRESETS							_T("ListPresets")
#define SELECT_PRESET							_T("SelectPreset")
#define GET_MUTE								_T("GetMute")
#define SET_MUTE								_T("SetMute")
#define GET_VOLUME								_T("GetVolume")
#define SET_VOLUME								_T("SetVolume")
#define GET_CURRENT_CONNECTION_IDS				_T("GetCurrentConnectionIDs")
#define GET_CURRENT_CONNECTION_INFO				_T("GetCurrentConnectionInfo")
#define GET_PROTOCOL_INFO						_T("GetProtocolInfo")

/* Outgoing Attribute Names */
#define INSTANCE_ID								_T("InstanceID")
#define TRANSPORT_STATE							_T("TransportState")
#define TRANSPORT_STATUS						_T("TransportStatus")
#define PLAYBACK_STORAGE_MEDIUM					_T("PlaybackStorageMedium")
#define POSSIBLE_PLAYBACK_STORAGE_MEDIA			_T("PossiblePlaybackStorageMedia")
#define POSSIBLE_RECORD_STORAGE_MEDIA			_T("PossibleRecordStorageMedia")
#define CURRENT_PLAY_MODE						_T("CurrentPlayMode")
#define TRANSPORT_PLAY_SPEED					_T("TransportPlaySpeed")
#define RECORD_MEDIUM_WRITE_STATUS				_T("RecordMediumWriteStatus")
#define POSSIBLE_RECORD_QUALITY_MODES			_T("PossibleRecordQualityModes")
#define CURRENT_RECORD_QUALITY_MODE				_T("CurrentRecordQualityMode")
#define NUMBER_OF_TRACKS						_T("NumberOfTracks")
#define CURRENT_TRACK							_T("CurrentTrack")
#define CURRENT_TRACK_DURATION					_T("CurrentTrackDuration")
#define CURRENT_MEDIA_DURATION					_T("CurrentMediaDuration")
#define CURRENT_TRACK_URI						_T("CurrentTrackURI")
#define CURRENT_TRACK_META_DATA					_T("CurrentTrackMetaData")
#define AVTRANSPORT_URI							_T("AVTransportURI")
#define AVTRANSPORT_URI_META_DATA				_T("AVTransportURIMetaData")
#define NEXT_AVTRANSPORT_URI					_T("NextAVTransportURI")
#define NEXT_AVTRANSPORT_URI_META_DATA			_T("NextAVTransportURIMetaData")
#define CURRENT_TRANSPORT_ACTIONS				_T("CurrentTransportActions")
#define SINK_PROTOCOLINFO						_T("SinkProtocolInfo")
#define CURRENT_CONNECTION_IDS					_T("CurrentConnectionIDs")
#define PRESET_NAME_LIST						_T("PresetNameList")
#define MUTE									_T("Mute")
#define VOLUME									_T("Volume")
#define LAST_CHANGE								_T("LastChange")

////////////////////////////////////////////////////////////////////////////////////////////////////

#define CURRENT_TRANSPORT_STATE					_T("CurrentTransportState")
#define CURRENT_TRANSPORT_STATUS				_T("CurrentTransportStatus")
#define PLAY_MEDIUM 							_T("PlayMedium")
#define RECORD_MEDIUM							_T("RecordMedium")
#define PLAY_MEDIA								_T("PlayMedia")
#define REC_MEDIA								_T("RecMedia")
#define PLAY_MODE								_T("PlayMode")
#define CURRENT_SPEED							_T("CurrentSpeed")
#define WRITE_STATUS							_T("WriteStatus")
#define REC_QUALITY_MODES						_T("RecQualityModes")
#define REC_QUALITY_MODE						_T("RecQualityMode")
#define NR_TRACKS								_T("NrTracks")
#define TRACK									_T("Track")
#define TRACK_DURATION							_T("TrackDuration")
#define MEDIA_DURATION							_T("MediaDuration")
#define TRACK_URI							    _T("TrackURI")
#define TRACK_META_DATA							_T("TrackMetaData")
#define CURRENT_URI								_T("CurrentURI")
#define CURRENT_URI_META_DATA					_T("CurrentURIMetaData")
#define NEXT_URI							    _T("NextURI")
#define NEXT_URI_META_DATA						_T("NextURIMetaData")
#define ACTIONS									_T("Actions")
#define SINK									_T("Sink")
#define CONNECTION_IDS							_T("ConnectionIDs")
#define CURRENT_PRESET_NAME_LIST                _T("CurrentPresetNameList")
#define CURRENT_MUTE							_T("CurrentMute")
#define CURRENT_VOLUME							_T("CurrentVolume")

#define REL_TIME								_T("RelTime")
#define ABS_TIME								_T("AbsTime")
#define REL_COUNT								_T("RelCount")
#define ABS_COUNT								_T("AbsCount")
#define RCS_ID									_T("RcsID")
#define AV_TRANSPORT_ID							_T("AVTransportID")
#define PEER_CONNECTION_ID						_T("PeerConnectionID")
#define PROTOCOL_INFO							_T("ProtocolInfo")
#define PEER_CONNECTION_MANAGER					_T("PeerConnectionManager")
#define DIRECTION								_T("Direction")
#define STATUS									_T("Status")


#define SIZE_APPLIST (sizeof(SMPAppList))

#define NO_VAL                                       0
#define ATTRIBUTES_SET_AVTRANSPORT_URI               1
#define ATTRIBUTES_GET_MEDIA_INFO					 2
#define ATTRIBUTES_GET_TRANSPORT_INFO                3
#define ATTRIBUTES_GET_POSITION_INFO                 4
#define ATTRIBUTES_GET_DEVICE_CAPABILITIES           5
#define ATTRIBUTES_GET_TRANSPORT_SETTINGS            6
#define ATTRIBUTES_SET_PLAY_MODE                     7
#define ATTRIBUTES_PLAY								 8
#define ATTRIBUTES_PAUSE							 9
#define ATTRIBUTES_STOP								 10
#define ATTRIBUTES_SEEK								 11
#define ATTRIBUTES_LIST_PRESETS					     12
#define ATTRIBUTES_SELECT_PRESET					 13
#define ATTRIBUTES_GET_MUTE							 14
#define ATTRIBUTES_SET_MUTE							 15
#define ATTRIBUTES_GET_VOLUME						 16
#define ATTRIBUTES_SET_VOLUME						 17
#define ATTRIBUTES_GET_CURRENT_CONNECTION_IDS		 18
#define ATTRIBUTES_GET_CURRENT_CONNECTION_INFO		 19
#define ATTRIBUTES_GET_PROTOCOL_INFO				 20


typedef struct
{
	SMPInt		valCode;
	SMPInt		noOfAttribs;
	const SMPChar*	pValAttribList[15];
} stValInfo ;


typedef struct
{
	SMPInt nCode;
	const SMPChar* strErr;
} DMError;

typedef struct
{
	SMPInt nCode;
	SMPChar* strErr;
} DMRParameterLiSt;


typedef struct
{
	SMPChar*		pArgumentName;
	SMPChar*		pArgumentVal;
}SMPStArgument;


typedef struct
{
	SMPChar*	pServiceType;			/**<  Service Type  */
	SMPRequest	pStateVarList;			/**<  State variable List */
}SMPDMRStateVarInfo;


/*********************************************************************************************************
*	 									HELPER FUNCTIONS FOR DMR										 *
*********************************************************************************************************/

SMPStArgument* DMRCreateArgument ( IN const SMPChar* pArgName, IN SMPChar* pArgVal );

const SMPChar* getDMRExceptionDesc (SMP_ERROR_CODE nErr );

SMPBool DMRArgListAddItem ( SMPRequest pList, SMPVoid* pvListData );

SMPBool DMRArgListFreeAllItem ( SMPRequest pList );

SMPBool DMRStateVarContainerFreeAllItem ( SMPStateVarContainer pList );

SMPChar* DMRGenerateErrorSOAPBody(IN SMPInt errorCode);

SMPChar* DMRGenerateSOAPBody (IN const SMPChar* servicetype, IN const SMPChar* actionname, IN SMPResponse pArgumentList );

SMPVoid DMRFreestArgument ( SMPAny* pArgument );

#endif // DMRSUPPORT_H

