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
* @file		ServiceType.h
* @brief		This file has all the service type related defines.
* @author	Ganesh
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef SERVICETYPE_H
#define SERVICETYPE_H

/* Service types strings */
/* Device Service type */
#define	DEVICE_SERVICE_STRING					_T("DeviceService")

#define	GETDEVICELIST_STRING					_T("GetDeviceList")
#define	GETDEVICEINFO_STRING					_T("GetDeviceInfo")
#define	CDS_GETSORTCAPABILITIES_STRING		_T("GetSortCapabilities")
#define	CDS_GETSEARCHCAPABILITIES_STRING		_T("GetSearchCapabilities")
#define	RESCAN_STRING								_T("Rescan")
#define	DEVICE_ADDED_STRING						_T("DeviceAdded")
#define	DEVICE_REMOVED_STRING					_T("DeviceRemoved")
#define	DEVICE_VALIDATED_STRING					_T("DeviceValidated")
#define    GETDEVICECAPABILITY_STRING		_T("GetCapability")

/* CDS Service type */
#define	CDS_SERVICE_STRING						_T("ContentDirectory")

#define	CDS_SYSTEMUPDATEID_STRING			_T("SystemUpdateID" )
#define	CDS_CONTAINERUPDATEID_STRING		_T("ContainerUpdateIDs" )

#define	CDS_BROWSE_STRING						_T("Browse")
#define	CDS_SEARCH_STRING						_T("Search")
#define	CDS_BROWSEACTION_STRING				_T("BrowseAction")
#define	CDS_SEARCHACTION_STRING				_T("SearchAction")
#define	CDS_GETCHILDCOUNT_STRING				_T("GetChildCount")
#define	CDS_GETOBJECTINFO_STRING				_T("GetObjectInfo")
#define	CDS_GETPARENTID_STRING				_T("GetParentId")
#define	CDS_BROWSEROOT_STRING				_T("BrowseRoot")

#define	CDS_PARENTID_STRING						_T("ParentId")
#define	CDS_CHILDCOUNT_STRING					_T("ChildCount")
#define	CDS_OBJECTINFO_STRING					_T("objectinfo")

#define CDS_OBJECTID_STRING				_T("ObjectId")
#define CDS_IMPORTURI_STRING				_T("ImportUri")
#define CDS_TRANSFERID_STRING				_T("TransferId")

#define CDS_TRANSFER_STATUS_STRING	_T("TransferStatus")
#define CDS_TRANSFER_LEN_STRING		_T("TransferLength")
#define CDS_TRANSFER_TOTAL_STRING	_T("TransferTotal")
#define CDS_ANY_CONATINER_STRING		_T("DLNA.ORG_AnyContainer")



#define 	CDS_CREATOBJECT_STRING					_T("CrateObject")
#define 	CDS_DESTROYOBJECT_STRING					_T("DestroyObject")
#define 	CDS_DELETERESOURCE_STRING				_T("DeleteResource")
#define	CDS_STOP_TRANSFER_STRING					_T("StopTransferResource")
#define 	CDS_IMPORTRESOURCE_STRING				_T("ImportResource")
#define	CDS_DOWNLOAD_STRING						_T("Download")
#define	CDS_STOP_DOWNLOAD_STRING				_T("StopDownload")
#define 	CDS_GET_TRANSFERPROGRESS_STRING			_T("GetTransferProgress")
#define	CDS_COPY_STRING						_T("CopyToDms")

#define CDS_IMAGE_CLASS_STRING			_T("object.item.imageItem.photo")
#define CDS_AUDIO_CLASS_STRING			_T("object.item.audioItem")
#define CDS_VIDEO_CLASS_STRING			_T("object.item.videoItem")

/* AVTS Service type */
#define	AVTS_SERVICE_STRING						_T("AVTransport")

#define	SET_AVT_URI_STRING						_T("SetAVTransportURI")
#define	GET_POSITION_INFO_STRING				_T("GetPositionInfo")
#define	GET_PLAY_STATE_STRING					_T("GetPlayState")
#define	PAUSE_STRING								_T("Pause")
#define	PLAY_STRING								_T("Play")
#define	RESUME_STRING								_T("Resume")
#define	SEEK_STRING									_T("Seek")
#define	STOP_STRING								_T("Stop")

#define	DEVICELIST_STRING							_T("devicelist")
#define	DEVICEINFO_STRING						_T("deviceinfo")
#define	CDS_RESULT_STRING						_T("Result")

#define MRCP_STRING				_T("MRCP")
#define MSCP_STRING				_T("MSCP")

