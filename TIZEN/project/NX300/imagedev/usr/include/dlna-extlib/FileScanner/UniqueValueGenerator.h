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

/************************************************************************
* SMPUniqueValueGenerator.h
* @author : Praveen Kumar P [praveen.nayak@samsung.com]
************************************************************************/


#ifndef SMP_DLNA_URI_GENERATOR
#define SMP_DLNA_URI_GENERATOR

#include "StringUtility.h"

class UniqueValueGenerator
{
public:
	static UniqueValueGenerator* GetInstance() ;
	static void DestroyInstance( void ) ;


	char* GetUniqueURIMA(const char* pExtension ) ;
	char* GetUniqueURIMA( const char* pExtension, const char *pSortIndex);//For generate unique URI using sortInex such as 1000001.. add by jaekyung on 2012/05/05


	char* GetUniqueThumbnailURIMA( const char* pExtension ) ;
	// for certification
	char* GetUniqueThumbnailURIMAWithPrefix( const char* pExtension, const char* pPrefix ) ;

	char* GetUniqueThumbnailURIMA( const char* pExtension, const char *pSortIndex ); //For generate unique URI using sortInex such as 1000001.. add by jaekyung on 2012/05/05
	
	//for Screennail
	char* GetUniqueScreennailURIMA( const char* pExtension ) ;

	// for certification
	char* GetUniqueScreennailURIMAWithPrefix( const char* pExtension, const char* pPrefix ) ;
	
	char* GetUniqueScreennailURIMA( const char* pExtension, const char *pSortIndex ); //For generate unique URI using sortInex such as 1000001.. add by jaekyung on 2012/05/05
	
   //for video thumbnail
   char* GetUniqueVideoThumbnailURIMA( const char* pExtension ) ;
	char* GetUniqueVideoThumbnailURIMA( const char* pExtension, const char *pSortIndex );  //For generate unique URI using sortInex such as 1000001.. add by jaekyung on 2012/05/05
	
//	char* GetUniqueObjectIDMA( CDSDBMediaType eMediaType ) ;

private:
	UniqueValueGenerator();
	~UniqueValueGenerator();

	static UniqueValueGenerator* m_pUniqueValueGenerator ;
	int iUniqueURINo ;
//	SMPUint64 iUniqueIDNo ;
} ;

#endif //SMP_DLNA_HTTP_URI_GENERATOR

