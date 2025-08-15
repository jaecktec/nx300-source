/******************************************************************************/
/**
 * <B><I>
 * Copyright 2013 by S/W R&D Group, SEC, Co., LTD.,<br>
 * 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyungki-Do, Korea. All rights reserved.<br>
 * <br>This software is the confidential and proprietary information of SEC, Co., LTD. ("Confidential Information").<br>
 * You shall not disclose such Confidential Information and shall use it only in
 * accordance with the terms of the license agreement you entered into with Samsung.
 * <br><br></I></B>
 *
 * @file     CAPPGUIMultilangTest.h
 * @brief
 *
 * @author   Jayhyun Lee
 * @date     2013.01.04
 * @history
 *
 ******************************************************************************/
#pragma once
#include <Elementary.h>

#define MAX_TMS_OSD_LANG_DATA			10
#define MAX_OSD_STRING_LEN			512

typedef struct _OSD_LANGUAGE_TEST_HEADER
{
	unsigned int	guideCode;
	unsigned char	direction;
	unsigned short	items;
	unsigned short	payloadLen;
	unsigned char	dataID;
} __attribute__ ((packed)) OSD_LANGUAGE_TEST_HEADER;

typedef struct _OSD_LANGUAGE_TEST_DATA
{
	unsigned int	widgetID;
	unsigned short	widgetWidth;
	unsigned short	widgetHeight;
	unsigned short	stringWidth;
	unsigned short 	stringHeight;
	unsigned short	bufferSize;
	short	pBuffer[MAX_OSD_STRING_LEN];
} __attribute__ ((packed)) OSD_LANGUAGE_TEST_DATA;

typedef struct 
{
	OSD_LANGUAGE_TEST_HEADER header;
	OSD_LANGUAGE_TEST_DATA	 osdData[MAX_TMS_OSD_LANG_DATA];
} tOsdTestData;


typedef struct tTMSdataBuf
{
	unsigned int item_num;
	unsigned int *Obj;
	unsigned char IsItem;
	char *pszTextID;	
	char *part;
} TMSdata;

typedef struct tTMSdataBuf_POPUP
{
	unsigned int item_num;
	unsigned int *Obj;
	char *TitleID;
	char *DescID;
	char *BtnTxtID1;
	char *BtnTxtID2;
	char *BtnTxtID3;
} TMSdata_POPUP;

enum PTCharacterScheme
{
	LATIN1_UNICODE = 0, //!< ISO Latin 1
	UTF8_UNICODE	= 1, //!< 8-bit-based Unicode encoding
//	EUCKR_UNICODE	= 2  //!< Popular CES for KS X 1001 code
};


class CAPPGUIMultilangTest
{
public:
	CAPPGUIMultilangTest();
	~CAPPGUIMultilangTest();

	static void	TMS_setup(unsigned int item_num, unsigned int *Obj, const char *pszTextID, unsigned char IsItem, const char *part = NULL);
	static void TMS_setup_popup(unsigned int item_num, unsigned int *Obj, const char *TitleID = NULL, const char *DescID = NULL, const char *BtnTxtID1 = NULL, const char *BtnTxtID2 = NULL, const char *BtnTxtID3 = NULL);
	static void TMS_Init();
	static void	TMS_run();
	static void	TMS_clear();

private:
	static bool	TMS_calc(unsigned int item_num, unsigned int *Obj, const char *pszTextID, unsigned char IsItem, const char *part = NULL);
	static bool TMS_calc_popup(unsigned int item_num, unsigned int *Obj, const char *TitleID = NULL, const char *DescID = NULL, const char *BtnTxtID1 = NULL, const char *BtnTxtID2 = NULL, const char *BtnTxtID3 = NULL);
	static void	TMS_OSDtest();
	static int 	TMS_make_OSDstring(short *buf, char *stringId);
	static void	TMS_set_OSDdata(OSD_LANGUAGE_TEST_HEADER *osdHeader, OSD_LANGUAGE_TEST_DATA *osdLangData);
	static void	TMS_clear_OSDdata();
	static void	TMS_set_OSDdata_item(const unsigned int item_num, char *stringId, int widgetW, int widgetH, int stringW, int stringH);
	static bool	TMS_save_OSDdata(tOsdTestData *osdTestData);

	static const char* TMS_get_object_text_size(unsigned int* item, int* w, int* h, unsigned char is_item_obj, const char* part);

	static void	Copy(short *dest, const short *source);
	static void	Concate(short *dest, const short *source, unsigned int size);
	static unsigned int	Length(const short *wstr);
	
	static int Latin1ToUnicode(short *pDst, char *pSrc, int dstLength);
	static int UTF8ToUnicode(short *pDst, char *pSrc, int dstLength);
	static int EncodeUnicode(short* pwszEnc, char* pszSrc, int nSrcSize, int EncType);

	static int m_nTMSOSDDataItem;
	static tOsdTestData m_osdTestData;
	static bool m_bTestInit;

	static int m_nItemNo;
	static int m_nItemNo_popup;
	static TMSdata m_tTMSdata[MAX_TMS_OSD_LANG_DATA];
	static TMSdata_POPUP m_tTMSdata_popup[MAX_TMS_OSD_LANG_DATA];
};

