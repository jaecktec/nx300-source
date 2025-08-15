/*********************************************************************
@file FileParser.h
@author		: Hochul Shin
@date	: Wed, 5, Nov 2008  
*********************************************************************/
#ifndef FileParser_H 
#define FileParser_H 

#include "MediaMetaData.h"
#include "FileInfomation.h"
#include <vector>

using namespace std;

//## class FileParser 
class FileParser  {


	////    Constructors and destructors    ////
public :


	FileParser();


	virtual ~FileParser();


	////    Operations    ////
public :

	MediaMetaData * Parse(const FileInfomation *fileInfo);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	MediaMetaData * Parse2(const FileInfomation *fileInfo);
#endif

	FileParser* SetNextParser(FileParser* next);

	FileParser* GetNextParser() const;

public :

	virtual MediaMetaData *ParseFIle(const FileInfomation *fileInfo) = 0;

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	virtual MediaMetaData *ParseFIle2(const FileInfomation *fileInfo) = 0;
#endif
	////    Attributes    ////
protected :

	FileParser *Next;		//## attribute Next 
};


#endif  

