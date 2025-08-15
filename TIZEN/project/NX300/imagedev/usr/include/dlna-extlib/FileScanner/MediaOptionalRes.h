/*********************************************************************
	Rhapsody	: 6.2 
	Login		: ashok.channa
	Component	: DefaultComponent 
	Configuration 	: DefaultConfig
	Model Element	: MediaOptionalRes
//!	Generated Date	: Fri, 7, Nov 2008  
	File Path	: DefaultComponent\DefaultConfig\MediaOptionalRes.h
*********************************************************************/
#ifndef MediaOptionalRes_H 
#define MediaOptionalRes_H 

//## package Default 

//----------------------------------------------------------------------------
// MediaOptionalRes.h                                                                  
//----------------------------------------------------------------------------

//## class MediaOptionalRes 
class MediaOptionalRes  {


////    Constructors and destructors    ////
public :
    
    //## auto_generated 
    MediaOptionalRes();
    
    //## auto_generated 
    ~MediaOptionalRes();


////    Additional operations    ////
public :
    
    //## auto_generated 
    char* getPszAlbum() const;
    
    //## auto_generated 
    void setPszAlbum(char* p_pszAlbum);
    
    //## auto_generated 
    char* getPszAuthor() const;
    
    //## auto_generated 
    void setPszAuthor(char* p_pszAuthor);
    
    //## auto_generated 
    char* getPszCreator() const;
    
    //## auto_generated 
    void setPszCreator(char* p_pszCreator);
    
    //## auto_generated 
    char* getPszDate() const;
    
    //## auto_generated 
    void setPszDate(char* p_pszDate);


////    Attributes    ////
protected :
    
    char* pszAlbum;		//## attribute pszAlbum 
    
    char* pszAuthor;		//## attribute pszAuthor 
    
    char* pszCreator;		//## attribute pszCreator 
    
    char* pszDate;		//## attribute pszDate 
    

};


#endif  

