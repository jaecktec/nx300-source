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
* MultiMediaDbConnector.h
* @file	SQLite DB utility
* @author	Hochul Shin
* @version	$1.0$
*/
#ifndef MultiMediaDbConnector_H
#define MultiMediaDbConnector_H

#include "sqlite3.h"
#include "ContentsEnumeratorArgument.h"
#include "DMSCDSList.h"
#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
    #include <vector> //for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
#endif

#define FIELD_UNIQUE "PRIMARY KEY"
#define FIELD_NOT_NULL "NOT NULL"
#define FIELD_DEFAULT 
#define DATA_CHAR "VARCHAR"
#define DATA_INT   "INTEGER"
#define DATA_BOOL	"BOOL"
#define	CONTAINER_SEARCHABLE 0
#define CONTAINER_WRITEABLE 1
#define DBMS_TRUE 0
#define DBMS_FALSE 1

typedef struct _MediaTable
{
	char strColName[30];
	char strDataType[10] ;
	int nLen ;
	char strFlags[16];
}MediaTable ;

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
//merge_check
//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
typedef struct _stImageObject
{
	int id;
	char title[16];
	int nClass;
	char date[16];
	unsigned int size;
	char fullPath[64];
	char mimeType[16];
	char dlnaProfile[16];
	int height;
	int width;
	int thumbnailOffset;
	int thumbnailLength;
	int thumbnailHeight;
	int thumbnailWidth;
	char description[32];
	char uri[64];
	char thumbnailuri[64];
	int screennailOffset;
	int screennailLength;
	int screennailHeight;
	int screennailWidth;
	char screennailuri[64];
	int share;
	int sortIndex;
} stImageObject;
#endif


//## class DataBaseMgr 
class MultiMediaDbConnector  
{

private :

	MultiMediaDbConnector();

	~MultiMediaDbConnector();


public :

	static MultiMediaDbConnector* GetInstance(void);

	static void DestroyInstance(void);

private : 
	SMPBool CheckFileNamePresence(ContentsEnumeratorArgument *pCEA, BufferPtr* pFilePath, BufferPtr pTempPath[]  );
		
	bool ExecSqlStatment(char* strSqlStmt);

	bool ExecSqlStatmentNoValueReturn(char* strSqlStmt);

	bool ConnectDB();

	void DisconnectDB();

	DMSAppString* GetMimeTypeOfItem(SMPUint nMode, DMSAppString* pFullPath);

	bool ConvertFilePathToNameAndExtn( BufferPtr* pFilePath, DMSAppString** pFileName, DMSAppString** pExtn ) ;
	
public : //for DMS

//	SMPBool QueryImageItem(int index, ContentsEnumeratorArgument *pCEA);

//	SMPBool QueryAudioItem(int index, ContentsEnumeratorArgument *pCEA);

//	SMPBool QueryVideoItem(int index, ContentsEnumeratorArgument *pCEA);

	int GetTotalImageItem();

	int GetTotalVideoItem();

	int GetTotalAudioItem();

	DMSCDSList* GetImageItems(int index, int count);

	DMSCDSList* GetAudioItems(int index, int count);

	DMSCDSList* GetVideoItems(int index, int count);

	DMSAppString* GetMimeTypeOfImageItem(DMSAppString* pFullPath);

	DMSAppString* GetMimeTypeOfAudioItem(DMSAppString* pFullPath);

	DMSAppString* GetMimeTypeOfVideoItem(DMSAppString* pFullPath);

	char* GetIDOfItem(SMPUint nMode, char* pFullPath);

	DMSAppString* ReserveContentID(ContentsEnumeratorArgument *pCEA);
	
	SMPBool GetContent(SMPUint MediaType, DMSAppString* pContainerID, DMSAppString* pContentID);
	
	SMPBool DeleteContent(SMPUint MediaType, DMSAppString* pContentID);

	void CreateTables();

	DMSAppString* GetFilePathFromURI(DMSAppString* pUri);	

	DMSAppString* GetDLNAProfileNameFromURI(DMSAppString* pUri);		

	DMSAppString* GetMimeTypeFromURI(DMSAppString* pUri);	

   bool GetThumbnailInfoFromURI(IN DMSAppString* pUri, OUT DMSAppString** pFilePath, OUT int* offset, OUT int& size, OUT int* isVideoThumb, OUT int* isNotSuppImg, OUT char*& pBuffer);

	SMPBool DestroyContent(SMPUint mediaType, DMSAppString* pContentID);
#if  !defined(_USE_TFS4_FILE_SYSTEM_) && !defined(_USE_FMEDIA_FILE_SYSTEM_)
       SMPBool ConvertFilePath(char* srcStr, char** destStr);
#endif

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	bool addToImageObjectVector();
	bool addToVideoObjectVector();
	DMSCDSList *GetImageItems2(int index, int count);
	DMSCDSList *GetVideoItems2(int index, int count);
	int GetTotalImageItem2();
	int GetTotalVideoItem2();
	DMSAppString* GetMimeTypeFromURI2(DMSAppString* pUri);
#endif

private :

	bool IsConnected;

	static MultiMediaDbConnector* mpThisInstance;

	// Database Pointer holding the created or opened database
	sqlite3 *dbhandler;		

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	std::vector<ContentsEnumeratorArgument *> vImageObject;
	std::vector<ContentsEnumeratorArgument *> vVideoObject;
#endif

    bool GetNoSupportImgBuffer( IN const char* FilePath, IN int offset, IN unsigned long size, OUT char*& pBuffer, OUT unsigned int& readSize );
};

#endif
