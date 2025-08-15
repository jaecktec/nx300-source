/*********************************************************************
	Rhapsody	: 6.2 
	Login		: ashok.channa
	Component	: DefaultComponent 
	Configuration 	: DefaultConfig
	Model Element	: DataBaseMgr
//!	Generated Date	: Fri, 7, Nov 2008  
	File Path	: DefaultComponent\DefaultConfig\DataBaseMgr.h
*********************************************************************/


#ifndef DataBaseMgr_H 
#define DataBaseMgr_H 

#include "SMPAString.h"

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <iterator>
#include "sqlite3.h"

using namespace std;

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )

#define USE_DB_INDEX

//merge_check
//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
struct stImageTable
{
	int id;
	//char title[16];
	int nClass;
	//char date[16];
	unsigned int size;
	char fullPath[64];
	//char mimeType[16];
	char dlnaProfile[16];
	int height;
	int width;
	int thumbnailOffset;
	int thumbnailLength;
	int thumbnailHeight;
	int thumbnailWidth;
	//char description[32];
	char uri[64];
	char thumbnailuri[64];
	int screennailOffset;
	int screennailLength;
	int screennailHeight;
	int screennailWidth;
	char screennailuri[64];
	int share;
	int sortIndex;

};

typedef enum
{
/* 0  */	DLNA_FILE_TYPE_INVALID 		 = 0,
/* 1  */	DLNA_FILE_TYPE_PHOTO			,	// JPG
/* 2  */	DLNA_FILE_TYPE_VIDEO			,	// MP4
/* 3  */	DLNA_FILE_TYPE_3D_VIDEO 		,	// 3D MP4
/* 4  */	DLNA_FILE_TYPE_SRW_ONLY			,	// RAW
/* 5  */	DLNA_FILE_TYPE_SRW_PHOTO		,	// JPG + RAW
/* 6  */	DLNA_FILE_TYPE_3D_ONLY			,	// MPO
/* 7  */	DLNA_FILE_TYPE_3D_PHOTO			,	// MPO + JPG
/* 8  */	DLNA_FILE_TYPE_ERROR			,
/* 9  */	DLNA_FILE_TYPE_NOTSUPPORT		,
/* 10 */	DLNA_FILE_TYPE_MAX
} DLNA_FILE_TYPE;
#endif

class MediaMetaData;

class DataBaseMgr  
{
private :
    
    DataBaseMgr();
    
    ~DataBaseMgr();

public :

	static DataBaseMgr* GetInstance(void) ;

	static void DestroyInstance(void);

	bool OpenDB( const char* pDBPath ) ;

    // This function is to create the database .
    bool CreateDB( const char* pDBPath  );
    
    // CreateContentDirectory function create the database if not exists and add the required tables to the database .if the database is already exists it will open the database and refreshes the database if any deleted files exists
    bool CreateDbmsSystem( const char* pDBPath  );
    
    void CreateTables();
    
    // This function deletes the all the rows which has invalidated  column as true in the database
#if 0
	void DeleteInvalidatedItemInDB();
#else
	void DeleteInvalidatedItemInDB( int* FSChanged );	
#endif
    
    void DeleteItemFromDB(SMPAChar* pszFullPath);
    
    void DeleteItemFromDBWithId(SMPAChar* pszId);
    
    void DestroyTables();
    
    void DropTable(SMPAChar* pszTableName);
    

    // This function insert or validates all the itmes in particular directory in to the database
    void InsertDIRintoDB(SMPAChar* pszDirPath);
    
    // This function insert the meta data in to particular table after type casting into its original type.Differnt media have differnt types of meta data information.It should validate the item when it is inserting into the database
    void InsertMetaData(MediaMetaData* pMetaData);
    
#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	void InsertMetaData2(MediaMetaData* pMetaData);//merge_check
#endif

    // This function will make all the items in the particular directory to invalidate. This funciton should get all the items which contrains in the directory and make it invalidate 
	void InvalidateAllItemsInDB(char* pszDirPath);
    
    // This function is to check partifuclar directory is exists in the database
    bool IsInDB(SMPAChar* pszFullPath);
    
    // delete DB at that time all items under the DirPath must be removed.
#if 0
	void RemoveDIRfromDB(char* pszDirPath);
#else
    void RemoveDIRfromDB(char* pszDirPath, int* FSChanged);
#endif
    
 //   MetaDataList* RetriveMetaData(int nObjType);
  //  MetaDataList* RetriveMetaData(TCHAR* pszContainerId);
    
    void SetPath();
    
    // This functions validates input parameter items in the database 
    void ValidateItemInDB(char* pszFullPath);

	void InsertMediaInObjTbl(MediaMetaData* pMetaData);

	void InsertMediaContainer(const MediaMetaData* pMetaData);

	void InsertMediaItem(const MediaMetaData* pMetaData);

	void InsertPhotoMetaData(const MediaMetaData* pMetaData);
		
#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	void InsertPhotoMetaData2(const MediaMetaData* pMetaData);//merge_check
#endif

	void InsertAudioMetaData(const MediaMetaData* pMetaData);

	void InsertVideoMetaData(const MediaMetaData* pMetaData);

	bool ExecSqlStatment(char* strSqlStmt);

	bool ExecSqlStatmentNoValueReturn(const char* strSqlStmt);

