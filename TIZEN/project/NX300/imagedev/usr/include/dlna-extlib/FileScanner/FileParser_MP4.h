/*********************************************************************
@file FileParser_MP4.h
@author		: Hochul Shin
@date	: Wed, 12, Dec 2008  
*********************************************************************/
#ifndef FileParser_MP4_H 

#define FileParser_MP4_H 

#include "FileParser.h"
#include "AudioMetaData.h"
#include "VideoMetaData.h"
//#include "MediaParser.h" // SISO MP4 parser

//typedef __int64				longlong;

#if 1
#ifdef __cplusplus
extern "C" {
#endif
#include "scan_m4a.h"
#ifdef __cplusplus
}
#endif
#endif


class FileParser_MP4 : public FileParser {

	////    Constructors and destructors    ////
public :

	FileParser_MP4();

	virtual ~FileParser_MP4();


	////    Operations    ////

 MediaMetaData *ParseFIle(const FileInfomation *fileInfo);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
    //for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
    MediaMetaData *ParseFIle2(const FileInfomation *fileInfo);
#endif

private :

 MediaMetaData *__ExtractMetadata(TCHAR* strFileName, char* extension);

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
    //merge_check
    //for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
    MediaMetaData *__ExtractMetadata2(SMPAChar* strFileName, char* extension, int dcfIndex, int sortIndex, int fileType);
#endif

 char* __GetMp4aProfile(mp4_dlna_prop_t dlna);

 char* __GetMp4Profile(mp4_dlna_prop_t dlna);
};


#endif  
