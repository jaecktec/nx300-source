#ifndef __MM_TYPE_H_
#define __MM_TYPE_H_

struct sImgSize
{
	int Width;
	int Height;
	sImgSize();
	sImgSize( int W, int H );	
	sImgSize operator+( sImgSize& AnotherSize );	
	sImgSize operator-( sImgSize& AnotherSize );	
	sImgSize operator*( int NTimes );		
};

struct sYccAddr
{
	unsigned long Y0;
	unsigned long Y1;
	unsigned long C0;
	unsigned long C1;
	sYccAddr();
	sYccAddr( unsigned long AddrY0, unsigned long AddrY1, unsigned long AddrC0, unsigned long AddrC1 );
	sYccAddr( unsigned long StartAddr, sImgSize BufferSize );
	sYccAddr( unsigned long StartAddr, int BufferStride, int BufferHeight );	
	sYccAddr operator+( unsigned long Addr );		
};


typedef enum 
{
	E_TYPE_422	= 0,
	E_TYPE_420	,
	E_TYPE_MAX
}ImageYCCType;

typedef enum {
	SCAN_INTERLACE,
	SCAN_PROGRESSIVE
} ImageScanMode;

struct Point{
	int X;
	int Y;

	Point();
	Point( int OffsetX, int OffsetY );

	Point operator+( Point& AnotherPoint );	
	Point operator-( Point& AnotherPoint );	
	Point operator*( int NTimes );		
};



#endif
//__MM_TYPE_H_


