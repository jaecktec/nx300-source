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

#ifndef __KAC_KEYBOARD_H_INCLUDED__
#define __KAC_KEYBOARD_H_INCLUDED__

#include "korean/kac/kac.h"

class CKACKeyboard
{
public:
    CKACKeyboard() {};
    virtual ~CKACKeyboard() {};

public:
    virtual bool IsAvailable() = 0;
    virtual const char* GetKeyboardName() = 0;
    virtual KAC_KEYSEQ DecomposeString(unsigned short *szString) = 0;
    virtual KAC_KEYSEQ DecomposeChoString(unsigned short *szString) = 0;

    virtual void SearchString(unsigned short * szString, KAC_RESULTSET *pResultSet);

    virtual void UpdateFreqScore(const char *szUTF8, KAC_RESULTSET *pResultSet = NULL);

    virtual void AddWord(const char *szUTF8, int iFreqScore, KAC_WORD_TYPE eType = KAC_WORD_TYPE_DEFAULT);
    virtual void DeleteWord(KAC_WORD_TYPE eType);
    virtual void DeleteWord(const char *szUTF8);
};

#endif
