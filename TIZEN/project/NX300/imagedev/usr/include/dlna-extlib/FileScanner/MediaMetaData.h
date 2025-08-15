/*********************************************************************
@file MediaMetaData.h
@author		: Hochul Shin
@date	: Wed, 5, Nov 2008  
*********************************************************************/

#ifndef MediaMetaData_H 
#define MediaMetaData_H 

//#include <TCHAR.h>
//#include <windows.h>
//#include <stdio.h>

#include "MediaOptionalRes.h"
#include "MediaRes.h"
#include "SMPAString.h"

enum MediaType
{
	MEDIA_CONTAINER,
	MEDIA_IMAGE,
	MEDIA_AUDIO,
	MEDIA_VIDEO
};


/* To store Basic Media Information */
class MediaMetaData  {

public :

	MediaMetaData();

	virtual ~MediaMetaData();


public :

	char* GetDate() const;

	void SetDate(const char* p_LocalTime);

	DWORD GetSize() const;

	void SetSize(DWORD p_Size);

	char* GetTitle() const;

	void SetTitle(char* p_Title);

	char* GetUniqueID() const;

	void SetUniqueID(const char* p_szId);

	UINT GetType() const;

	void SetType(UINT p_Type);

	char* GetMimeType() const;

	void SetMimeType(const char* p_Type);

	void SetDirectoryID(const char* p_szParentId);

	char* GetDirectoryID() const;

	char* GetFullPath() const;

	void SetFullPath(const char* p_path);

	char* GetURI() const;

	void SetURI(char* pURI);	

	char* GetEXT() const;

	void SetEXT(char* pEXT);		

	char *GetTitleFromFullPath(char *strFullPath);


	char* GetDLNAProfile() const;

	void SetDLNAProfile(const char* profile);

//add by dwheo 20120417 TVlink image 400장이상일 경우 동작 오류(DB data sorting을 위한 column추가)
    char* GetSortIndex() const;

	void SetSortIndex(const char* sortIndex);
	char *GetSortIndexFromFullPath(char *strFullPath);    

protected :

	UINT nMediaType;		//## attribute nMediaType 

	char* UniqueID ;			//## attribute unique id

	char* FullPath;		//## attribute full path

	char* URI;		//## attribute full path	

	char* pExtension;		//## attribute full path		

	char* Title;		//## attribute Title 

	char* MimeType;		//## attribute full path

	char* Date;		//## attribute Date 

	DWORD Size;		//## attribute Size 

	char* DirectoryID;		//## attribute Parent Id

	MediaRes* pMediaRes;		//## attribute pMediaRes 
	
	MediaOptionalRes* pMediaOptRes;		//## attribute pMediaOptRes    

	char* DLNAProfile;

    char* SortIndex; //add by dwheo 20120417 TVlink image 400장이상일 경우 동작 오류(DB data sorting을 위한 column추가)
};

#endif

