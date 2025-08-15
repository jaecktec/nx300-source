#ifndef DMSAPPCONVERSIONS_H
#define DMSAPPCONVERSIONS_H

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"

#define IN

class DMSAppConversions
{
public:

	static DMSAppString* DMSAppChangeUnicodeOfURLMA(IN DMSAppString *pstrIn);

	static DMSAppString* DMSAppRestoreUnicodeOfURLMA(IN DMSAppString *pstrIn);

	static DMSAppString* DMSAppEscapeURLMA(IN DMSAppString *pstrIn);

	static SMPVoid DMSAppUnescapeURL(DMSAppString *strURL);

	static DMSAppString* DurationToString(SMPInt32 nDuration) ; // Convert duration from millisecond(long) to a string

	static SMPInt32 ConvertTimeToLong(SMPChar* strTime); // Convert UPnP formatted string back to long value

	static SMPInt HexSMPCharToInt(SMPChar hexSMPChar); // Converts Hexchar to integer

	static SMPUint64 HexStringToNumber(IN const SMPChar *strHex, IN SMPUint nMaxDigits); //Convert Hex String to number

	static DMSAppString* DMSAppConvertNormalStringToDBString(const SMPChar* strIn);//Convert a ResourceURI to DBstring

	static DMSAppString* DMSAppConvertDBStringToNormalString(const SMPChar* strIn);//Convert DBstring to a ResourceURI

	static SMPChar*  DMSAppConverstUTF8ToUnicode(INCONST SMPInt8 *utf8_str);

	static BufferPtr*  DMSAppConverstUnicodeToUTF8 (INCONST SMPChar *uni_str);

	static DMSAppString* DMSAppConvertANSIToDMSAppStringMA (IN const BufferPtr* ansi_str);

	static DMSAppString* DMSAppConvertUTF8ToDMSAppStringMA (IN const BufferPtr* ansi_str);

	static BufferPtr* DMSAppConvertDMSAppStringToANSIMA (IN const DMSAppString* uni_str);

	static BufferPtr* DMSAppConvertSMPCharToANSIMA (IN const SMPChar* uni_str);

	static BufferPtr* DMSAppConvertDMSAppStringToUTF8MA (IN const DMSAppString* uni_str);

	static SMPInt hexCharToInt(IN SMPChar hexChar);

	static SMPUint64 hexStringToNumber(IN const SMPChar *strHex, IN SMPSize nMaxDigits);

	static SMPInt hexchar_to_i(IN SMPChar hexChar);

	static SMPInt hexToi(IN SMPChar *strHex);

	static SMPUint64 ascii_to_long_long(DMSAppString *pstrHex);

	static DMSAppString* DMSAppGetEscapeXmlStringMA(DMSAppString* unescapedString);

	static DMSAppString* DMSAppGetUnescapeXmlStringMA(DMSAppString* escapedString);

	static DMSAppString* DMSAppUnescapeXmlValue(DMSAppString* strIn);

	static DMSAppString* DMSAppEscapeXmlValue(DMSAppString* strIn);

	static SMPUint DMSAppGetANSILength(BufferPtr* pString);

	static SMPUint DMSAppGetUnicodeLength(SMPChar* pString);

	static DMSAppString* SMPConvertUTF8ToSMPStringMA (IN const BufferPtr* utf8_str);
private :
	static SMPInt ConvertHexa2Char (BufferPtr* cpStr, SMPInt iLen) ;
	

};

#endif //DMSAPPCONVERSIONS_H



