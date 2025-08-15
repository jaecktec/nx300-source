/*********************************************************************
@file MultimediaQueryMgr.h
@author		: Hochul Shin
@date	: 15 Dec 2008  
*********************************************************************/


#ifndef MultimediaQueryMgr_H 
#define MultimediaQueryMgr_H 

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <iterator>
#include "sqlite3.h"
#include "MediaMetaData.h"
#include "AudioMetaData.h"
#include "ImageMetaData.h"
#include "VideoMetaData.h"

using namespace std;

class MultimediaQueryMgr  
{
public :
    MultimediaQueryMgr();
    ~MultimediaQueryMgr();

public :
    // This function is to check partifuclar directory is exists in the database
    //bool IsInDB(char* pszFullPath);
    
	char* GetUniqueIdForPath(char* pszFullPath);

	bool ExecSqlStatment(char* strSqlStmt);

	bool ExecSqlStatmentNoValueReturn(char* strSqlStmt);

public :

	bool ConnectDB( SMPAChar* pDBPath );

	void DisconnectDB();

//	void QueryImageItem(int index, int count);

//	void QueryAudioItem(int index, int count);

//	void QueryVideoItem(int index, int count);

//	int QueryTotalImageItem();

//	int QueryTotalVideoItem();

//	int QueryTotalaudioItem();

	int GetAutoCommit();

void SetAutoCommit();
private :
    
    // Variable to check the database exists
    bool IsDbExists;		//## attribute IsDbExists 
       
    // Database Pointer holding the created or opened database
    sqlite3 *ppDataBase;		//## attribute ppDataBase 
       
	static char **result;
	
	int ResultOfQuery;

	int NumOfRows,NumOfColumns;

	static std::vector<std::string> vcol_head;

	static std::vector<std::string> vdata;
};


#endif  

