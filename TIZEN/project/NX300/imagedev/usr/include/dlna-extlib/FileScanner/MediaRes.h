/*********************************************************************
	Rhapsody	: 6.2 
	Login		: ashok.channa
	Component	: DefaultComponent 
	Configuration 	: DefaultConfig
	Model Element	: MediaRes
//!	Generated Date	: Fri, 7, Nov 2008  
	File Path	: DefaultComponent\DefaultConfig\MediaRes.h
*********************************************************************/
#ifndef MediaRes_H 
#define MediaRes_H 

//## package Default 

//----------------------------------------------------------------------------
// MediaRes.h                                                                  
//----------------------------------------------------------------------------

//## class MediaRes 
class MediaRes  {


////    Constructors and destructors    ////
public :
    
    //## auto_generated 
    MediaRes();
    
    //## auto_generated 
    ~MediaRes();


////    Additional operations    ////
public :
    
    //## auto_generated 
    int getNValid() const;
    
    //## auto_generated 
    void setNValid(int p_nValid);
    
    //## auto_generated 
    char* getPszFilePath() const;
    
    //## auto_generated 
    void setPszFilePath(char* p_pszFilePath);
    
    //## auto_generated 
    char* getPszMajorType() const;
    
    //## auto_generated 
    void setPszMajorType(char* p_pszMajorType);
    
    //## auto_generated 
    char* getPszMinorType() const;
    
    //## auto_generated 
    void setPszMinorType(char* p_pszMinorType);
    
    //## auto_generated 
    char* getPszTitle() const;
    
    //## auto_generated 
    void setPszTitle(char* p_pszTitle);
    
    //## auto_generated 
    char* getPszUniqueId() const;
    
    //## auto_generated 
    void setPszUniqueId(char* p_pszUniqueId);


////    Attributes    ////
protected :
    
    int nValid;		//## attribute nValid 
    
    char* pszFilePath;		//## attribute pszFilePath 

    // Describes the type of the file like img , audio ..video
    char* pszMajorType;		//## attribute pszMajorType 
    
    char* pszMinorType;		//## attribute pszMinorType 
    
    char* pszTitle;		//## attribute pszTitle 
    
    char* pszUniqueId;		//## attribute pszUniqueId 
    

};


#endif  

