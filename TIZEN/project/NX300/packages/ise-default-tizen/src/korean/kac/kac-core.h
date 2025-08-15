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

#ifndef __KAC_CORE_H_INCLUDED__
#define __KAC_CORE_H_INCLUDED__

#include "korean/kac/kac.h"

#include <dlog.h>
#ifndef LOG_TAG
#define LOG_TAG "ISE"
#endif

class CKACCore
{
public:
    CKACCore();
    ~CKACCore();

public:
    void Init();
    void Destroy();

    bool SetCurrentKeyboard(KAC_KEYBOARD_TYPE eType);
    void SearchString(unsigned short * szString, KAC_RESULTSET *pResultSet);

    void UpdateFreqScore(const char *szUTF8, KAC_RESULTSET *pResultSet = NULL);

    void AddWord(const char *szUTF8, int iFreqScore = KAC_MAX_FREQUENCY_SCORE_VALUE, KAC_WORD_TYPE eType = KAC_WORD_TYPE_USER);
    void DeleteWord(const char *szUTF8);

    KAC_WORD_TYPE AddWordType(const char *szIdentifier);
    void DeleteWordType(const char *szIdentifer);
};

#endif
