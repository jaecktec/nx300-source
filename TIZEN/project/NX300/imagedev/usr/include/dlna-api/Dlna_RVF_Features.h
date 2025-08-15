
#ifndef __DLNA_RVF_FEATURES_H__
#define __DLNA_RVF_FEATURES_H__


/**
  스트리밍중에 서비스를 종료하지 않고 해상도를 변경하도록 하는 기능
  added at 2013.01.31
  - NX300 : Enable
  - NX300m : Enable
  - NX2000 : Enable
  **/
#define STREAMING_HOT_SWAP


/**
  스마트폰의 liveview 에서 touch 하여 촛점을 맞추는 기능
  added at 2013.02.05
  - NX300 : Enable
  - NX300m : Enable
  - NX2000 : Enable
  **/
#define SUPPORT_RVF_TOUCH_AF


/**
  스마트폰에서 streaming quality를 설정 하는 기능
  added at 2013.02.05
  - NX300 : 사용 안함
  - NX300m : 사용 안함
  - NX2000 : 사용 안함
  **/
//#define SUPPORT_RVF_ADJUSTSTREAM

/**
  smart auto mode에 맞게 flash 기능 구현
  added at 2013.02.05
  **/
#define SUPPORT_RVF_SMART_AUTO_FLASH


#endif //__DLNA_RVF_FEATURES_H__

