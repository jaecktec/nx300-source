#ifndef __YCC__H_
#define __YCC__H_

#include <MMType.h>

class CYcc
{


public:
	CYcc();
	CYcc( sImgSize Size, sYccAddr Addr );
	CYcc( sImgSize Size, sYccAddr Addr, int Stride );
	CYcc( sImgSize Size, sYccAddr Addr, ImageYCCType Type );	
	CYcc( sImgSize Size, sYccAddr Addr, int Stride, ImageYCCType Type );		
	CYcc( sImgSize Size, unsigned long Y0 );
	CYcc( sImgSize Size, unsigned long Y0, int Stride );
	CYcc( sImgSize Size, unsigned long Y0, ImageYCCType Type );	
	CYcc( sImgSize Size, unsigned long Y0, int Stride, ImageYCCType Type );			
	~CYcc();

	sImgSize GetSize( void );
	int GetWidth( void );
	int GetHeight( void );
	int GetStride( void );
	sYccAddr GetAddr( void );
	unsigned long GetY0( void );
	unsigned long GetY1( void );
	unsigned long GetC0( void );
	unsigned long GetC1( void );	
	unsigned long GetNextAddr( void );	
	ImageScanMode GetScanMode( void );
	ImageYCCType GetType( void );

	void PrintInfo( void );

	void SetSize( sImgSize Size );
	void SetAddr( sYccAddr Addr );
	void SetAddr( unsigned long Y0 );	

	void SwitchWidthHeight( void );

	bool operator==( CYcc& AnotherYcc );
	

private:

	void VerifyBuffer( void );


	sImgSize 			m_ImgSize;
	int 				m_Stride;
	sYccAddr			m_Addr;
	ImageScanMode		m_Scan;
	ImageYCCType		m_Type;

	

};

#endif
//__YCC__H_