	bool UpdateDBForNewItem(MediaMetaData* pMetaData, const TCHAR* pObjectID );
	void UpdateImageMetaData(const MediaMetaData* pMetaData, char* pObjectId ) ;
	void UpdateAudioMetaData(const MediaMetaData* pMetaData,  char* pObjectId) ;
	void UpdateVideoMetaData(const MediaMetaData* pMetaData,  char* pObjectId) ;

	bool UpdateShareStatus( char** pShareData, int nAllShareMode );
	bool NeedToDeleteDB( char* pMediaPath );
	bool NeedToDeleteDBforSorting();//add by dwheo 20120417 TVlink image 400장이상일 경우 동작 오류(DB data sorting을 위한 column추가)

	void RemoveIdFromTables(const char* pszId , int nClass);

////    Additional operations    ////
	SMPAChar* GetUniqueIdForPath(char* pszFullPath);

	/** 
	Get parent ID of the object using the full path
	*/
	SMPAChar* GetParentIdForPath(char* pszFullPath);

	void DisplayDatabase();

	void DisplayTable(char* sztable);

	void ExecAndPrint(char* sqlStmt);
public :
    
    //## auto_generated 
    bool getIsDbExists() const;
    
    //## auto_generated 
    void setIsDbExists(bool p_IsDbExists);
    
    //## auto_generated 
    sqlite3 ** getPpDataBase() const;
    
    //## auto_generated 
    void setPpDataBase(sqlite3 ** p_ppDataBase);

	void CancelInvalidateAllItems();

// added for WB850
    bool GetClassElementListForBackup(int* nFileCnt, void** pBackupList);

// added for H500
#if 1
	SMPAChar* GetClassForPath(char* pszFullPath);
	SMPAChar* GetClassElementForPath(char* pszFullPath, const char* pszElement); // added for autobackup
	SMPAChar* GetImageDLNAProfileForPath(char* pszFullPath);
	SMPAChar* GetAudioDLNAProfileForPath(char* pszFullPath);
	SMPAChar* GetVideoDLNAProfileForPath(char* pszFullPath);
	SMPAChar* GetVideoElementForPath(char* pszFullPath, const char* pszElement);	// added for H500
	SMPAChar* GetImageElementForPath(char* pszFullPath, const char* pszElement);	// added for H500
#endif
	void DeleteInvalidItemsInDB(char* pszDirPath);
	void GetArrayOfFullPathInDB(char* pDirId, char*** pResult, int* pTotal);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	void deleteInvalidItemsInDBDcf(char* pszDirPath);

	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	bool addToNumVector();
	bool addMetaDataToMap();
	bool addFileUriToTable();
	bool isInDirFileNumVector(int nDirFileNum);
	int getDirNumVectorSize();
	int getDirNumVectorAt(int i);
	int getDirFileNumVectorSize();
	int getDirFileNumVectorAt(int i);
	int getFileTypeVectorSize();
	int getFileTypeVectorAt(int i);
#if defined( USE_DB_INDEX )
    int getDBndexVectorSize();
	int getDBIndexVectorAt(int i);
#else
	int getDcfIndexVectorSize();
	int getDcfIndexVectorAt(int i);
#endif
	int getDirNameVectorSize();
	std::string& getDirNameVectorAt(int i);
	int getFilePathVectorSize();
	std::string& getFilePathVectorAt(int i);
#endif

private :
    
    //## auto_generated 
    void setMpThisInstance(DataBaseMgr* p_mpThisInstance);
    
    //## auto_generated 
    SMPAChar* getPszDbName() const;
    
    //## auto_generated 
    void setPszDbName(SMPAChar* p_pszDbName);
    
    //## auto_generated 
    SMPAChar* getPszDirectoryPath() const;
    
    //## auto_generated 
    void setPszDirectoryPath(SMPAChar* p_pszDirectoryPath);


    char* GetTitleFromFullPath(char *strFullPath);
////    Attributes    ////
#if !defined(_USE_TFS4_FILE_SYSTEM_) &&  !defined(_USE_FMEDIA_FILE_SYSTEM_)
    bool ConvertFilePath(char* srcStr, char** destStr);
#endif

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    bool supportFileCheck( char* fileTypeStr, char* filePath, DLNA_FILE_TYPE *fieType );
    bool duplicateFileCheck( char* fileTypeStr, char* filePath, DLNA_FILE_TYPE *fieType );
    DLNA_FILE_TYPE convertFileType( int fileType );
#endif

private :
    
    // Variable to check the database exists
    bool IsDbExists;		//## attribute IsDbExists 
    
    static DataBaseMgr* mpThisInstance;		//## attribute mpThisInstance 
    
    // Database Pointer holding the created or opened database
    static sqlite3 *ppDataBase;		//## attribute ppDataBase 
    
    SMPAChar* pszDbName;		//## attribute pszDbName 
    
    SMPAChar* pszDirectoryPath;		//## attribute pszDirectoryPath 
    
	static char **result;
	
	int ResultOfQuery;

	int NumOfRows,NumOfColumns;

	static std::vector<std::string> vcol_head;

	static std::vector<std::string> vdata;

	bool bInvalidateAllItemsCancelFlag;

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	std::vector<int> vDirNum;
	std::vector<int> vDirFileNum;
	std::vector<int> vFileType;
#if defined( USE_DB_INDEX )
	std::vector<int> vDBIndex;
#else
    /* USE_DCF_INDEX */
	std::vector<int> vDcfIndex;
#endif

	std::vector<std::string> vDirName;
	std::vector<std::string> vFileFullPath;
#endif
};


#endif  


