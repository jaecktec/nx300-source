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

#include "korean/kac/kac-core.h"
#include "korean/kac/datastore/kac-datastore-mgr.h"
#include "korean/kac/keyboard/kac-keyboard-mgr.h"

CKACCore::CKACCore()
{
    /* Make sure initialization routine gets called when created */
    Init();
}

CKACCore::~CKACCore()
{
    /* Make sure finalization routine gets called when destroyed */
    Destroy();
}

void CKACCore::Init()
{
    CKACDataStoreMgr *dsmgr = CKACDataStoreMgr::get_instance();
    if(dsmgr) {
        dsmgr->Init();
    }
    CKACKeyboardMgr *kbdmgr = CKACKeyboardMgr::get_instance();
    if(kbdmgr) {
        kbdmgr->Init();
    }
}

void CKACCore::Destroy()
{
    CKACDataStoreMgr *dsmgr = CKACDataStoreMgr::get_instance();
    if(dsmgr) {
        dsmgr->Destroy();
    }
    CKACKeyboardMgr *kbdmgr = CKACKeyboardMgr::get_instance();
    if(kbdmgr) {
        kbdmgr->Destroy();
    }
}

bool CKACCore::SetCurrentKeyboard( KAC_KEYBOARD_TYPE eType )
{
    CKACKeyboardMgr *kbdmgr = CKACKeyboardMgr::get_instance();
    if(kbdmgr) {
        kbdmgr->SetCurrentKeyboard(eType);
    }
}

void CKACCore::SearchString( unsigned short *szString, KAC_RESULTSET *pResultSet)
{
    CKACKeyboardMgr *kbdmgr = CKACKeyboardMgr::get_instance();
    if(kbdmgr) {
        CKACKeyboard *pKeyboard = kbdmgr->GetCurrentKeyboard();
        if(pKeyboard) {
            pKeyboard->SearchString(szString, pResultSet);
        }
    }
}

void CKACCore::UpdateFreqScore( const char *szUTF8, KAC_RESULTSET *pResultSet /*= NULL*/ )
{
    CKACKeyboardMgr *kbdmgr = CKACKeyboardMgr::get_instance();
    if(kbdmgr && szUTF8) {
        kbdmgr->UpdateFreqScore(szUTF8, pResultSet);
    }
}

void CKACCore::AddWord( const char *szUTF8, int iFreqScore, KAC_WORD_TYPE eType /*= KAC_WORD_TYPE_DEFAULT*/ )
{
    CKACKeyboardMgr *kbdmgr = CKACKeyboardMgr::get_instance();
    if(kbdmgr && szUTF8) {
        if(strlen(szUTF8) < KAC_MAX_STRING_LEN) {
            kbdmgr->AddWord(szUTF8, iFreqScore, eType);
        } else {
            LOGD("Skipping long word : %s\n", szUTF8);
        }
    }
}

void CKACCore::DeleteWord( const char *szUTF8 )
{
    CKACKeyboardMgr *kbdmgr = CKACKeyboardMgr::get_instance();
    if(kbdmgr) {
        kbdmgr->DeleteWord(szUTF8);
    }
}

KAC_WORD_TYPE CKACCore::AddWordType( const char *szIdentifier )
{
    KAC_WORD_TYPE eRet = KAC_WORD_TYPE_PREDEFINED_MAX;
    CKACDataStoreMgr *dbmgr = CKACDataStoreMgr::get_instance();
    if(dbmgr) {
        IKACDataStore *datastore = dbmgr->GetDataStore();
        if(datastore) {
            eRet = datastore->AddWordType(szIdentifier);
        }
    }

    return eRet;
}

void CKACCore::DeleteWordType( const char *szIdentifier )
{
    KAC_WORD_TYPE eWordType = KAC_WORD_TYPE_PREDEFINED_MAX;
    CKACKeyboardMgr *kbdmgr = CKACKeyboardMgr::get_instance();
    CKACDataStoreMgr *dbmgr = CKACDataStoreMgr::get_instance();
    if(kbdmgr && dbmgr) {
        IKACDataStore *datastore = dbmgr->GetDataStore();
        if(datastore) {
            eWordType = datastore->DeleteWordType(szIdentifier);
        }

        if(eWordType != KAC_WORD_TYPE_PREDEFINED_MAX) {
            kbdmgr->DeleteWord(eWordType);
        }
    }
}
