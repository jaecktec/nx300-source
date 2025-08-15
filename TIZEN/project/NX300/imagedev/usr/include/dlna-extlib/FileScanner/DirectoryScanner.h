/*********************************************************************
@file DirectoryScanner.h
@author		: Hochul Shin
@date	: Wed, 5, Nov 2008  
*********************************************************************/

#ifndef DirectoryScanner_H 

#define DirectoryScanner_H 

#include "FileInfomation.h"
#include "FileParserFramework.h"

#if defined(HANDLE_FS_NOTIFY)
	#include "FileSystemMonitor.h"
#endif

#define PATH_DELIMITER '\\'
#include "FileMetaData.h"

class DirectoryScanner
{

public :
	static DirectoryScanner* GetInstance();

	static void DestroyInstance();

private :

	DirectoryScanner();
	~DirectoryScanner();

public :

#if defined(HANDLE_FS_NOTIFY)
	void ChangeHandler(const TCHAR* FullPath);

	void CreationHandler(const TCHAR* FullPath);

	void DeletionHandler(const TCHAR* FullPath);

	void RenameHandler(const TCHAR* OldFullPath,const TCHAR* FullPath);

	void FileDeletionHandler(const TCHAR* FullFilePath);

	void FileRenameHandler(const TCHAR* OldFullFilePath, const TCHAR* NewFullFilePath);

	void FileChangeHandler(const TCHAR* FullFilePath);	

	void RegisterDirectoryObserver(const TCHAR* DirPath);	
#endif

	void FileCreationHandler(const TCHAR* FullFilePath);

	bool HandleFile( const TCHAR* DirPath, const TCHAR* pParentID ,const TCHAR* FileName, const TCHAR* FullFile);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	bool HandleFile2( const TCHAR* DirPath,const TCHAR* pParentID , const  TCHAR* FileName, const TCHAR* FullFilePath, int dcfIndex, int sortIndex, int fileType );
#endif

	// Parse the given media file and registers metadata to DB.
	int ParseAndRegisterFile( const char* pDBPath, const TCHAR* pMediaFilePath, const TCHAR* pObjectID ) ;

	FileInfo* ParseAndGetFileInfo(const char* pMediaFilePath);
	// Returns the file extension for the given protocolInfo.
//	TCHAR* GetFileExtensionFromProtocolInfo( const TCHAR* pProtocolInfo ) ;

	void ScanDir(const SMPAChar* DirPath, const char* pDBPath , int* FSChanged );

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	void scanDcf(const SMPAChar* DirPath, const char* pDBPath , int* FSChanged );
#endif

	void CancelScanDirectory();

#if 0	
	//delete all items under the directory (recursively)
	void InvalidateDirectory(const char* pDBPath,const TCHAR* DirPath);

	void RemoveDirFromDB(char* FilePath);
#else

	void RemoveDirFromDB(char* FilePath, int* FSChanged);

	void InvalidateDirectory(const char* pDBPath,const TCHAR* DirPath, int* FSChanged);

#endif

	void SetDlnaProfiles( const char* pProfiles ) ;

	bool GetCancelFlag();

	void DeleteInvalidItems(const TCHAR* DirPath );

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	void deleteInvalidItemsDcf(const TCHAR* DirPath );
#endif

	void GetArrayOfFullPath(char* pDirId, char*** pResult, int* pTotal);
	bool IsInArray(const TCHAR* pFullPath, char** pResult, int nTotal, int* pStart);
private :

	void _ScanDir(const TCHAR* DirPath,const TCHAR* DirId, int* FSChanged);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	void  _scanDirDcf(const TCHAR* DirPath,const TCHAR* ParentDirId, int* FSChanged);
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	char * _handleDirDcf(const TCHAR* DirPath,const TCHAR* ParentDirId);
#endif

	FileParserFramework* _GetFMParserFramework() const;

	void _SetFMParserFramework(FileParserFramework* p_ParserFramework);

	void _CleanUpRelations();

	/* FullPath must be allocated by a caller */
	bool _GetFullPathOfFile(TCHAR* FullPath, const TCHAR * DirPath, const TCHAR * FileName);

	/* FileName must be released by a caller */
	TCHAR * _GetFileNameFromFullPathMA(const char* FullPath);

	/* DirPath must be released by a caller */
	char* _GetDirPathFromFullPathMA(const char* FullPath);

	bool _IsProfileSupported( char* pProfileToBeChecked ) ;
	bool CheckMediaFileForDLNAContent(MediaMetaData *metaData) ;
	

private :

	FileParserFramework* FMParserFramework;		

	bool bDirectoryScanCancelFlag;
	
#if defined(HANDLE_FS_NOTIFY)
	FileSystemMonitor* fsMonitor;
#endif
	static DirectoryScanner *singleInstance;
	char* mpSupportedProfiles ;

	//mark all items as invalidated in DB under DirPath
	void InvalidateAllItems(const TCHAR* DirPath );

	//Delete All Items invalidated in DB
#if 0
	void DeleteInvalidItems( );
#else
	void DeleteInvalidItems( int* FSChanged );
#endif

	//Check the existence of item in DB
	bool IsInDB(const TCHAR* FullPath);

	//insert and validate item 
	TCHAR* AddDirToDB(const char* DirPath,const TCHAR* ParentDirId);

	TCHAR* GetDirUniqueId(char* DirPath);

	//validate Item in DB
	void ValidateItem(const TCHAR* FullPath);
	
	//check the validaty of the file
	bool IsValid(const TCHAR * DirPath);

	void InsertItem(MediaMetaData * metaData);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	void InsertItem2(MediaMetaData * metaData);
#endif

	void DeleteItem(const TCHAR* FilePath);
};

#endif  


