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
* @file		SMPDMRHelper.h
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

#ifndef SMPDMRHELPER_H
#define SMPDMRHELPER_H


#include "SMPDataTypeUI.h"
#include "SMPAppInterface.h"  



#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** 
  *	@defgroup HelperFuct Helper Functions for DMR
  */

/**
*	Validates the correctness of the argList for a given actionName
*	@param actionName
*			[IN] action name
*	@param argList
*			[IN] argument list for the command
*	@return
*		returns TRUE if the command is valid else FALSE
*	@ingroup HelperFuct
* <p><b>Example:</b>	See the example for HSmpDMRGetCurrentURIMetaData()
*/ 
SMPBool  HSmpDMRValidateCommand (IN SMPChar *actionName, IN SMPRequest argList);

/**
*	This function releases the Memory held up by argList and action name parameters
*	@param argList
*			[IN] argument list that need to be freed
*	@return 
*			returns DERR_NO_ERROR if success else corresponding error code is returned
*	@ingroup HelperFuct
* <p><b>Example:</b>	See the example for HSmpDMRGetCurrentURIMetaData()
*/ 
SMP_ERROR_CODE  HSmpDMRReleaseResources (IN SMPRequest argList);

/**
*	This function gets the InstanceID from the argList
*	@param argList
*			[IN] argument list
*	@param InstanceID
*			[OUT] DMR instance id
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example:</b>	See the example for HSmpDMRGetCurrentURIMetaData()
*/
SMP_ERROR_CODE HSmpDMRGetInstanceID (IN SMPRequest argList, OUT SMPChar **InstanceID);

/**
*	This function gets the CurrentURI from the argList
*	@param argList
*				[IN] argument list
*	@param CurrentURI
*			[OUT] Current URI string
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example:</b>	See the example for HSmpDMRGetCurrentURIMetaData()
*
*/
SMP_ERROR_CODE HSmpDMRGetCurrentURI (IN SMPRequest argList, OUT SMPChar **CurrentURI);

/**
*	This function gets the CurrentURI MetaData from the argList
*	@param argList
*				[IN] argument list
*	@param CurrentURIMetaData
*			[OUT] Current URI meta data string
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
	{
		TCHAR* InstanceID = NULL; 
		TCHAR* CurrentURI = NULL; 
		TCHAR* CurrentURIMetaData = NULL; 
	
		if (TRUE == HSmpDMRValidateCommand(_T("SetAVTransportURI"), argList)) 
		{
			HSmpDMRGetInstanceID(argList, &InstanceID);
			HSmpDMRGetCurrentURI(argList, &CurrentURI);
			HSmpDMRGetCurrentURIMetaData(argList, &CurrentURIMetaData);
			
			nConnectionIdTest = nConnectionId;
			wcscpy_s(InstanceIDTest, InstanceID);
			
			if(SetAVTransportURIToPlayer(nConnectionId, &InstanceID, CurrentURI, CurrentURIMetaData) == FALSE)
			{
				SMPDMRResponseSetAVTransportURI(nConnectionId, nActionId, SMP_DMR_COMMANDVALIDATION_ERROR); 
				RenderStop(nConnectionId, nActionId, argList);
				//HSmpDMRReleaseResources(argList);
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
SMP_ERROR_CODE HSmpDMRGetCurrentURIMetaData (IN SMPRequest argList, OUT SMPChar **CurrentURIMetaData);

/**
*	This function gets the Speed from the argList
*	@param argList
*				[IN] argument list
*	@param Speed
*			[OUT] current playing speed
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
{
	TCHAR* InstanceID = NULL; 
	TCHAR* Speed = NULL;

	if (TRUE == HSmpDMRValidateCommand(_T("Play"), argList)) 
	{
		HSmpDMRGetInstanceID(argList, &InstanceID);
		HSmpDMRGetSpeed(argList, &Speed);

		nConnectionIdTest = nConnectionId;
		wcscpy_s(InstanceIDTest, InstanceID);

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
SMP_ERROR_CODE HSmpDMRGetSpeed (IN SMPRequest argList, OUT SMPChar **Speed);

/**
*	This function gets the Unit from the argList
*	@param argList
*				[IN] argument list
*	@param Unit
*			[OUT] Unit
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
{
	TCHAR* InstanceID = NULL;
	TCHAR* Unit = NULL;
	TCHAR* Target = NULL;

	if (TRUE == HSmpDMRValidateCommand(_T("Seek"), argList)) 
	{
		HSmpDMRGetInstanceID(argList, &InstanceID);
		HSmpDMRGetUnit(argList, &Unit);
		HSmpDMRGetTarget(argList, &Target);

		nConnectionIdTest = nConnectionId;
		wcscpy_s(InstanceIDTest, InstanceID);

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
SMP_ERROR_CODE HSmpDMRGetUnit (IN SMPRequest argList, OUT SMPChar **Unit);

/**
*	This function gets the Target from the argList
*	@param argList
*				[IN] argument list
*	@param Target
*			[OUT] target
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
{
	TCHAR* InstanceID = NULL;
	TCHAR* Unit = NULL;
	TCHAR* Target = NULL;

	if (TRUE == HSmpDMRValidateCommand(_T("Seek"), argList)) 
	{
		HSmpDMRGetInstanceID(argList, &InstanceID);
		HSmpDMRGetUnit(argList, &Unit);
		HSmpDMRGetTarget(argList, &Target);

		nConnectionIdTest = nConnectionId;
		wcscpy_s(InstanceIDTest, InstanceID);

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
* @endcode
*/
SMP_ERROR_CODE HSmpDMRGetTarget (IN SMPRequest argList, OUT SMPChar **Target);

