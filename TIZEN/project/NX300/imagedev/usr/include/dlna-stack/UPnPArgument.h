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
 * @file	UPnPArgument.h
 * @brief	Manage the information related to Action Arguments
 * @author   Balasubramaniyan R
 * @version $1.0$
 */


/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef Argument_H
#define Argument_H

#include "StateVariable.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


typedef enum
{
	DIRECTION_OUT = 0,
	DIRECTION_IN
}ArgDirection;


/**
  * @brief	 This class serves as a main class for storing UPnP argument information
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
//class UPnPArgument : private SMPUncopyable
class UPnPArgument
{
///    Constructors and destructors    ////
public :
	/**
	 * This is the constructor
	 * @param      [in] None
	 * @return	void
	 * @see		None
	 * @remark	None
	 *
	 */
	UPnPArgument();

	/**
	 * This is the destructor
	 * @param      [in] None
	 * @return	void
	 * @see		None
	 * @remark	None
	 *
	 */
	~UPnPArgument();


////    Additional operations    ////
public :
	/**
	 * This function returns the direction of the state variable ( IN/OUT)
	 * @param      [in] None
	 * @return	ArgDirection
	 * @see		SetDirection
	 * @remark	None
	 *
	 */
	ArgDirection GetDirection() const;

	/**
	 * This function sets the direction of the state variable ( IN/OUT)
	 * @param      [in] direction
	 * @return	void
	 * @see		GetDirection
	 * @remark	None
	 *
	 */
	void SetDirection(ArgDirection direction);

	/**
	 * This returns the Argument Name
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetArgName
	 * @remark	None
	 *
	 */
	SMPString* GetArgName() const;

	/**
	 * This sets the Argument Name
	 * @param      [in] pszArgName
	 * @return	void
	 * @see		GetArgName
	 * @remark	None
	 *
	 */
	void SetArgName(SMPString* pszArgName);

	/**
	 * This returns the related state variable
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetRelatedStateVar
	 * @remark	None
	 *
	 */
	SMPString* GetRelatedStateVar() const;

	/**
	 * This sets the related state variable
	 * @param      [in] pStateVar
	 * @return	void
	 * @see		GetRelatedStateVar
	 * @remark	None
	 *
	 */
	void SetRelatedStateVar(SMPString* pStateVar);

	/**
	 * This function returns the direction of the state variable ( IN/OUT)
	 * @param      [in] None
	 * @return	ArgDirection
	 * @see		SetDirection
	 * @remark	None
	 *
	 */
	StateVariable* GetRetval() const;

	/**
	 * This function sets the direction of the state variable ( IN/OUT)
	 * @param      [in] direction
	 * @return	void
	 * @see		GetDirection
	 * @remark	None
	 *
	 */
	void SetRetval(StateVariable* pStateVar);


////    Attributes    ////
private:
	/**
	* @brief
	*/
	ArgDirection mDirection;

	/**
	* @brief
	*/
	SMPString* mpszArgName;

	/**
	* @brief
	*/
	SMPString* mpszRelatedStateVar;

	/**
	* @brief
	*/
	StateVariable* mpRetval;

	///TODO: mutex
};


#endif // Argument_H