#define DMC_STRING				_T("DMC")
#define DMS_STRING				_T("DMS")
#define XML_STRING				_T("xml")
#define PATH_SEPARATOR _T("/")

#define GDP_STRING 				_T("GenericDeviceProfile")
#define GCPP_STRING 				_T("GenericCPProfile")
/* CMS Service type */
#define	CMS_SERVICE_STRING						_T("ConnectionManager")

#define	GET_PROTOCOL_INFO_STRING			_T("GetProtocolInfo")

/* RenderingControl Service type */
#define	RENDERING_SERVICE_STRING				_T("RenderingControl")

#define	GET_MUTE_STRING							_T("GetMute")
#define	SET_MUTE_STRING							_T("SetMute")

#define	GET_VOLUME_STRING						_T("GetVolume")
#define	SET_VOLUME_STRING						_T("SetVolume")

#define	MUTE_STRING								_T("Mute")
#define	VOLUME_STRING								_T("Volume")

#define	CHANNEL_STRING							_T("Channel")

#define	CMNDERROR_STRING						_T("ErrorCode")
#define	CMNDDETAILERROR_STRING				_T("DetaialError")

#define STATE_VARIABLE_STRING _T("StateVariable") 

/* Service types */
typedef enum eServiceType
{
	/* SSDP Related Service Types. */
	SSDP_SERVICE = 100,								/* SSDP Service Type */

	/* SSDP Client Service Types. */
	CLIENT_SSDP_ALIVE,								/* SSDP Alive client Service Type */
	CLIENT_SSDP_BYEBYE,								/* SSDP ByeBye client Service Type */
	CLIENT_SSDP_MSEARCH,							/* SSDP Msearch client Service Type */
	CLIENT_SSDP_RECEIVER,							/* SSDP Receiver client Service Type */
	CLIENT_SSDP_SENDER,								/* SSDP Sender client Service Type */

	/* SSDP Server Service Types. */
	SERVER_SSDP_ALIVE,								/* SSDP Alive server Service Type */
	SERVER_SSDP_BYEBYE,								/* SSDP ByeBye server Service Type */
	SERVER_SSDP_MSEARCH,							/* SSDP Msearch server Service Type */
	SERVER_SSDP_RECEIVER,							/* SSDP Receiver server Service Type */
	SERVER_SSDP_SENDER,								/* SSDP Sender server Service Type */


	/* Description Related Service Types. */
	DESCRIPTION_SERVICE = 200,						/* Description Service Type */

	/* Description Client Service Types. */
	CLIENT_GETDEVICE_DESCRIPTION,				/* Get Device description client Service Type */
	CLIENT_GETSERVICE_DESCRIPTION,				/* Get Service description client Service Type */
	CLIENT_HEADDEVICE_DESCRIPTION,				/* Get Head Device description client Service Type */
	CLIENT_HEADSERVICE_DESCRIPTION,				/* Get Head Service description client Service Type */
	CLIENT_HTTPPOST,									/* HTTP Post command client Service Type */
	CLIENT_STREAMING,									/* Streaming client Service Type */

	/* Description Server Service Types. */
	SERVER_GETDEVICE_DESCRIPTION,				/* Get Device description server Service Type */
	SERVER_GETSERVICE_DESCRIPTION,				/* Get Service description server Service Type */
	SERVER_HEADDEVICE_DESCRIPTION,				/* Get Head Device description server Service Type */
	SERVER_HEADSERVICE_DESCRIPTION,			/* Get Head Service description server Service Type */
	SERVER_HTTPPOST,									/* HTTP Post command server Service Type */
	SERVER_STREAMING,								/* Streaming server Service Type */


	/* Eventing Related Service Types. */
	EVENT_SERVICE = 300,								/* Event Service Type */

	/* Event Client Service Types. */
	CLIENT_EVENT_SUBSCRIBE,						/* Subscribe Event client Service Type */
	CLIENT_EVENT_UNSUBSCRIBE,						/* Unsubscribe Event client Service Type */
	CLIENT_EVENT_NOTIFY,								/* Notify Event client Service Type */

	/* Event Server Service Types. */
	SERVER_EVENT_SUBSCRIBE,						/* Subscribe Event server Service Type */
	SERVER_EVENT_UNSUBSCRIBE,						/* Unsubscribe Event server Service Type */
	SERVER_EVENT_NOTIFY,							/* Notify Event server Service Type */


	/* CMS Service Related Service Types. */
	CMS_SERVICE = 400,									/* CMS Service Type */

	/* CMS Service Client Service Types. */
	CLIENT_CMS_GETPROTOCOLINFO,					/* CMS Get Protocol Info action client Service Type */

	/* CMS Service Server Service Types. */
	SERVER_CMS_GETPROTOCOLINFO,				/* CMS Get Protocol Info action server Service Type */


	/* CDS Service Related Service Types. */
	CDS_SERVICE = 500,									/* CDS Service Type */

	/* CDS Service Client Service Types. */
	CDS_BROWSE,								/* CDS Browse action client Service Type */
	CDS_BROWSEROOT,						/* CDS Browse Root action client Service Type */
	CDS_BROWSE_ACTION,					/* CDS Browse Root action client Service Type */
	CDS_SEARCH,								/* CDS Search action client Service Type */
	CDS_SEARCH_ACTION,								/* CDS Search action client Service Type */
	CDS_GETOBJECTINFO,						/* CDS GetObjectInfo action client Service Type */
	CDS_GETPARENTID,						/* CDS GetParentId action client Service Type */
	CDS_GETCHILDCOUNT,					/* CDS GetChildCount action client Service Type */
	CDS_CREATOBJECT,						/* CDS Create Object Action client service type*/
	CDS_DESTROYOBJECT,					/* CDS Destoryobjectr Action client service type*/
	CDS_DELETERESOURCE,					/* CDS Delete resource Action client service type*/
	CDS_IMPORTRESOURCE,					/* CDS Import Resource Action client service type*/
	CDS_STOPTRANSFER,						/*CDS Stopping the Transfer of resource*/
	CDS_DOWNLOAD,							/* CDS Download Action ( Crate Object + import resource )  client service type*/
	CDS_STOPDOWNLOAD,					/* CDS Stop downloading the content*/
	CDS_GETTRANSFERPROGRESS,				/*To get the Transfer progress */
	CDS_COPY_TODMS,

	CDS_OBJECT_PHOTO_JPEG,
	CDS_OBJECT_PHOTO_BMP,
	CDS_OBJECT_PHOTO_PNG,
	CDS_OBJECT_AUDIO_MP3,
	CDS_OBJECT_AUDIO_WAV,
	CDS_OBJECT_VIDEO_AVI,
	CDS_OBJECT_VIDEO_MPEG,

	/* CDS Service Server Service Types. */
	SERVER_CDS_BROWSE,								/* CDS Browse action server Service Type */
	SERVER_CDS_BROWSEROOT,						/* CDS Browse Root action server Service Type */
	SERVER_CDS_SEARCH,								/* CDS Search action server Service Type */

	CDS_GETSORTCAPABILITIES,
	CDS_GETSEARCHCAPABILITIES,

	/* AVT Service Related Service Types. */
	AVT_SERVICE = 600,									/* AVT Service Type */

	/* AVT Service Client Service Types. */
	CLIENT_AVT_SETAVTURI,							/* AVT SetAVTransportURI action client Service Type */
	CLIENT_AVT_GETPOSITIONINFO,					/* AVT GetPositionInfo action client Service Type */
	CLIENT_AVT_STOP,									/* AVT Stop action client Service Type */
	CLIENT_AVT_PLAY,									/* AVT Play action client Service Type */
	CLIENT_AVT_PAUSE,									/* AVT Pause action client Service Type */
	CLIENT_AVT_RESUME,								/* AVT Resume action client Service Type */
	CLIENT_AVT_SEEK,									/* AVT Seek action client Service Type */
	CLIENT_AVT_GETPLAYCAPABLE,					/* AVT GetPlayCapable action client Service Type */
	CLIENT_AVT_GETPLAYSTATE,						/* AVT GetPlayState action client Service Type */
	CLIENT_AVT_GETRENDERERSTATE,

	/* Rendering Control Service Related Types. */
	RCS_SERVICE = 700,									/* RC Service Type */

	RCS_GET_MUTE,
	RCS_SET_MUTE,

	RCS_GET_VOLUME,
	RCS_SET_VOLUME,

	/* Device Related Service Type */
	DEVICE_SERVICE = 800,
	DEVICE_GETDETAILINFO,							/* Get detail device information Service Type */
	DEVICE_GETDEVICELIST,							/* Get DMS device information list Service Type */
	DEVICE_SELECTDMR,									/* Select DMR device information Service Type */
	DEVICE_GETPLAYCAPABILITY,
	RESCAN_NETWORK,
	GET_STATE_VAR,

	UNKNOWN_SERVICE_TYPE = -1					/* unknown Service Type */

}ServiceType;

#endif /* SERVICETYPE_H */

