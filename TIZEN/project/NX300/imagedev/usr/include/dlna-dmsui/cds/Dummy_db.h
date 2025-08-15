
#ifndef DUMMY_DB_H
#define DUMMY_DB_H

typedef struct _MediaTableObjectSchema
{
	char id[16]; //         DATA_INT, 16,     FIELD_UNIQUE},
	char _class[64];//       DATA_INT, 64,     FIELD_NOT_NULL},
	char date[64];//		DATA_CHAR, 64,     FIELD_NOT_NULL},
	char parentID[16];//    DATA_CHAR, 16,     FIELD_NOT_NULL},
	char FullPath[600];//    DATA_CHAR, 600,     FIELD_NOT_NULL},
	char Valid[2];//		DATA_INT, 2,      FIELD_DEFAULT}
}MediaTableObjectSchema;

typedef struct _MediaTableContainerSchema 
{
	char id[16];       //       DATA_CHAR, 16,	FIELD_UNIQUE},
	char _class[64];     //  DATA_INT, 64,     FIELD_NOT_NULL},
	char _date[64];	//	DATA_CHAR, 64,     FIELD_NOT_NULL},
	char FullPath[600];//    DATA_CHAR, 600,     FIELD_NOT_NULL},
	char searchable[2];  //    DATA_INT,	2,    FIELD_DEFAULT},
	char writeStatus[2];  //   DATA_INT,	2,    FIELD_DEFAULT}
}MediaTableContainerSchema;

typedef struct _MediaTableAudioSchema
{
	char id[16]; //             DATA_CHAR,	16,		FIELD_UNIQUE},
	char Title[256];//              DATA_CHAR, 256,	FIELD_DEFAULT},
	char _class[64]; //      DATA_INT, 64,     FIELD_NOT_NULL},
	char date[64];	//	DATA_CHAR, 64,     FIELD_NOT_NULL},
	char size[64];	//	DATA_INT, 64,     FIELD_NOT_NULL},
	char FullPath[600];//    DATA_CHAR, 600,     FIELD_NOT_NULL},
	char MimeType[32];//			DATA_CHAR,	32,    FIELD_DEFAULT},
	char DLNAProfile[64];//     DATA_CHAR,	64,    FIELD_DEFAULT},
	char Duration[64];//		DATA_CHAR,	64,		FIELD_DEFAULT},
	char AlbumTitle[256];//		DATA_CHAR,	256,		FIELD_DEFAULT},
	char AlbumArtist[256];//		DATA_CHAR,	256,		FIELD_DEFAULT},
	char Artist[256];//			DATA_CHAR,	256,		FIELD_DEFAULT},
	char Channel[64];//		DATA_INT,	 64,		FIELD_DEFAULT},
	char Bitrate[64];//		DATA_INT,	 64,		FIELD_DEFAULT},
	char Frequency[64];//		DATA_INT,	 64,		FIELD_DEFAULT},
	char AlbumArtOffset[64];//		DATA_INT,	 64,		FIELD_DEFAULT},
	char AlbumArtLength[64];//		DATA_INT,	 64,		FIELD_DEFAULT},
	char uri[600]; //   DATA_CHAR, 600,     FIELD_DEFAULT}	
}MediaTableAudioSchema;



