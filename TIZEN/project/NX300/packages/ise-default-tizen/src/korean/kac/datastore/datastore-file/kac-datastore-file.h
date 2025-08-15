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

#ifndef __KAC_DATASTORE_FILE_H_INCLUDED__
#define __KAC_DATASTORE_FILE_H_INCLUDED__

#include "korean/kac/datastore/kac-datastore.h"

class CKACDataStoreFile : public IKACDataStore
{
public:
    CKACDataStoreFile();
    ~CKACDataStoreFile();

public:
    void Init();
    void Destroy();

    virtual void SearchKeySeq(const char *szKeyboardName, KAC_KEYSEQ keyseq, KAC_KEYSEQ choseq, KAC_RESULTSET *pResultSet);
    virtual void UpdateFreqScore(const char *szKeyboardName, KAC_KEYSEQ keyseq, const char *szUTF8, KAC_RESULTSET *pResultSet);

    virtual void AddWord(const char *szKeyboardName,
                        KAC_KEYSEQ keyseq, KAC_KEYSEQ choseq, const char *szUTF8, int iFreqScore, KAC_WORD_TYPE eType);
    virtual void DeleteWord(const char *szKeyboardName, KAC_WORD_TYPE eType);
    virtual void DeleteWord(const char *szKeyboardName, const char *szUTF8);

    KAC_WORD_TYPE AddWordType(const char *szIdentifier);
    virtual KAC_WORD_TYPE DeleteWordType(const char *szIdentifier);
};

#endif
