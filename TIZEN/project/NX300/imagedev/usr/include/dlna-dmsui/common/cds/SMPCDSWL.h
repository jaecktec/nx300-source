/*
* Samsung UPnP Framework ver 1.1 developed by TNR&D, Multimedia Lab
* =========================================================
* Copyright
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information").  You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung.
*/

/**
* @file	SMPCDSWL.h
* @brief	
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/



#ifndef SMPCDSWL_H 
#define SMPCDSWL_H 


#include "ContentsEnumeratorArgument.h"
#include "ContainerPublicInfo.h"
#include "CDSTreeManager.h"
#include "DMSCDSList.h"

class DMSAppString;


typedef enum
{
 SMP_CDSWL_RES_CREATECONTAINER,
 SMP_CDSWL_RES_CREATECONTENT,
 SMP_CDSWL_RES_DELETECONTENT,
 SMP_CDSWL_RES_UPDATECONTENT,
 SMP_CDSWL_RES_GETCONTAINERINFO,
 SMP_CDSWL_RES_GETCONTENTMIMETYPE,
 SMP_CDSWL_RES_GETCONTENTS,
 SMP_CDSWL_RES_GETFIRSTCONTAINERINFO,
 SMP_CDSWL_RES_GETNEXTCONTAINERINFO,
 SMP_CDSWL_RES_GETCONTAINERTOTALMATCHES,
 SMP_CDSWL_RES_RESERVECONTENTID,
 SMP_CDSWL_RES_CHECKCONTENTFORUPLOAD,
 SMP_CDSWL_RES_GETCONTENT,
 SMP_CDSWL_RES_STOPTRANSFERRESOURCE,
 SMP_CDSWL_RES_GETTRANSFERPROGRESS
 
}SMPCDSWL_RES_TYPE;


typedef enum
{
 SMPCDSWL_RES_RESULT_SUCCESS = 0,
 SMPCDSWL_RES_RESULT_FAILED = 1,
 
}SMPCDSWL_RES_RESULT;

//sg added for transfer status
typedef enum
{
	SMPCDSWL_IN_PROGRESS = 0,
	SMPCDSWL_STOPPED=1,
	SMPCDSWL_ERROR=2,
	SMPCDSWL_COMPLETED=3,
}SMPCDSWL_FILETRANSFER_STATUS ;


enum
{
	CE_DEFAULT_RETURN_COUNT = 20,
};

enum 
{
	CE_CATEGORY_ALL = 0,
	CE_CATEGORY_IMAGE,
	CE_CATEGORY_MUSIC,
	CE_CATEGORY_MOVIE,
	CE_CATEGORY_MUSICMOVIE,
	CE_CATEGORY_END
};

enum
{
	CE_ENTRY_FILE = 0,
	CE_ENTRY_FOLDER,
	CE_ENTRY_FILE_AND_FOLDER,
	CE_ENTRY_FILES_INCLUDING_IN_SUBFOLDER,
	CE_ENTRY_END
};

enum
{
	DLNA_AV_CODEC_NONE						= 0x00000000,
	DLNA_AV_CODEC_AUDIO_REAL				= 0x00000001,
	DLNA_AV_CODEC_AUDIO_AMR					= 0x00000002,		// AMR 
	DLNA_AV_CODEC_AUDIO_G723_1				= 0x00000004,		// G723.1
	DLNA_AV_CODEC_AUDIO_MP3					= 0x00000008,		// MP3
	DLNA_AV_CODEC_AUDIO_AAC					= 0x00000010,		// AAC
	DLNA_AV_CODEC_AUDIO_MIDI				= 0x00000020,		// MIDI
	DLNA_AV_CODEC_AUDIO_MMF					= 0x00000040,		// MMF
	DLNA_AV_CODEC_AUDIO_MMF_PHRASE_L1		= 0x00000080,		// YAMAHA Phrase L1	
	DLNA_AV_CODEC_AUDIO_ADPCM				= 0x00000100,		// ADPCM
	DLNA_AV_CODEC_AUDIO_WAVE				= 0x00000200,		// WAVE		
	DLNA_AV_CODEC_AUDIO_IMELODY				= 0x00000400,		// IMELODY
	DLNA_AV_CODEC_AUDIO_DTMF_TONE			= 0x00000800,		// DTMF
	DLNA_AV_CODEC_AUDIO_DTMF_TONE_ID		= 0x00001000,
	DLNA_AV_CODEC_AUDIO_DTMF_TONE_FREQ		= 0x00002000,
	DLNA_AV_CODEC_AUDIO_DTMF_SOUND_ID		= 0x00004000,
	DLNA_AV_CODEC_AUDIO_DTMF_TONE_FLEX		= 0x00008000	,		// DTMF
	DLNA_AV_CODEC_AUDIO_MPEG4				= 0x00010000,		// MPEG4 audio
	DLNA_AV_CODEC_AUDIO_SPM					= 0x00020000,		// SPM(SP-MIDI)
	DLNA_AV_CODEC_AUDIO_PCM					= 0x00040000,
	DLNA_AV_CODEC_AUDIO_XMF					= 0x00080000,    		// XMF
	DLNA_AV_CODEC_AUDIO_WMA					= 0x00100000,		//jaehee			
	DLNA_AV_CODEC_VIDEO_H263				= 0x00400000,		// H.26L
	DLNA_AV_CODEC_VIDEO_WMV					= 0x00800000,		//for wmv
	DLNA_AV_CODEC_VIDEO_MPEG4				= 0x02000000,		// MPEG4 video
	DLNA_AV_CODEC_VIDEO_AVI					= 0x04000000,		// MPEG4 video
	DLNA_AV_CODEC_VIDEO_MPEG1				= 0x08000000,		// MPEG4 video
	DLNA_AV_CODEC_VIDEO_REAL				= 0x10000000,
	DLNA_AV_CODEC_VIDEO_PVX					= 0x20000000,            // for Fast Track .PVX type 2005.03.15
	DLNA_AV_CODEC_VIDEO_DVB					= 0x40000000,		// for DVB-H Player (HB,kwon 2005.11.30)
	DLNA_AV_CODEC_VIDEO_H264				= 0x80000000,		// MPEG4 video

	DLNA_AV_IMAGE_JPEG				= 0x8000008,
	DLNA_AV_IMAGE_BMP,
	DLNA_AV_IMAGE_GIF,
	DLNA_AV_IMAGE_PNG,

	DLNA_AV_CODEC_AUDIO_AAC_ADTS,
	DLNA_AV_CODEC_AUDIO_OGG
};



typedef SMPVoid (*SMPCDSWLCallback)(SMPInt ActionInfoID, SMPCDSWL_RES_TYPE cmd, SMPCDSWL_RES_RESULT err, SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);



/**
*    SMPCEInitializeWrapper
*
* Initialize ContentsEnumerator wrapper
*
* @return		None
* @see
* @remark	None
*
*/
SMPVoid SMPCEInitializeWrapper();