typedef struct _MediaTableVideoSchema 
{
	char id[16];//",    			DATA_CHAR,  16,	FIELD_UNIQUE},
	char Title[256];//              DATA_CHAR, 256,	FIELD_DEFAULT},
	char _class[16]; //",       DATA_INT, 64,     FIELD_NOT_NULL},
	char date[64]; //		DATA_CHAR, 64,     FIELD_NOT_NULL},
	char size[64]; //		DATA_INT, 64,     FIELD_NOT_NULL},
	char FullPath[256]; //    DATA_CHAR, 600,     FIELD_NOT_NULL},
	char MimeType[32]; //			DATA_CHAR,	32,    FIELD_DEFAULT},
	char DLNAProfile[64]; //     DATA_CHAR,	64,    FIELD_DEFAULT},
	char Duration[64]; //		DATA_CHAR,   64,		FIELD_DEFAULT},
	char Height[16]; //			DATA_INT,   16,		FIELD_DEFAULT},
	char Width[16]; //			DATA_INT,   16,		FIELD_DEFAULT},
	char VideoFrameRate[16]; //"	DATA_INT,  16,		FIELD_DEFAULT},
	char VideoBitrate[32]; //	DATA_INT, 256,	FIELD_DEFAULT},
	char VideoLevel[32]; //	DATA_INT, 256,	FIELD_DEFAULT},
	char AlbumArtOffset[64]; //			DATA_INT,   64,		FIELD_DEFAULT},
	char AlbumArtLength[64]; //			DATA_INT,   64,		FIELD_DEFAULT},
	char AudioDuration[64]; //		DATA_CHAR,	64,		FIELD_DEFAULT},
	char AudioAlbumTitle[128]; //		DATA_CHAR,	256,		FIELD_DEFAULT},
	char AudioAlbumArtist[128]; //		DATA_CHAR,	256,		FIELD_DEFAULT},
	char AudioArtist[128]; //			DATA_CHAR,	256,		FIELD_DEFAULT},
	char AudioChannel[16];  //		DATA_INT,	 64,		FIELD_DEFAULT},
	char AudioBitrate[16]; //		DATA_INT,	 64,		FIELD_DEFAULT},
	char AudioFrequency[64]; //		DATA_INT,	 64,		FIELD_DEFAULT},
	char uri[256]; //    DATA_CHAR, 600,     FIELD_DEFAULT},
	char ThumbnailOffset[64]; //			DATA_INT,   64,		FIELD_DEFAULT},
	char ThumbnailLength[64]; //			DATA_INT,   64,		FIELD_DEFAULT},
	char ThumbnailHeight[64]; //			DATA_INT,   64,		FIELD_DEFAULT},
	char ThumbnailWidth[64];//			DATA_INT,   64,		FIELD_DEFAULT},
	char Thumbnailuri[256]; //			DATA_CHAR, 600,     FIELD_DEFAULT}
}MediaTableVideoSchema; 

typedef struct _MediaTableImageSchema
{
	char id[16]; //    			DATA_CHAR, 16,	FIELD_UNIQUE},
	char Title[256]; //              DATA_CHAR, 256,	FIELD_DEFAULT},
	char _class[64]; //       DATA_INT, 64,     FIELD_NOT_NULL},
	char date[64]; //		DATA_CHAR, 64,     FIELD_NOT_NULL},
	char size[64]; //		DATA_INT, 64,     FIELD_NOT_NULL},
	char FullPath[256]; //    DATA_CHAR, 600,     FIELD_NOT_NULL},
	char MimeType[32]; //			DATA_CHAR,	32,    FIELD_DEFAULT},
	char DLNAProfile[64]; //     DATA_CHAR,	64,    FIELD_DEFAULT},
	char Height[16]; //			DATA_INT,   16,		FIELD_DEFAULT},
	char Width[16]; //			DATA_INT,   16,		FIELD_DEFAULT},
	char ThumbnailOffset[64]; //			DATA_INT,   64,		FIELD_DEFAULT},
	char ThumbnailLength[64]; //,			DATA_INT,   64,		FIELD_DEFAULT},
	char ThumbnailHeight[64]; //			DATA_INT,   64,		FIELD_DEFAULT},
	char ThumbnailWidth[64];//			DATA_INT,   64,		FIELD_DEFAULT},
	char Description[256]; //		DATA_CHAR, 512,	FIELD_DEFAULT},
	char uri[256];    //DATA_CHAR, 600,     FIELD_DEFAULT},
	char Thumbnailuri[256]; //    DATA_CHAR, 600,     FIELD_DEFAULT}	
}MediaTableImageSchema;




#endif

