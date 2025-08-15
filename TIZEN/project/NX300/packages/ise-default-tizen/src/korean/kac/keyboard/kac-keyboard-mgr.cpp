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

#include "korean/kac/keyboard/kac-keyboard-mgr.h"
#include "korean/kac/keyboard/keyboard-moa/kac-keyboard-moa.h"
#include "korean/kac/keyboard/keyboard-qty/kac-keyboard-qty.h"
#include "korean/kac/keyboard/keyboard-cji/kac-keyboard-cji.h"

CKACKeyboardMgr* CKACKeyboardMgr::sInstance = NULL; /* For singleton */

CKACKeyboardMgr::CKACKeyboardMgr()
{
    /* Set the default keyboard type to MoAKey */
    m_eKeyboardType = KAC_KEYBOARD_TYPE_MOA;

    memset(m_pKeyboards, 0x00, sizeof(m_pKeyboards));
}

CKACKeyboardMgr::~CKACKeyboardMgr()
{
    Destroy();
}

CKACKeyboardMgr*
CKACKeyboardMgr::get_instance()
{
    if (!sInstance) {
        sInstance = new CKACKeyboardMgr();
    }
    return (CKACKeyboardMgr*)sInstance;
}

void CKACKeyboardMgr::Init()
{
    Destroy();

    for(int loop = 0;loop < KAC_KEYBOARD_TYPE_MAX;loop++) {
        m_pKeyboards[loop] = NULL;
        switch(loop) {
            case KAC_KEYBOARD_TYPE_MOA:
                m_pKeyboards[loop] = new CKACKeyboardMOA;
                break;
            case KAC_KEYBOARD_TYPE_QTY:
                m_pKeyboards[loop] = new CKACKeyboardQTY;
                break;
            case KAC_KEYBOARD_TYPE_CJI:
                m_pKeyboards[loop] = new CKACKeyboardCJI;
                break;
        }
    }
}

void CKACKeyboardMgr::Destroy()
{
    for(int loop = 0;loop < KAC_KEYBOARD_TYPE_MAX;loop++) {
        if(m_pKeyboards[loop]) {
            delete m_pKeyboards[loop];
            m_pKeyboards[loop] = NULL;
        }
    }
}

bool CKACKeyboardMgr::SetCurrentKeyboard( KAC_KEYBOARD_TYPE eType )
{
    bool bRet = false;
    if(CHECK_ENUM_VAL(eType, KAC_KEYBOARD_TYPE_MAX)) {
        m_eKeyboardType = eType;
        bRet = true;
    }
    return bRet;
}

CKACKeyboard* CKACKeyboardMgr::GetCurrentKeyboard()
{
    CKACKeyboard *ret = NULL;
    if(CHECK_ENUM_VAL(m_eKeyboardType, KAC_KEYBOARD_TYPE_MAX)) {
        ret = m_pKeyboards[m_eKeyboardType];
    }
    return ret;
}

void CKACKeyboardMgr::UpdateFreqScore( const char *szUTF8, KAC_RESULTSET *pResultSet /*= NULL*/ )
{
    for(int loop = 0;loop < KAC_KEYBOARD_TYPE_MAX;loop++) {
        if(m_pKeyboards[loop]) {
            if(m_pKeyboards[loop]->IsAvailable()) {
                m_pKeyboards[loop]->UpdateFreqScore(szUTF8, pResultSet);
            }
        }
    }
}

void CKACKeyboardMgr::AddWord(const char *szUTF8, int iFreqScore, KAC_WORD_TYPE eType)
{
    for(int loop = 0;loop < KAC_KEYBOARD_TYPE_MAX;loop++) {
        if(m_pKeyboards[loop]) {
            if(m_pKeyboards[loop]->IsAvailable()) {
                m_pKeyboards[loop]->AddWord(szUTF8, iFreqScore, eType);
            }
        }
    }
}

void CKACKeyboardMgr::DeleteWord(KAC_WORD_TYPE eType)
{
    for(int loop = 0;loop < KAC_KEYBOARD_TYPE_MAX;loop++) {
        if(m_pKeyboards[loop]) {
            if(m_pKeyboards[loop]->IsAvailable()) {
                m_pKeyboards[loop]->DeleteWord(eType);
            }
        }
    }
}

void CKACKeyboardMgr::DeleteWord(const char *szUTF8)
{
    for(int loop = 0;loop < KAC_KEYBOARD_TYPE_MAX;loop++) {
        if(m_pKeyboards[loop]) {
            if(m_pKeyboards[loop]->IsAvailable()) {
                m_pKeyboards[loop]->DeleteWord(szUTF8);
            }
        }
    }
}
