/*********************************************************************
@file FileParser_JPEG.h
@author		: Hochul Shin
@date	: Wed, 5, Nov 2008  
*********************************************************************/
#ifndef FileParser_JPEG_H 
#define FileParser_JPEG_H 

#include "FileParser.h"

class FileParser_JPEG : public FileParser {

	////    Constructors and destructors    ////
public :

	FileParser_JPEG();

	virtual ~FileParser_JPEG();

 MediaMetaData *ParseFIle(const FileInfomation *fileInfo);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
    //for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
    MediaMetaData *ParseFIle2(const FileInfomation *fileInfo);
#endif

private :

 MediaMetaData *__ExtractMetadata(TCHAR* strFileName);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
    //for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
    MediaMetaData *__ExtractMetadata2(SMPAChar* strFileName, int dcfIndex, int sortIndex, int fileType);
#endif

   char* __GetJPEGProfile(int height, int width);
};


#endif  