/**
*    SMPCETerminateWrapper
*
* Terminate ContentsEnumerator wrapper
*
* @return	None
* @see
* @remark	None
*
*/
SMPVoid SMPCETerminateWrapper();



/**
*    SMPCERegisterResponseCallback
*
* .
*
* @param	  [in] Callback of UPnPCDSImplManager class
* @return	  SMPVoid
* @see
* @remark	  This callback is used for communication between PAL and CORE functional classes
*
*/	
SMPVoid SMPCERegisterResponseCallback(IN SMPCDSWLCallback callback);



/**
*    SMPCEDeregisterResponseCallback
*
* .
*
* @param	None
* @return	SMPVoid
* @see
* @remark	De-register the above registered callback
*
*/
SMPVoid SMPCEDeregisterResponseCallback();



/**
*    Return total matches value
*
* @param	[in] Container ID
* @param	[in] Action ID - Unused for now because we are doing a direct return here. In case we make this call indirect return, we might use this param.
* @return	SMPInt, result
* @see
* @remark	We are using the ContainerID to only get the CE instance, We are not using the ContainerID for the db call since parent container is not in the db schema .
*			We might use this container ID in case we change the schema.
*
*/
SMPInt SMPCEGetContainerTotalMatches(DMSAppString* ContainerID, SMPUint ActionID);