/**
*	This function gets the NewPlayMode from the argList
*	@param argList
*				[IN] argument list
*	@param NewPlayMode
*			[OUT] new play mode of the DMR
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
{
	TCHAR* InstanceID = NULL; 
	TCHAR* NewPlayMode = NULL;

	if (TRUE == HSmpDMRValidateCommand(_T("SetPlayMode"), argList)) 
	{
		HSmpDMRGetInstanceID(argList, &InstanceID);
		HSmpDMRGetNewPlayMode(argList, &NewPlayMode);
		
		nConnectionIdTest = nConnectionId;
		wcscpy_s(InstanceIDTest, InstanceID);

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
SMP_ERROR_CODE HSmpDMRGetNewPlayMode (IN SMPRequest argList, OUT SMPChar **NewPlayMode);

/**
*	This function gets the PresetName from the argList
*	@param argList
*				[IN] argument list
*	@param PresetName
*			[OUT] preset name of the DMR
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
{
	TCHAR* InstanceID = NULL; 
	TCHAR* PresetName = NULL;

	if (TRUE == HSmpDMRValidateCommand(_T("SelectPreset"), argList)) 
	{
		HSmpDMRGetInstanceID(argList, &InstanceID);
		HSmpDMRGetPresetName(argList, &PresetName);

		nConnectionIdTest = nConnectionId;
		wcscpy_s(InstanceIDTest, InstanceID);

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
SMP_ERROR_CODE HSmpDMRGetPresetName (IN SMPRequest argList, OUT SMPChar **PresetName);

/**
*	This function gets the Channel from the argList
*	@param argList
*				[IN] argument list
*	@param Channel
*			[OUT] channel name of the DMR
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
{
	TCHAR* InstanceID = NULL; 
	TCHAR* Channel = NULL;
	TCHAR* CurrentMute = NULL;

	if (TRUE == HSmpDMRValidateCommand(_T("GetMute"), argList)) 
	{
		HSmpDMRGetInstanceID(argList, &InstanceID);
		HSmpDMRGetChannel(argList, &Channel);

		nConnectionIdTest = nConnectionId;
		wcscpy_s(InstanceIDTest, InstanceID);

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
SMP_ERROR_CODE HSmpDMRGetChannel (IN SMPRequest argList, OUT SMPChar **Channel);

/**
*	This function gets the Desired Mute from the argList
*	@param argList
*				[IN] argument list
*	@param DesiredMute
*			[OUT] desired mute of the DMR
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
{
	TCHAR* InstanceID = NULL; 
	TCHAR* Channel = NULL;
	TCHAR* DesiredMute = NULL;

	if (TRUE == HSmpDMRValidateCommand(_T("SetMute"), argList)) 
	{
		HSmpDMRGetInstanceID(argList, &InstanceID);
		HSmpDMRGetChannel(argList, &Channel);
		HSmpDMRGetDesiredMute(argList, &DesiredMute);

		nConnectionIdTest = nConnectionId;
		wcscpy_s(InstanceIDTest, InstanceID);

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
SMP_ERROR_CODE HSmpDMRGetDesiredMute (IN SMPRequest argList, OUT SMPChar **DesiredMute);

/**
*This function gets the Desired Volume from the argList
*	@param argList
*				[IN] argument list
*	@param DesiredVolume
*			[OUT] desired volume of the DMR
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
{
	TCHAR* InstanceID = NULL; 
	TCHAR* Channel = NULL;
	TCHAR* DesiredVolume = NULL;

	if (TRUE == HSmpDMRValidateCommand(_T("SetVolume"), argList)) 
	{
		HSmpDMRGetInstanceID(argList, &InstanceID);
		HSmpDMRGetChannel(argList, &Channel);
		HSmpDMRGetDesiredVolume(argList, &DesiredVolume);

		nConnectionIdTest = nConnectionId;
		wcscpy_s(InstanceIDTest, InstanceID);
		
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
SMP_ERROR_CODE HSmpDMRGetDesiredVolume (IN SMPRequest argList, OUT SMPChar **DesiredVolume);

/**
*	This function gets the ConnectionID from the argList
*	@param argList
*				[IN] argument list
*	@param ConnectionID
*			[OUT] connection id of the DMR
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code
{
	TCHAR* ConnectionID = NULL; 
	if (TRUE == HSmpDMRValidateCommand(_T("GetCurrentConnectionInfo"), argList)) 
	{
		HSmpDMRGetConnectionID(argList, &ConnectionID);
		Rendererprintf(_T("ConnectionID is %s"), ConnectionID);
	}
	HSmpDMRReleaseResources(argList);
}
* @endcode
*/
SMP_ERROR_CODE HSmpDMRGetConnectionID (IN SMPRequest argList, OUT SMPChar **ConnectionID);

