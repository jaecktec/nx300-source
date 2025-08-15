/*
 * Copyright (C) 2011 Samsung Electronics
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 *
 */

#ifndef AsyncFileSystemCallbacksEfl_h
#define AsyncFileSystemCallbacksEfl_h

#if ENABLE(TIZEN_FILE_SYSTEM)

#include "AsyncFileSystemCallbacks.h"
#include "AsyncFileSystemTaskControllerEfl.h"
#include "ScriptExecutionContext.h"
#include <wtf/PassOwnPtr.h>

namespace WebCore {

class AsyncFileSystemCallbacksEfl : public AsyncFileSystemCallbacks {
public:
    static PassOwnPtr<AsyncFileSystemCallbacksEfl> create(ScriptExecutionContext* context, PassOwnPtr<AsyncFileSystemCallbacks> callbacks, bool synchronous)
    {
        return adoptPtr(new AsyncFileSystemCallbacksEfl(context, callbacks, synchronous));
    }

    static PassOwnPtr<AsyncFileSystemCallbacksEfl> create(AsyncFileSystemTaskControllerEfl* taskController, PassOwnPtr<AsyncFileSystemCallbacks> callbacks, const String& mode)
    {
        return adoptPtr(new AsyncFileSystemCallbacksEfl(taskController, callbacks, mode));
    }


    virtual void didSucceed();
    virtual void didOpenFileSystem(const String& name, PassOwnPtr<AsyncFileSystem>);
    virtual void didReadMetadata(const FileMetadata&);
    virtual void didReadDirectoryEntry(const String& name, bool isDirectory);
    virtual void didReadDirectoryEntries(bool hasMore);
    virtual void didCreateFileWriter(PassOwnPtr<AsyncFileWriter>, long long length);
    virtual void didFail(int code);

private:
    AsyncFileSystemCallbacksEfl(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacks>, bool);
    AsyncFileSystemCallbacksEfl(AsyncFileSystemTaskControllerEfl*, PassOwnPtr<AsyncFileSystemCallbacks>, const String&);

    RefPtr<AsyncFileSystemTaskControllerEfl> m_taskController;
    OwnPtr<AsyncFileSystemCallbacks> m_callbacks;
    bool m_synchronous;
    String m_taskMode;

    struct DirectoryEntry {
        String name;
        bool isDirectory;

        DirectoryEntry() : isDirectory(false) { }
    };

    Vector<DirectoryEntry> m_directoryEntries;
};

} // namespace

#endif // ENABLE(FILE_SYSTEM)

#endif // AsyncFileSystemCallbacksEfl_h

