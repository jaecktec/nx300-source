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
 * @file	StateVariable.h
 * @brief	Manage the information related to a state variable
 * @author   Balasubramaniyan R
 * @version $1.0$
 */

/**
* 	   Author				ChangeDescription
*	Ashok				Added Functions for moderate event variable.These functions are checked in NotifyClient file.
*  
*  
*  
*/


#ifndef StateVariable_H
#define StateVariable_H


#include "SMPList.h"
#include "BasicPAL.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



/**
  * @brief	 This class manages the information related to a UPnP state variable. This splits the information
  *		regarding a state variable and store them.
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
// edward 2012.08.13 code fix for porting from D3 to linux
//class StateVariable : private SMPUncopyable
class StateVariable
{
////    Constructors and destructors    ////
public :

	/**
	 * @brief	This is the constructor for StateVariable Class
	 * @param   [in] None
	 * @return	None
	 * @see		None
	 * @remark	None
	 * @ingroup	StateVariable	
	 *
	 */
	StateVariable();

	/**
	 * @brief 	This is the destructor for StateVariable Class
	 * @param   [in] None
	 * @return	None
	 * @see		None
	 * @remark	None
	 * @ingroup	StateVariable		 
	 *
	 */
	~StateVariable();

	/**
	 * @brief	This returns the Allowed Value Max Range
	 * @param   SMPVoid
	 * @return	Allowed Max Range
	 * @see		SetAllowedValueMaxRange
	 * @remark	None
	 * @ingroup	StateVariable		 
	 *
	 */
	SMPInt GetAllowedValueMaxRange( SMPVoid ) const;

	/**
	 * @brief 	This function sets the Allowed Value Max Range
	 * @param   [in] allowedValueMaxRange
	 * @return	SMPVoid
	 * @see		GetallowedValueMaxRange
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetAllowedValueMaxRange(SMPInt allowedValueMaxRange);

	/**
	 * @brief 	This returns the Allowed Value Min Range
	 * @param   SMPVoid
	 * @return	int
	 * @see		SetAllowedValueMinRange
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPInt GetAllowedValueMinRange( SMPVoid ) const;

	/**
	 * @brief	This function sets the Allowed Value Min Range
	 * @param   [in] allowedValueMinRange
	 * @return	SMPVoid
	 * @see		GetAllowedValueMinRange
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetAllowedValueMinRange(SMPInt allowedValueMinRange);

	/**
	 * @brief	This returns the Allowed Value Step Range
	 * @param   SMPVoid
	 * @return	Allowed step range
	 * @see		SetAllowedValueStepRange
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPInt GetAllowedValueStepRange( SMPVoid ) const;

	/**
	 * @brief	This function sets the Allowed Value Step Range
	 * @param   [in] allowedValueStepRange
	 * @return	SMPVoid
	 * @see		GetAllowedValueStepRange
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetAllowedValueStepRange(SMPInt allowedValueStepRange);

	/**
	 * @brief	This returns the data type of the state variable
	 * @param   SMPVoid
	 * @return	SMPString- NULL on failure
	 * @see		SetDataType
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPString* GetDataType( SMPVoid ) const;

	/**
	 * @brief	This function sets the data type of the state variable
	 * @param   [in] dataType
	 * @return	SMPVoid
	 * @see		GetDataType
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetDataType(SMPString* dataType);

	/**
	 * @brief	This returns the variable name
	 * @param   SMPVoid
	 * @return	SMPString - NULL on failure
	 * @see		SetVarName
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPString* GetVarName( SMPVoid ) const;

	/**
	 * @brief	This function sets the variable name
	 * @param   [in] pszVarName
	 * @return	SMPVoid
	 * @see		GetVarName
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetVarName(SMPString* pszVarName);

	/**
	 * @brief	returns the variable value
	 * @param   [in] None
	 * @return	char* - NULL on failure
	 * @see		SetVarValue
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPString* GetVarValue( SMPVoid ) const;

	/**
	 * @brief	This function sets the variable value
	 * @param   [in] pVarValue
	 * @return	SMPVoid
	 * @see		GetVarValue
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetVarValue(SMPString* pVarValue);

	/**
	 * @brief	This returns whether a particula state variable is eventable or not
	 * @param   SMPVoid
	 * @return	SMPBool
	 * @see		setEvent
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPBool IsEventable( SMPVoid );

	/**
	 * @brief	This function sets the eventing state of the variable
	 * @param   [in] isEvent
	 * @return	SMPVoid
	 * @see		IsEventable
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid setEvent(SMPBool isEvent);

	/**
	 * @brief	This function returns the allowed value list.
	 * @param   SMPVoid
	 * @return	SMPList*
	 * @see		None
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPList* GetAllowedValueList( SMPVoid ) const;

	/**
	 * @brief	This functions adds an allowed value info into this state variable
	 * @param   [in] pszAllowedValue -
	 * @return	SMPVoid
	 * @see		RemoveAllowedValue
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid AddAllowedValue(SMPString* pszAllowedValue);

	/**
	 * @brief	This functions removes an allowed value instance.
	 * @param   [in] pszAllowedValue -the allowed value instance
	 * @return	SMPVoid
	 * @see		AddAllowedValue
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid RemoveAllowedValue(SMPString* pszAllowedValue);

	/**
	 * @brief	This deletes all the allowed value instances
	 * @param   SMPVoid
	 * @return	int
	 * @see		None
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPInt RemoveAllowedValueList( SMPVoid );

	/**
	 * @brief	This returns the moderated Interval 
	 * @param   [in] None
	 * @return	SMPInt- SMPERROR on failure
	 * @see		SetModeratedInterval
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	 SMPInt GetModeratedInterval( SMPVoid );

	/**
	 * @brief	This function sets the interval of the moderate event
	 * @param   [in] interval
	 * @return	SMPVoid
	 * @see		GetModeratedInterval()
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	 SMPVoid SetModeratedInterval(SMPInt interval);

	/**
	 * @brief	This function sets the variable is moderated
	 * @param   [in] SMPBool isModerated TRUE or FALSE.
	 * @return	SMPVoid
	 * @see		isModerated()
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetModerated(SMPBool isModerated);

	/**
	 * @brief	This function return the moderated status of the variable
	 * @param  	SMPVoid
	 * @return	SMPBool isModerated TRUE or FALSE.
	 * @see		SetModerated()
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPBool IsModerated( SMPVoid );

	/**
	 * @brief	This function return the lastEventTime, when this state variable evented.
	 * @param   SMPVoid  
	 * @return	SMPTimeSec
	 * @see		SetLastEventTime()
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPTimeSec GetLastEventTime( SMPVoid );

	/**
	 * @brief	This function set the lastEventTime, when this state variable evented.
	 * @param   [in] SMPTimeSec time of event
	 * @return	SMPTimeSec
	 * @see		SetLastEventTime()
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetLastEventTime(SMPTimeSec lastTime);

	/**
	 * @brief	This function return the lastEventTime, when this state variable evented.
	 * @param   SMPVoid  
	 * @return	SMPTimeSec
	 * @see		SetLastEventTime()
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPBool IsModified( SMPVoid );

	/**
	 * @brief	This function set the lastEventTime, when this state variable evented.
	 * @param   [in] SMPTimeSec time of event
	 * @return	SMPTimeSec
	 * @see		SetLastEventTime()
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetModify(SMPBool bStart);

	/**
	 * @brief	This function return the lastEventTime, when this state variable evented.
	 * @param   SMPVoid  
	 * @return	SMPTimeSec
	 * @see		SetLastEventTime()
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPBool IsIntialEvent( SMPVoid );

	/**
	 * @brief	This function set the lastEventTime, when this state variable evented.
	 * @param   [in] SMPTimeSec time of event
	 * @return	SMPTimeSec
	 * @see		SetLastEventTime()
	 * @remark	None
	 * @ingroup	StateVariable	 
	 *
	 */
	SMPVoid SetIntialEvent(SMPBool bFlag);
	


