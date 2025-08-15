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

#ifndef __KAC_DATASTORE_MGR_H_INCLUDED__
#define __KAC_DATASTORE_MGR_H_INCLUDED__

#include "korean/kac/kac.h"
#include "korean/kac/datastore/kac-datastore.h"

class CKACDataStoreMgr
{
private:
    static CKACDataStoreMgr* sInstance; /* For singleton */
    CKACDataStoreMgr();
public:
    virtual ~CKACDataStoreMgr();
    static CKACDataStoreMgr* get_instance();

public:
    void Init();
    void Destroy();

    IKACDataStore* GetDataStore();

private:
    IKACDataStore *m_pDataStore;
};

#endif