/**
*    Return MIME TYPE of specific file.
*
* @param    [in] char *fullPathName, file's full path.
* @return	char*, return MIMETYPE (DO NOT FREE THIS!!!)
* @see
* @remark	None
*
*/
const DMSAppString* SMPCEGetContentMIMEType(DMSAppString *fullPathName);



/**
*    Used to implement CreateObject
*
* @param	[in] SMPUint ActionID - Used for indirect return
* @param	[in] DMSAppString* pContainerID - The container inside which we have to create content
* @param	[in] ContentsEnumeratorArgument* pCEA - Contains more information about the content(item) to be created
* @return	SMPVoid - Indirect return through the registered callback
* @see
* @remark	This calls a database function to reserve a new row for the content to be created. Only the known fields are filled, the others are filled when the content is registered.
*			It also returns the content ID of the content to be created thru an indirect return, i.e, through the registered callback.
*
*/
SMPVoid SMPCECreateContent(SMPUint nActionID,DMSAppString* pContainerID, ContentsEnumeratorArgument* pCEA);



/**
* 	 This function registers the content fully into the db once the ccontent transfer is complete. 
*
* @param	[in] SMPUint ActionID - Used for indirect return
* @param	[in] DMSAppString* pContentURI - This is unique and hence used to identify the content to be registered
* @param	[in] DMSAppString* pContentPath - This is the path where the data physically exists..
* @return	SMPVoid - Indirect return through the registered callback
* @see
* @remark	Once the content is transferred, this function is called to register the new content to the db. We may have to use a filescanner, though not used currently.
*			During create object, the content is only temporarily added. Once the content transfer is done, the db is updated with all metadata info about the transferred item.
* 			Though currently filescanner is not being used, we'll be using it soon.
*
*/
DMSAppString* SMPCERegisterUploadedContent (SMPUint nActionID, DMSAppString* pContentURI, DMSAppString* pContentPath);



/**
* 	 Interface to obtain Container Info from mpContainerList of CDSTreeManager
*
* @param	[in] SMPUint ActionID - Unused since we are ddoing a direct return here. Maybe used in the future.
* @return	ContainerPublicInfo* - Container Info about the first Container in the list.
* @see
* @remark	Gets Information that can be shared with CORE only. It is direct return for now.
*
*/
ContainerPublicInfo* SMPCEGetFirstContainer (SMPUint nActionID);



/**
* 	  Interface to obtain Container Info from mpContainerList of CDSTreeManager
*
* @param	[in] SMPUint ActionID - Unused since we are ddoing a direct return here. Maybe used in the future.
* @param	[in] DMSAppString* pContainerID - Container ID whose next we have to fetch from the list.
* @return	ContainerPublicInfo* - Container Info about the first Container in the list.
* @see
* @remark	Gets Information that can be shared with CORE only. It is direct return for now.
*
*/
ContainerPublicInfo* SMPCEGetNextContainer(SMPUint nActionID,DMSAppString* pContainerID);



/**
* 	  Interface to obtain Container Info from mpContainerList of CDSTreeManager
*
* @param	[in] SMPUint ActionID - Unused since we are ddoing a direct return here. Maybe used in the future.
* @param	[in] DMSAppString* pContainerID - Container ID whose info we have to fetch from the list.
* @return	ContainerPublicInfo* - Container Info about the first Container in the list.
* @see
* @remark	Gets Information that can be shared with CORE only. It is direct return for now.
*
*/

ContainerPublicInfo* SMPCEGetContainerInfo(SMPUint nActionID, DMSAppString* pContainerID);



