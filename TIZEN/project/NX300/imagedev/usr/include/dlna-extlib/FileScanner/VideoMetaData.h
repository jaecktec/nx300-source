/*********************************************************************
@file VideoMetaData.h
@author		: Hochul Shin
@date	: Wed, 13, Dec 2008  
*********************************************************************/


#ifndef VideoMetaData_H 

#define VideoMetaData_H 

#include "MediaMetaData.h"
#include "AudioMetaData.h"

class VideoMetaData : public MediaMetaData {


////    Constructors and destructors    ////
public :
    
    //## auto_generated 
    VideoMetaData();
    
    //## auto_generated 
    virtual ~VideoMetaData();


////    Additional operations    ////
public :
    
    //## auto_generated 
    long GetVideoBitrate() const;
    
    //## auto_generated 
    void SetVideoBitrate(long p_nVideoBitrate);
    
    //## auto_generated 
    double GetVideoFrameRate() const;
    
    //## auto_generated 
    void SetVideoFrameRate(double p_nVideoFrameRate);
    
    //## auto_generated 
    double GetVideoLevel() const;
    
    //## auto_generated 
    void SetVideoLevel(double p_nVideoLevel);
       
    //## auto_generated 
    char* GetDuration() const;
    
    //## auto_generated 
    void SetDuration(char* p_pszDuration);

	//## auto_generated 
	int GetAlbumArtOffset() const;

	//## auto_generated 
	void SetAlbumArtOffset(int p_offset);

	//## auto_generated 
	int GetAlbumArtLength() const;

	//## auto_generated 
	void SetAlbumArtLength(int p_length);

	//## auto_generated 
	int GetWidth() const;

	//## auto_generated 
	void SetWidth(int p_nWidth);

	//## auto_generated 
	int GetHeight() const;

	//## auto_generated 
	void SetHeight(int p_nHeight);

	AudioMetaData *GetAudioData() const;

	void SetAudioData(AudioMetaData* );

#if 1 /* for Video Thumbnail */
	//## auto_generated 
	int GetThumbnailOffset() const;

	//## auto_generated 
	void SetThumbnailOffset(int p_offset);

	//## auto_generated 
	int GetThumbnailLength() const;

	//## auto_generated 
	void SetThumbnailLength(int p_length);

	//## auto_generated 
	int GetThumbnailWidth() const;

	//## auto_generated 
	void SetThumbnailWidth(int p_nWidth);

	//## auto_generated 
	int GetThumbnailHeight() const;

	//## auto_generated 
	void SetThumbnailHeight(int p_nHeight);

	char* GetThumbnailURI() const;

	void SetThumbnailURI(char* pURI);	
#endif /* for Video Thumbnail */

////    Attributes    ////
protected :
    
	int nHeight;		//## attribute nHeight 

	int nWidth;		//## attribute nWidth 

    long nVideoBitrate;		//## attribute nVideoBitrate 
    
    double nVideoFrameRate;		//## attribute nVideoFrameRate 
    
    double nVideoLevel;		//## attribute nVideoLevel 
     
    char* Duration;		//## attribute Duration 

	int nAlbumArtOffset;

	int nAlbumArtLength;

	AudioMetaData* audioData;

#if 1 /* for Video Thumbnail */
	int nThumbnailOffset;

	int nThumbnailLength;

	int nThumbnailHeight;

	int nThumbnailWidth;

	char* thumbnailURI;		//## attribute full path	

#endif /* for Video Thumbnail */


 };


#endif  

