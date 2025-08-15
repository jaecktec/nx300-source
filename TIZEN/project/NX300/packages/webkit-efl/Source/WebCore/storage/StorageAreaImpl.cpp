/*
 * Copyright (C) 2008 Apple Inc. All Rights Reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL APPLE INC. OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 * OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "StorageAreaImpl.h"

#include "Document.h"
#include "ExceptionCode.h"
#include "Frame.h"
#include "Page.h"
#include "SchemeRegistry.h"
#include "SecurityOrigin.h"
#include "Settings.h"
#include "StorageAreaSync.h"
#include "StorageEventDispatcher.h"
#include "StorageMap.h"
#include "StorageSyncManager.h"
#include "StorageTracker.h"
#include <wtf/MainThread.h>

namespace WebCore {

StorageAreaImpl::~StorageAreaImpl()
{
    ASSERT(isMainThread());
}

inline StorageAreaImpl::StorageAreaImpl(StorageType storageType, PassRefPtr<SecurityOrigin> origin, PassRefPtr<StorageSyncManager> syncManager, unsigned quota)
    : m_storageType(storageType)
    , m_securityOrigin(origin)
    , m_storageMap(StorageMap::create(quota))
    , m_storageSyncManager(syncManager)
#ifndef NDEBUG
    , m_isShutdown(false)
#endif
{
    ASSERT(isMainThread());
    ASSERT(m_securityOrigin);
    ASSERT(m_storageMap);
    
    // Accessing the shared global StorageTracker when a StorageArea is created 
    // ensures that the tracker is properly initialized before anyone actually needs to use it.
    StorageTracker::tracker();
}

PassRefPtr<StorageAreaImpl> StorageAreaImpl::create(StorageType storageType, PassRefPtr<SecurityOrigin> origin, PassRefPtr<StorageSyncManager> syncManager, unsigned quota)
{
    RefPtr<StorageAreaImpl> area = adoptRef(new StorageAreaImpl(storageType, origin, syncManager, quota));

    // FIXME: If there's no backing storage for LocalStorage, the default WebKit behavior should be that of private browsing,
    // not silently ignoring it. https://bugs.webkit.org/show_bug.cgi?id=25894
    if (area->m_storageSyncManager) {
        area->m_storageAreaSync = StorageAreaSync::create(area->m_storageSyncManager, area.get(), area->m_securityOrigin->databaseIdentifier());
        ASSERT(area->m_storageAreaSync);
    }

    return area.release();
}

PassRefPtr<StorageAreaImpl> StorageAreaImpl::copy()
{
    ASSERT(!m_isShutdown);
    return adoptRef(new StorageAreaImpl(this));
}

StorageAreaImpl::StorageAreaImpl(StorageAreaImpl* area)
    : m_storageType(area->m_storageType)
    , m_securityOrigin(area->m_securityOrigin)
    , m_storageMap(area->m_storageMap)
    , m_storageSyncManager(area->m_storageSyncManager)
#ifndef NDEBUG
    , m_isShutdown(area->m_isShutdown)
#endif
{
    ASSERT(isMainThread());
    ASSERT(m_securityOrigin);
    ASSERT(m_storageMap);
    ASSERT(!m_isShutdown);
}

bool StorageAreaImpl::disabledByPrivateBrowsingInFrame(const Frame* frame) const
{
#if PLATFORM(CHROMIUM)
    // The frame pointer can be NULL in Chromium since this call is made in a different
    // process from where the Frame object exists.  Luckily, private browseing is
    // implemented differently in Chromium, so it'd never return true anyway.
    ASSERT(!frame);
    return false;
#else
    if (!frame->page())
        return true;
    if (!frame->page()->settings()->privateBrowsingEnabled())
        return false;
    if (m_storageType != LocalStorage)
        return true;
    return !SchemeRegistry::allowsLocalStorageAccessInPrivateBrowsing(frame->document()->securityOrigin()->protocol());
#endif
}

unsigned StorageAreaImpl::length(Frame*) const
{
    ASSERT(!m_isShutdown);
    blockUntilImportComplete();

    return m_storageMap->length();
}

String StorageAreaImpl::key(unsigned index, Frame*) const
{
    ASSERT(!m_isShutdown);
    blockUntilImportComplete();

    return m_storageMap->key(index);
}

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
std::pair<String, bool> StorageAreaImpl::getItem(const String& key) const
#else
String StorageAreaImpl::getItem(const String& key, Frame*) const
#endif
{
    ASSERT(!m_isShutdown);
    blockUntilImportComplete();

    return m_storageMap->getItem(key);
}

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
std::pair<String, bool> StorageAreaImpl::setItem(const String& key, const String& value, ExceptionCode& ec, Frame* frame, bool readOnly)
#else
String StorageAreaImpl::setItem(const String& key, const String& value, ExceptionCode& ec, Frame* frame)
#endif
{
    ASSERT(!m_isShutdown);
    ASSERT(!value.isNull());
    blockUntilImportComplete();

    if (disabledByPrivateBrowsingInFrame(frame)) {
        ec = QUOTA_EXCEEDED_ERR;
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
        return std::make_pair(String(), false);
#else
        return String();
#endif
    }

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    std::pair<String, bool> currentValue = m_storageMap->getItem(key);
    if (!currentValue.first.isNull() && currentValue.second)
    {
        ec = NO_MODIFICATION_ALLOWED_ERR;
        return std::make_pair(String(), false);
    }
#endif

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    std::pair<String, bool> oldValue;
    std::pair<String, bool> newValue = std::make_pair(value, readOnly);
#else
    String oldValue;
#endif
    bool quotaException;
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    RefPtr<StorageMap> newMap = m_storageMap->setItem(key, newValue, oldValue, quotaException);
#else
    RefPtr<StorageMap> newMap = m_storageMap->setItem(key, value, oldValue, quotaException);
#endif
    if (newMap)
        m_storageMap = newMap.release();

    if (quotaException) {
        ec = QUOTA_EXCEEDED_ERR;
        return oldValue;
    }

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    if (oldValue == newValue)
#else
    if (oldValue == value)
#endif
        return oldValue;

    if (m_storageAreaSync)
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
        m_storageAreaSync->scheduleItemForSync(key, newValue);
    StorageEventDispatcher::dispatch(key, oldValue.first, newValue.first, m_storageType, m_securityOrigin.get(), frame);
#else
        m_storageAreaSync->scheduleItemForSync(key, value);
    StorageEventDispatcher::dispatch(key, oldValue, value, m_storageType, m_securityOrigin.get(), frame);
#endif
    return oldValue;
}

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
std::pair<String, bool> StorageAreaImpl::removeItem(const String& key, Frame* frame, ExceptionCode* ec)
#else
String StorageAreaImpl::removeItem(const String& key, Frame* frame)
#endif
{
    ASSERT(!m_isShutdown);
    blockUntilImportComplete();

    if (disabledByPrivateBrowsingInFrame(frame))
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
        return std::make_pair(String(), false);
#else
        return String();
#endif

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    std::pair<String, bool> currentValue = m_storageMap->getItem(key);
    if (!currentValue.first.isNull() && currentValue.second)
    {
       if (ec != NULL)
           *ec = NO_MODIFICATION_ALLOWED_ERR;
       return std::make_pair(String(), false);
    }
#endif

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    std::pair<String, bool> oldValue;
#else
    String oldValue;
#endif
    RefPtr<StorageMap> newMap = m_storageMap->removeItem(key, oldValue);
    if (newMap)
        m_storageMap = newMap.release();

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    if (oldValue.first.isNull())
#else
    if (oldValue.isNull())
#endif
        return oldValue;

    if (m_storageAreaSync)
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
        m_storageAreaSync->scheduleItemForSync(key, std::make_pair(String(), false));
    StorageEventDispatcher::dispatch(key, oldValue.first, String(), m_storageType, m_securityOrigin.get(), frame);
#else
        m_storageAreaSync->scheduleItemForSync(key, String());
    StorageEventDispatcher::dispatch(key, oldValue, String(), m_storageType, m_securityOrigin.get(), frame);
#endif
    return oldValue;
}

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
bool StorageAreaImpl::clear(Frame* frame, bool removeReadOnly)
#else
bool StorageAreaImpl::clear(Frame* frame)
#endif
{
    ASSERT(!m_isShutdown);
    blockUntilImportComplete();

    if (disabledByPrivateBrowsingInFrame(frame))
        return false;

    if (!m_storageMap->length())
        return false;

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
    if (removeReadOnly) {
        unsigned quota = m_storageMap->quota();
        m_storageMap = StorageMap::create(quota);
    } else {
        int numberItemsToRemove = 0;
        for (int i = 0; i < m_storageMap->length(); ++i) {
            std::pair<String, bool> item = m_storageMap->getItem(m_storageMap->key(i));
            if (!item.second) {    // if attribute read only isn't set it will be removed
                std::pair<String, bool> oldValue;
                m_storageMap->removeItem(m_storageMap->key(i), oldValue);
                ++numberItemsToRemove;
            }
        }
        if (!numberItemsToRemove)
            return false;
     }
#else
    unsigned quota = m_storageMap->quota();
    m_storageMap = StorageMap::create(quota);
#endif

    if (m_storageAreaSync)
#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
        m_storageAreaSync->scheduleClear(removeReadOnly);
#else
        m_storageAreaSync->scheduleClear();
#endif
    StorageEventDispatcher::dispatch(String(), String(), String(), m_storageType, m_securityOrigin.get(), frame);
    return true;
}

bool StorageAreaImpl::contains(const String& key, Frame*) const
{
    ASSERT(!m_isShutdown);
    blockUntilImportComplete();

    return m_storageMap->contains(key);
}

#if ENABLE(TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION)
void StorageAreaImpl::importItem(const String& key, const std::pair<String, bool>& value)
#else
void StorageAreaImpl::importItem(const String& key, const String& value)
#endif
{
    ASSERT(!m_isShutdown);
    m_storageMap->importItem(key, value);
}

void StorageAreaImpl::close()
{
    if (m_storageAreaSync)
        m_storageAreaSync->scheduleFinalSync();

#ifndef NDEBUG
    m_isShutdown = true;
#endif
}

void StorageAreaImpl::clearForOriginDeletion()
{
    ASSERT(!m_isShutdown);
    blockUntilImportComplete();
    
    if (m_storageMap->length()) {
        unsigned quota = m_storageMap->quota();
        m_storageMap = StorageMap::create(quota);
    }

    if (m_storageAreaSync) {
        m_storageAreaSync->scheduleClear();
        m_storageAreaSync->scheduleCloseDatabase();
    }
}
    
void StorageAreaImpl::sync()
{
    ASSERT(!m_isShutdown);
    blockUntilImportComplete();
    
    if (m_storageAreaSync)
        m_storageAreaSync->scheduleSync();
}

void StorageAreaImpl::blockUntilImportComplete() const
{
    if (m_storageAreaSync)
        m_storageAreaSync->blockUntilImportComplete();
}

}
