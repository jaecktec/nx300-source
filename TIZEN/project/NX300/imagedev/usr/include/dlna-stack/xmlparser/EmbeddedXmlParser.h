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
* @file		EmbeddedXmlParser.h
* @brief		This file contains the declarations for the class EmXmlParser
* @author	Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef EMBEDDEDXMLPARSER_H
#define EMBEDDEDXMLPARSER_H



#include "Xmldef.h"


/* ---------------------------- *
 *  Definition of Sub-Functons  *
 * ---------------------------- */


class EmXmlParser
{
	public:
	static SMPInt IsMatched (SMPChar CurrSMPString, const SMPChar* tokens, SMPInt max_num);
	static SMPInt InitializeCParser (struct DomParser *, SMPString* , SMPInt) ;
	static SMPInt ParseXmlData (struct DomParser *) ;
	static SMPInt SkipSpaces (struct DomParser *) ;
	static SMPInt SkipSpecialSpaces (struct DomParser *) ;
	static SMPInt GetNextToken (struct DomParser *) ;
	static SMPInt GetNextToken2 (struct DomParser *, SMPChar) ;
	static SMPInt getNextToken (SMPChar** , SMPChar* , SMPBool, SMPChar** , SMPInt *) ;
	static SMPInt getNextToken2 (SMPChar** , SMPChar* , SMPChar** , SMPInt *, SMPChar) ;


	~EmXmlParser() ;


private:

	EmXmlParser() ;

};

#endif //EMBEDDEDXMLPARSER_H

