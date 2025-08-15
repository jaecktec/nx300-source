/*********************************************************************
@file FileInfomation.h
@author		: Hochul Shin
@date	: Wed, 5, Nov 2008  
*********************************************************************/


#ifndef FileInfomation_H 
#define FileInfomation_H 

#define INVALID_OBJ 0

// edward 2012.08.06 code fix for porting from D3 to linux
#if defined(_VXWORKS)
	#include <FileManagement/ISFileIO.h>
#elif defined(_LINUX)

#endif	// _VXWORKS : _LINUX

#include "SMPAString.h"

//## class FileInfomation 
class FileInfomation  {

	////    Constructors and destructors    ////
public :

	FileInfomation(const SMPAChar* tDirPath, const SMPAChar* tShortFileName, const SMPAChar* tFullFileName );

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	FileInfomation(const SMPAChar* tDirPath, const SMPAChar* tShortFileName, const SMPAChar* tFullFileName, int dcfIndex, int sortIndex, int fileType) ;
#endif

	~FileInfomation();

	SMPAChar* GetExtension() const;

	void SetExtension(SMPAChar* tShortFileName);


//	HANDLE GetFileHandle() const;


//	void SetFileHandle(HANDLE p_FileHandle);


	SMPAChar* GetFileName() const;


	void SetFileName(const SMPAChar* p_FileName);


	SMPAChar* GetFullFileName() const;


	void SetFullFileName(const SMPAChar* fullFileName);


	SMPAChar*  GetFilePath() const;


	void SetDirPath(const SMPAChar* p_FilePath);

//	DWORD GetSize() const;


//	void SetSize(HANDLE hFile);

	/**
	%4d-%2d-%2d,%2d:%2d:%2d  year-mo-da,24:60:60
	*/
	SMPAChar* GetLocalTime() const;


	void SetLocalTime(HANDLE hFile);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	int GetDcfIndex() const;
	void SetDcfIndex(int dcfIndex);
	int GetSortIndex() const;
	void SetSortIndex(int sortIndex);
    int GetFileType() const;
    void SetFileType(int fileType);
#endif

	////    Attributes    ////
private :

	SMPAChar *Extension;		//## attribute Extension 

	HANDLE FileHandle;		//## attribute FileHandle 

	SMPAChar *FileName;		//## attribute FileName 

	SMPAChar *FullFileName;

	SMPAChar *DirPath;		//## attribute DirPath 

	DWORD  Size;		//## attribute Size 

	SMPAChar *LocalTime;		//## attribute Time 

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	int DcfIndex;

	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	int SortIndex;

    int FileType;
#endif
};


#endif  