////    Attributes    ////
private:

	/**
	* @brief 	Enumerates legal string values.Prohibited for data types other than string.
	*/
	SMPList* mpAllowedValueList;

	/**
	* @brief Defines bounds for legal numeric values.Defined only for numeric data types.Inclusive upper bound.Enumerates legal string values.Prohibited for data types other than string.
	*/
	SMPInt mAllowedValueMaxRange;

	/**
	* @brief Defines bounds for legal numeric values.Defined only for numeric data types.Inclusive lower bound.
	*/
	SMPInt mAllowedValueMinRange;

	/**
	* @brief Defines bounds for legal numeric values.Defined only for numeric data types.Size of an increment operation
	*/
	SMPInt mAllowedValueStepRange;

	/**
	* @brief
	*/
	SMPString* mDataType;

	/**
	* @brief
	*/
	SMPString* mpszVarName;

	/**
	* @brief
	*/
	SMPString* mpszValue;

	/**
	* @brief
	*/
	SMPBool mEventable;

	/**
	* @brief
	*/
	SMPBool mModerated;

	/**
	* @brief
	*/
	SMPUint mModInterval; 

	/**
	* @brief
	*/
	SMPTimeSec mLastEventTime; 

	/**
	*@brief This variable is used when a state variable is modified.
	*/
	SMPBool mModified  ;
	/**
	*@brief This variable is used when a state variable is modified.
	*/
	SMPBool mInitialEvent  ;

};


#endif // StateVariable_H