/**
*	This function gets the  Value of ActionName from the argList
*	@param argList
*				[IN] argument list
*	@param ActionName
*			[OUT] value of action name of the DMR
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code

* @endcode
*/
SMP_ERROR_CODE HSmpDMRGetValueOfActionName(IN SMPRequest argList, OUT SMPChar **  ActionName);

/**
*	This function extracts the parameter ExceptionName from the Exception Info.
*	@param exceptionInfo
*				[IN] SMP exception information
*	@param exceptionName
*			[OUT] exception name
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code

* @endcode
*/
SMP_ERROR_CODE  HSmpDMRGetValueOfExceptionName (IN SMPExceptionInfo exceptionInfo, OUT SMPChar **exceptionName);

/**
*	This function creates the state variable container for the DMR
*	@param pStateContainer
*			[OUT] state variable container for the DMR
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code

* @endcode
*/
SMP_ERROR_CODE	HSmpDMRCreateStateVarContainer ( OUT SMPStateVarContainer* pStateContainer);

/**
*	This function sets the value of AVTS state variable
*	@param pStateVarible
*				[IN] state variable for whcih the value has to be set
*	@param pStateVariableValue
*				[IN] state variable value
*	@param pStateContainer
*			[OUT] AVTS state variable container
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code

* @endcode
*/
SMP_ERROR_CODE	HSmpDMRSetValueOfAVTSStateVariable ( OUT SMPStateVarContainer* pStateContainer, IN SMPChar* pStateVarible, IN SMPChar* pStateVariableValue );

/**
*	This function sets the value of RCS state variable
*	@param pStateVarible
*				[IN] state variable for whcih the value has to be set
*	@param pStateVariableValue
*				[IN] state variable value
*	@param pStateContainer
*			[OUT] RCS state variable container
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code

* @endcode
*/
SMP_ERROR_CODE	HSmpDMRSetValueOfRCSStateVariable ( OUT SMPStateVarContainer* pStateContainer, IN SMPChar* pStateVarible, IN SMPChar* pStateVariableValue );

/**
*	This function sets the value of CMS state variable
*	@param pStateVarible
*				[IN] state variable for whcih the value has to be set
*	@param pStateVariableValue
*				[IN] state variable value
*	@param pStateContainer
*			[OUT] CMS state variable container
*	@return
*			if success DERR_NO_ERROR else corresponding erorrcode
*	@ingroup HelperFuct
* <p><b>Example: </b></p>
* @code

* @endcode
*/
SMP_ERROR_CODE	HSmpDMRSetValueOfCMSStateVariable ( OUT SMPStateVarContainer* pStateContainer, IN SMPChar* pStateVarible, IN SMPChar* pStateVariableValue );

#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif // SMPDMRHELPER_H

