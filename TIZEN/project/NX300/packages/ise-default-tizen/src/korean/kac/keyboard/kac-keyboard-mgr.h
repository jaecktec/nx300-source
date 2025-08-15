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

#ifndef __KAC_KEYBOARD_MGR_H_INCLUDED__
#define __KAC_KEYBOARD_MGR_H_INCLUDED__

#include "korean/kac/kac.h"
#include "korean/kac/keyboard/kac-keyboard.h"

class CKACKeyboardMgr
{
private:
    static CKACKeyboardMgr* sInstance; /* For singleton */
    CKACKeyboardMgr();
public:
    virtual ~CKACKeyboardMgr();
    static CKACKeyboardMgr* get_instance();

public:
    void Init();
    void Destroy();

    bool SetCurrentKeyboard(KAC_KEYBOARD_TYPE eType);
    CKACKeyboard* GetCurrentKeyboard();

    void UpdateFreqScore(const char *szUTF8, KAC_RESULTSET *pResultSet);

    void AddWord(const char *szUTF8, int iFreqScore, KAC_WORD_TYPE eType);
    void DeleteWord(KAC_WORD_TYPE eType);
    void DeleteWord(const char *szUTF8);

private:
    KAC_KEYBOARD_TYPE m_eKeyboardType;
    CKACKeyboard *m_pKeyboards[KAC_KEYBOARD_TYPE_MAX];
};

#endif
