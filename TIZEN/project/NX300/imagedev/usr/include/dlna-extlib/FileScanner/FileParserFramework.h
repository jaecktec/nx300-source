/*********************************************************************
@file FileParserFramework.h
@author		: Hochul Shin
@date	: Wed, 5, Nov 2008  
*********************************************************************/


#ifndef FileParserFramework_H 

#define FileParserFramework_H 

#include "FileParser.h"
#include "FileInfomation.h"
#include "MediaMetaData.h"
#include <vector>

using namespace std;

//## class FileParserFramework 
class FileParserFramework  {


	////    Constructors and destructors    ////
public :


	FileParserFramework();


	~FileParserFramework();

public :

	MediaMetaData * HandleFile(const FileInfomation * fileInfo);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	MediaMetaData * HandleFile2(const FileInfomation * fileInfo);
#endif

private :

	void _InitializeParsers();

	void _TerminateParsers();

	void _AddFileParser(FileParser* p_Parser);

	void _ClearFileParserList();

	void _SetFirstFileParser(FileParser* p_Parser);

	FileParser* _GetFirstFileParser() const;

	vector <FileParser *> FileParserList;	

	FileParser* FirstFileParser;

};


#endif  

