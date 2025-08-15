/*
 * Copyright 2012-2013 Samsung Electronics Co., Ltd.
 *
 * Licensed under the Flora License, Version 1.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://floralicense.org/license/
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef _KOREAN_H_
#define _KOREAN_H_

#include "scl.h"

using namespace scl;

#define MVK_Left 0xff51
#define MVK_Right 0xff53
#define MVK_space 0x020

#define USER_KEYSTRING_OPTION "OPTION"

#define KEYBD_ISE_UUID_KOREAN "f7636075-b53a-808e-2f89-8164b98fa39d"
#define XT9_LANGUAGE_KOREAN 83

#define MAIN_ENTRY_XML_PATH_KOREAN "/usr/share/isf/ise/ise-default-tizen/720x1280/default/korean/main_entry.xml"

#define UTF8_KR_STRING_MOAKEY "\xEB\xAA\xA8\xEC\x95\x84\xED\x82\xA4" // 모아키
#define UTF8_KR_STRING_CHUNJIYIN "\xEC\xB2\x9C\xEC\xA7\x80\xEC\x9D\xB8" // 천지인
#define UTF8_KR_STRING_QWERTY "\xEC\xBF\xBC\xED\x8B\xB0" // 쿼티
#define UTF8_KR_STRING_HANGUL "\xED\x95\x9C\xEA\xB8\x80" // 한글

#define MODE_STRING_MOAKEY "KOREAN_MOA"
#define MODE_STRING_CHUNJIYIN "KOREAN_3X4"
#define MODE_STRING_QWERTY "KOREAN_QTY"

#define LANGUAGE_STRING_KOREAN "Korean"


typedef struct KOREAN_ISE_OPTION {
    sclboolean moakey_mode;
};

#endif // _KOREAN_H_
