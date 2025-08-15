/*********************************************************************
@file ImageMetaData.h
@author		: Hochul Shin
@date	: Wed, 13, Dec 2008  
*********************************************************************/


#ifndef ImageMetaData_H 

#define ImageMetaData_H 

#include "MediaMetaData.h"

/** To store Image information */
class ImageMetaData : public MediaMetaData {


public :
    

    ImageMetaData();
    
    virtual ~ImageMetaData();


public :
 
    //## auto_generated 
    int GetWidth() const;
    
    //## auto_generated 
    void SetWidth(int p_nWidth);

	//## auto_generated 
	int GetHeight() const;

	//## auto_generated 
	void SetHeight(int p_nHeight);
   
  
    //## auto_generated 
    char* GetDescription() const;
    
    //## auto_generated 
    void SetDescription(char* p_Description);
     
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

	void SetThumbnailURI(const char* pURI);		

	/* Screennail */
	int GetScreennailOffset() const;
	void SetScreennailOffset(int p_offset);
	int GetScreennailLength() const;
	void SetScreennailLength(int p_length);
	int GetScreennailWidth() const;
	void SetScreennailWidth(int p_nWidth);
	int GetScreennailHeight() const;
	void SetScreennailHeight(int p_nHeight);
	char* GetScreennailURI() const;
	void SetScreennailURI(char* pURI);		


////    Attributes    ////
protected :
    
    int nHeight;		//## attribute nHeight 
    
    int nWidth;		//## attribute nWidth 
    
    char* Description;		//## attribute Description 
    
	int nThumbnailOffset;

	int nThumbnailLength;

	int nThumbnailHeight;

	int nThumbnailWidth;

	char* thumbnailURI;		//## attribute full path	
	
	/* Screennail */
	int nScreennailOffset;

	int nScreennailLength;

	int nScreennailHeight;

	int nScreennailWidth;

	char* ScreennailURI;		//## attribute full path	
};


#endif  


