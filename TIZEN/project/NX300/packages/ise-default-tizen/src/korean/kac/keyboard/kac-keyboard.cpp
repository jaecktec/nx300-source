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

#include "korean/kac/keyboard/kac-keyboard.h"
#include "korean/kac/datastore/kac-datastore-mgr.h"

void CKACKeyboard::SearchString( unsigned short * szString , KAC_RESULTSET *pResultSet)
{
    CKACDataStoreMgr *dbmgr = CKACDataStoreMgr::get_instance();
    KAC_KEYSEQ keyseq = DecomposeString(szString);
    KAC_KEYSEQ choseq = DecomposeChoString(szString);

    if(dbmgr) {
        IKACDataStore *datastore = dbmgr->GetDataStore();
        if(datastore) {
            datastore->SearchKeySeq(GetKeyboardName(), keyseq, choseq, pResultSet);
        }
    }
}

void CKACKeyboard::UpdateFreqScore( const char *szUTF8, KAC_RESULTSET *pResultSet /*= NULL*/ )
{
    CKACDataStoreMgr *dbmgr = CKACDataStoreMgr::get_instance();

    const char *szKeyboardName = GetKeyboardName();
    KAC_STRING unicodestr;
    mbstowcs(unicodestr, szUTF8, KAC_MAX_STRING_LEN);
    unsigned short convertedstr[KAC_MAX_STRING_LEN] = { 0 };
    for(int loop = 0;loop < KAC_MAX_STRING_LEN;loop++) {
        convertedstr[loop] = (unsigned short)(unicodestr[loop]);
    }
    KAC_KEYSEQ keyseq = DecomposeString((unsigned short*)convertedstr);

    if(dbmgr) {
        IKACDataStore *datastore = dbmgr->GetDataStore();
        if(datastore) {
            datastore->UpdateFreqScore(szKeyboardName, keyseq, szUTF8, pResultSet);
        }
    }
}

void CKACKeyboard::AddWord( const char *szUTF8, int iFreqScore, KAC_WORD_TYPE eType )
{
    CKACDataStoreMgr *dbmgr = CKACDataStoreMgr::get_instance();

    const char *szKeyboardName = GetKeyboardName();

    KAC_STRING unicodestr;
    mbstowcs(unicodestr, szUTF8, KAC_MAX_STRING_LEN);
    unsigned short convertedstr[KAC_MAX_STRING_LEN] = { 0 };
    for(int loop = 0;loop < KAC_MAX_STRING_LEN;loop++) {
        convertedstr[loop] = (unsigned short)(unicodestr[loop]);
    }
    KAC_KEYSEQ keyseq = DecomposeString((unsigned short*)convertedstr);
    KAC_KEYSEQ choseq = DecomposeChoString((unsigned short*)convertedstr);

    const char *utf8string = NULL;

    if(dbmgr) {
        IKACDataStore *datastore = dbmgr->GetDataStore();
        if(datastore) {
            datastore->AddWord(szKeyboardName, keyseq, choseq, szUTF8, iFreqScore, eType);
        }
    }
}

void CKACKeyboard::DeleteWord( KAC_WORD_TYPE eType )
{
    CKACDataStoreMgr *dbmgr = CKACDataStoreMgr::get_instance();

    const char *szKeyboardName = GetKeyboardName();

    if(dbmgr) {
        IKACDataStore *datastore = dbmgr->GetDataStore();
        if(datastore) {
            datastore->DeleteWord(szKeyboardName, eType);
        }
    }
}

void CKACKeyboard::DeleteWord( const char *szUTF8 )
{
    CKACDataStoreMgr *dbmgr = CKACDataStoreMgr::get_instance();

    const char *szKeyboardName = GetKeyboardName();

    if(dbmgr) {
        IKACDataStore *datastore = dbmgr->GetDataStore();
        if(datastore) {
            datastore->DeleteWord(szKeyboardName, szUTF8);
        }
    }
}
