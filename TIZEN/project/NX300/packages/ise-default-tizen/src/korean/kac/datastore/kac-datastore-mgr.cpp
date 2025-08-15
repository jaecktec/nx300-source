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

#include "korean/kac/datastore/kac-datastore-mgr.h"

#include "korean/kac/datastore/datastore-file/kac-datastore-file.h"
#include "korean/kac/datastore/datastore-sqlite3/kac-datastore-sqlite3.h"

CKACDataStoreMgr* CKACDataStoreMgr::sInstance = NULL; /* For singleton */

CKACDataStoreMgr::CKACDataStoreMgr()
{
    m_pDataStore = NULL;
}

CKACDataStoreMgr::~CKACDataStoreMgr()
{
    Destroy();
}

CKACDataStoreMgr*
CKACDataStoreMgr::get_instance()
{
    if (!sInstance) {
        sInstance = new CKACDataStoreMgr();
    }
    return (CKACDataStoreMgr*)sInstance;
}


void CKACDataStoreMgr::Init()
{
    Destroy();

    switch(_kac_default_datastore_type) {
        case KAC_DATASTORE_TYPE_SQLITE3 :
            m_pDataStore = new CKACDataStoreSQLite3;
            break;
        case KAC_DATASTORE_TYPE_FILE :
            m_pDataStore = new CKACDataStoreFile;
            break;
    }
    if(m_pDataStore) {
        m_pDataStore->Init();
    }
}

void CKACDataStoreMgr::Destroy()
{
    if(m_pDataStore) {
        m_pDataStore->Destroy();
        delete m_pDataStore;
    }
    m_pDataStore = NULL;
}

IKACDataStore* CKACDataStoreMgr::GetDataStore()
{
    return m_pDataStore;
}