/**
* 	 The function that is called by PAL to communicate with CORE.
*
* @param	[in] SMPUint nActionID - The ID used to identify the functional class. 
* @param	[in] SMPCDSWL_RES_TYPE eResponseType - This is used to denote the request for which the response is being sent.
* @param	[in] SMPCDSWL_RES_RESULT eResult - Used to signify the result of the request : SUCCESS/FAILURE
* @param	[in] SMPInt nIntValue - Response Value
* @param	[in] DMSAppString* pStringValue - Response String
* @param	[in] DMSCDSList* pList - Response list
* @return	None 
* @see
* @remark	This function will just call the registered callback. All or some of the last three parameteres are filled in by PAL based on the request. The same is passed onto CORE.
*
*/
SMPVoid NotifyCDSWLResponse(SMPUint nActionID,SMPCDSWL_RES_TYPE eResponseType,SMPCDSWL_RES_RESULT eResult,SMPInt nIntValue,DMSAppString* pStringValue,DMSCDSList* pList);



/**
* 	 This function registers a container event listener. In case a container changes, we would get a message frmo the env.
*
* @param	[in] ContainerEventListener* pCEL
* @return	TRUE/FALSE
* @see
* @remark	Not implemented fully. Currently we are only adding the EventListener instance into the list. 
*
*/
SMPBool SMPCERegisterContainerEventListener ( ContainerEventListener* pCEL ) ;



/**
* 	 This function de-registers a container event listener.
*
* @param	[in] SMPUint identifier - Identifier that was set while registering
* @return	TRUE/FALSE
* @see
* @remark	Not implemented fully. Currently we are only removing the EventListener instance into the list. 
*
*/
SMPBool SMPCEDeregisterContainerEventListener ( SMPUint identifier ) ;



/**
* 	 This function is called when ImportResource action is invoked to heck if the content is temporarily created using CreateObject
*
* @param	[in] SMPUint nActionID - The ID used to identify the functional class during indirect return or the ID of the class from which the request initiated.
* @param	[in] DMSAppString* pURL - This should be the ImportURI sent as a response to CreateObject which will also be stored in TempContentsManager
* @return	None - Indirect return
* @see
* @remark	Before invoking ImportResource, CreateObject should be called. This will check if that is the case.
*
*/
SMPVoid SMPCECheckContentForUpload(SMPUint nActionID,DMSAppString* pURL);

/**
* 	 This function is invoked when the CDS gets an ExportResource action to check whether the content to be exported exists in the CDS.
*
* @param	[in] SMPUint nActionID - The ID used to identify the functional class during indirect return or the ID of the class from which the request initiated.
* @param	[in] DMSAppString* pContentURI - The URI of the content 
* @return	None - Indirect return
* @see
* @remark	Only if the content is found in the db, we will continue with the ExportResource action.
*
*/
SMPVoid SMPCECheckContentExistence(SMPUint nActionID,DMSAppString* pContentURI);

/**
* 	 This function is invoked when the CDS gets an ExportResource action to check whether the content to be exported exists in the CDS.
*
* @param	[in] SMPUint nActionID - The ID used to identify the functional class during indirect return or the ID of the class from which the request initiated.
* @param	[in] DMSAppString* pContainerID - Container where the requested content is present
* @param	[in] DMSAppString* pContentID - ID of the requested content 
* @param	[in] SMPBool bIncludeMetadata - Whether metadata is needed. - Unused for now.
* @return	None - Indirect return
* @see
* @remark	Only if the content is found in the db, we will continue with the ExportResource action.
*
*/
SMPVoid SMPCEGetContent(SMPUint nActionID,DMSAppString* pContainerID,DMSAppString* pContentID,SMPBool bIncludeMetadata);



