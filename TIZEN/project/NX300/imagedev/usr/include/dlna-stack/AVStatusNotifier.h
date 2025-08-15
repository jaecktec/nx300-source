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
  * @file		AVStatusNotifier.h
  * @author	Balasubramaniyan R
  * @version	$1.0$
  */

#ifndef _AVSTATUSNOTIFIER_H_
#define _AVSTATUSNOTIFIER_H_

#include "SMPType.h"
#include "SMPString.h"

typedef enum eAVNotifyEvent
{
	AVEVENT_NONE = 0,
	AVEVENT_CDS_PARENTID,
	AVEVENT_CDS_CHILDCOUNT,
	AVEVENT_CDS_BROWSE,
	AVEVENT_CDS_BROWSE_ACTION,
	AVEVENT_CDS_OBJECTINFO,
	AVEVENT_CDS_DEVICEINFO,
	AVEVENT_CDS_GETSORTCAPABILITIES,
	AVEVENT_CDS_GETSEARCHCAPABILITIES,
	AVEVENT_CDS_CREATE_OBJECT,
	AVEVENT_CDS_DESTROY_OBJECT,
	AVEVENT_CDS_DELETE_RESOURCE,	
	AVEVENT_CDS_IMPORTRESOURCE,
	AVEVENT_CDS_STOPTRANSFER,
	
	AVEVENT_CDS_DOWNLOAD,
	AVEVENT_CDS_COPY,
	AVEVENT_CDS_STOP_DOWNLOAD,
	AVEVENT_CDS_GET_TRANSFERPROGRESS,

	AVEVENT_CDS_CREATE_OBJECT_ACTION,
	AVEVENT_CDS_IMPORTRESOURCE_ACTION,
	
	AVEVENT_AVTS_SETAVTURI, //praveen : added
	AVEVENT_AVTS_PLAY,
	AVEVENT_AVTS_PAUSE,
	AVEVENT_AVTS_STOP,
	AVEVENT_AVTS_RESUME,
	AVEVENT_AVTS_SEEK,
	AVEVENT_AVTS_GETPOSITION,
	AVEVENT_AVTS_GETSTATE,
	AVEVENT_CMS_PROTOCOL_INFO,
	AVEVENT_RCS_GETMUTE,
	AVEVENT_RCS_SETMUTE,
	AVEVENT_RCS_GETVOLUME,
	AVEVENT_RCS_SETVOLUME,
	AVEVENT_NOTIFY_VOLUME_CHANGED,
	AVEVENT_NOTIFY_MUTE_CHANGED,
	AVEVENT_NOTIFY_DMR_STOPPED,
	AVEVENT_NOTIFY_DMR_PLAYING,
	AVEVENT_NOTIFY_DMR_PAUSED,
	AVEVENT_NOTIFY_DMR_TRANSITIONING,
	AVEVENT_NOTIFY_DMR_SETAVTURI,

	// General Service Events.
	AVEVENT_SERVICE_START = 900,
	AVEVENT_SERVICE_STOP = 901,
	AVEVENT_SERVICE_DONE = 903,
	AVEVENT_SERVICE_FAILED = 907

}AVNotifyEvent;

/**
* @brief This class is used to send information from service
*/
class AVSvcNotifyInfo
{
public:

	AVSvcNotifyInfo(SMPInt arg1, SMPAny* arg2)
	{
		param1 = arg1;
		param2 = arg2;
	}

	~AVSvcNotifyInfo ( SMPVoid )
	{
		param1 = 0;
		param2 = NULL;
	}

	/**
	* @brief This will be used to send any integer parameter
	*/
	SMPInt param1;

	/**
	* @brief This will be used to send a reference to any data type.
	*/
	SMPAny* param2;
};


/**
  * @brief	 This class serves as an interface for services to send information to service manager
  *
  * @par Functions:
  * @par Interface:
  * @par Sequence:
  * @par Example
  * @code
  * @endcode
  * @see
  * @author Balasubramaniyan R
  */
class AVStatusNotifier
{
public :
	/**
	 * @brief
	 */
	virtual SMPVoid NotifyServiceStatus(AVNotifyEvent event, SMPUint serviceId, AVSvcNotifyInfo* pNotifyInfo) = 0;

};


#endif

