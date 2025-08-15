/*********************************************************************
@file MediaMetaData.h
@author		: Hochul Shin
@date	: Wed, 5, Nov 2008  
*********************************************************************/

#ifndef FileMetaData_H 
#define FileMetaData_H 



typedef enum
{
    DLNA_OBJECT_TYPE_FOLDER,
    DLNA_OBJECT_TYPE_IMAGE_FILE,
    DLNA_OBJECT_TYPE_VIDEO_FILE,
    DLNA_OBJECT_TYPE_AUDIO_FILE,
    DLNA_OBJECT_TYPE_ETC_FILE,
    DLNA_OBJECT_TYPE_MAX
}DlnaObjectType;



typedef struct stResourceInfo
{
	char*			pURI;			/**<  Resource URI */
	char*			pTransport;			/**<  Resource Transport */
	char*			pMimetype;		/**<  Resource MimeType */		
	char*			p4thField;		/**<  Resource 4th Field */	
	char* 			pBitRate ;
	char* 			pResoultion ;
	char* 			pFileSize ;
	unsigned int 		duration ;
} ResourceInfo;

typedef struct stFileInfo
{
	char*			pTitle;				/**<  Object title */
	int				nObjectType;		/**<  '0'-> Container, '1'-> Image, '2'->Video, '3'->Music */
	unsigned int			duration;			/**<  Play time in seconds */
	char* 			pDate ;
	char* 			pArtist ;
	char*			pAlbumTitle ;
	char* 			pThumbNailUri ;
	char* 			pFilePath;
//	char* 			pMimeType ;
//	char*			pFourthField;
	DlnaObjectType		clType ;
	ResourceInfo* pResInfo ;
} FileInfo;


#endif

