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

#include "korean/kac/datastore/datastore-file/kac-datastore-file.h"


CKACDataStoreFile::CKACDataStoreFile()
{

}

CKACDataStoreFile::~CKACDataStoreFile()
{

}

void CKACDataStoreFile::Init()
{

}

void CKACDataStoreFile::Destroy()
{

}

void CKACDataStoreFile::SearchKeySeq( const char *szKeyboardName, KAC_KEYSEQ keyseq, KAC_KEYSEQ choseq, KAC_RESULTSET *pResultSet )
{

}

void CKACDataStoreFile::UpdateFreqScore(const char *szKeyboardName,
                                        KAC_KEYSEQ keyseq, const char *szUTF8, KAC_RESULTSET *pResultSet)
{

}

void CKACDataStoreFile::AddWord( const char *szKeyboardName,
                                KAC_KEYSEQ keyseq, KAC_KEYSEQ choseq, const char *szUTF8, int iFreqScore, KAC_WORD_TYPE eType )
{

}

void CKACDataStoreFile::DeleteWord( const char *szKeyboardName, KAC_WORD_TYPE eType )
{

}

void CKACDataStoreFile::DeleteWord( const char *szKeyboardName, const char *szUTF8 )
{

}

KAC_WORD_TYPE CKACDataStoreFile::AddWordType(const char *szIdentifier)
{
    KAC_WORD_TYPE eRet = KAC_WORD_TYPE_PREDEFINED_MAX;

    return eRet;
}

KAC_WORD_TYPE CKACDataStoreFile::DeleteWordType( const char *szIdentifier )
{

}