/**
* 	 
*
* @param	[in] SMPUint nActionID - The ID used to identify the functional class during indirect return or the ID of the class from which the request initiated.
* @param	[in] DMSAppString* pContainerID - Container which contains the item to be deleted
* @param	[in] DMSAppString* pContentID - Content to be deleted..
* @return	None - Indirect return
* @see
* @remark	When DestroyObject is invoked or file transfer fails, this API is invoked.
*
*/
SMPVoid SMPCEDestroyContent(SMPUint nActionID,DMSAppString* pContainerID,DMSAppString* pContentID);



/**
*    Get first content from Content storage 
*
* @param	  [in] SMPInt ActionInfoID - The ID used to identify the functional class during indirect return or the ID of the class from which the request initiated.
* @param	  [in] DMSAppString* pContainerID - Unused for now. Parent Container from where to pick contents.
* @param        [in] SMPInt startIndex, Starting index of first content
* @param        [in] SMPInt count, contents count
* @param        [in] SMPBool bIncludeMetadata, If flag is false, return minimum informations
* @return		SMPVoid - Indirect return
* @see
* @remark	None
*
*/
SMPVoid SMPCEGetContents(SMPUint nActionID,DMSAppString* pContainerID,SMPUint nStartIdx,SMPUint nCount,SMPBool bIncludeMetadata);



/**
* 	 Set TransferID for every new ImportResource
*
* @param	[in] DMSAppString* pContentURL - ImportURI which is unique for each content.
* @param	[in] SMPUint nTransferID - Uniquely created TransferID for this ImportResource.
* @return	SMPVoid
* @see
* @remark	Sets this Transfer ID to the TEMPORARY_CONTENT_INFO list in TemporaryContentsManager for further usage.
*
*/
SMPVoid SMPCESetCreatedContentTransferID(DMSAppString* pContentURL,SMPUint nTransferID);



/**
* 	 This is called when CreateObject is invoked to create a container
*
* @param	[in] SMPInt ActionInfoID - The ID used to identify the functional class during indirect return or the ID of the class from which the request initiated.
* @param	[in] DMSAppString* pContainerID - ID of the Container to be created.
* @param	[in] DMSAppString* pUPnPClass - UPnPClass usually object.container
* @param	[in] DMSAppString* mDCTitle - Title of the container
* @return	SMPVoid
* @see
* @remark	Logically creates a container and puts it into mpContainerList of CDSTreeManager.
*
*/
SMPVoid SMPCECreateContainer(SMPUint nActionID,DMSAppString* pContainerID, DMSAppString* pUPnPClass, DMSAppString* mDCTitle);


/**
* This API is used to set the Default container values to the DMS.
* This will modify the "DefaultContainer" field of UPnPConfig.xml confguration file.
* The user can enable/disable, audio, video, image containers from the UI.
* These new setting will apply the next DMS browse action.
*
* @return	None
*
* @param [in] nValue : non zero value if some  container are enabled. 0 if no container is enabled.
*					LSB 3 bits are used, LSB 1 -for image, LSB 2 -for audio, LSB-3 for Video
* @remark
* @see SMPInitializeSMP
* @ingroup SMPStartUpUI
*
*/
SMPVoid SMPCESetDefaultContainer(SMPInt nValue) ;



/**
* This API is used to get basic information of the DMS for X_GetFeatureList action.	
*
* @return	DMSAppString*, basic view information
*	<?xml version="1.0" encoding="UTF-8"?>
*	<Features xmlns="urn:schemas-upnp-org:av:avs" 
*		xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" 
*		xsi:schemaLocation="urn:schemas-upnp-org:av:avs http://www.upnp.org/schemas/av/avs.xsd">
*		<Feature name="samsung.com_BASICVIEW" version="1">
*			<container id="11232" type="object.item.imageItem"/>
*			<container id="24123" type="object.item.audioItem"/>
*			<container id="32342" type="object.item.videoItem"/>
*		</Feature>
*	</Features>
*	
* @remark
* @see SMPInitializeSMP
* @ingroup SMPStartUpUI
*
*/
DMSAppString* SMPCEGetBasicViewInfomationMA();
#endif

