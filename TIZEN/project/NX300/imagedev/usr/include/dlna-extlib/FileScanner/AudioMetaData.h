/*********************************************************************
@file AudioMetaData.h
@author		: Hochul Shin
@date	: Wed, 13, Dec 2008  
*********************************************************************/



#ifndef AudioMetaData_H 

#define AudioMetaData_H 

#include "MediaMetaData.h"


class AudioMetaData : public MediaMetaData {


public :
    
    //## auto_generated 
    AudioMetaData();
    
    //## auto_generated 
    virtual ~AudioMetaData();


////    Additional operations    ////
public :
    
    //## auto_generated 
    int GetNumChannel() const;
    
    //## auto_generated 
    void SetNumChannel(int p_ChannelNum);
    
    //## auto_generated 
    char* GetArtist() const;
    
    //## auto_generated 
    void SetArtist(char* p_pszArtist);
    
    //## auto_generated 
    int GetBitrate() const;
    
    //## auto_generated 
    void SetBitrate(int p_pszAudioBitForSample);
        
    //## auto_generated 
    int GetFrequency() const;
    
    //## auto_generated 
    void SetFrequency(int p_pszAudioSampleFreq);
    
    //## auto_generated 
    char* GetDuration() const;
    
    //## auto_generated 
    void SetDuration(char* p_pszDuration);
    
    //## auto_generated 
    int GetTrackNumber() const;
    
    //## auto_generated 
    void SetTrackNumber(int p_pszTrackNumber);

	char* GetAlbumTitle() const ; 

	void SetAlbumTitle(char* p_pszAlbum);

	char* GetAlbumArtist() const ; 

	void SetAlbumArtist(char* p_artist);

	//## auto_generated 
	int GetAlbumArtOffset() const;

	//## auto_generated 
	void SetAlbumArtOffset(int p_offset);

	//## auto_generated 
	int GetAlbumArtLength() const;

	//## auto_generated 
	void SetAlbumArtLength(int p_length);

////    Attributes    ////
protected :
    
	int nChannel;		//## attribute nChannel 

	int nBitrate;		//## attribute nBitrate 

	int nFrequency;		//## attribute nFrequency 

	int nTrackNumber;		//## attribute nTrackNumber 

	char* Artist;		//## attribute Artist 

	char* Duration;		//## attribute Duration 

	char* AlbumTitle;

	char* AlbumArtist;		//## attribute AlbumArtist 

	int nAlbumArtOffset;

	int nAlbumArtLength;
};

#endif  

