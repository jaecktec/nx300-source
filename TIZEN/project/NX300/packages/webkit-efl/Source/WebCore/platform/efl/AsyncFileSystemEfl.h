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

#ifndef AsyncFileSystemEfl_h
#define AsyncFileSystemEfl_h

#if ENABLE(TIZEN_FILE_SYSTEM)

#include "AsyncFileSystem.h"

#include "AsyncFileSystemTaskControllerEfl.h"
#include "ScriptExecutionContext.h"

namespace WebCore {

class AsyncFileSystemEfl : public AsyncFileSystem {
public:
    AsyncFileSystemEfl(Type);
    ~AsyncFileSystemEfl();

    void stop();
    bool hasPendingActivity();
    bool waitForOperationToComplete();

    void move(const String& srcPath, const String& destPath, PassOwnPtr<AsyncFileSystemCallbacks>);
    void copy(const String& srcPath, const String& destPath, PassOwnPtr<AsyncFileSystemCallbacks>);
    void remove(const String& path, PassOwnPtr<AsyncFileSystemCallbacks>);
    void removeRecursively(const String& path, PassOwnPtr<AsyncFileSystemCallbacks>);
    void readMetadata(const String& path, PassOwnPtr<AsyncFileSystemCallbacks>);
    void createFile(const String& path, bool exclusive, PassOwnPtr<AsyncFileSystemCallbacks>);
    void createDirectory(const String& path, bool exclusive, PassOwnPtr<AsyncFileSystemCallbacks>);
    void fileExists(const String& path, PassOwnPtr<AsyncFileSystemCallbacks>);
    void directoryExists(const String& path, PassOwnPtr<AsyncFileSystemCallbacks>);
    void readDirectory(const String& path, PassOwnPtr<AsyncFileSystemCallbacks>);
    void createWriter(AsyncFileWriterClient*, const String& path, PassOwnPtr<AsyncFileSystemCallbacks>);

    void setTaskController(PassRefPtr<AsyncFileSystemTaskControllerEfl>);

private:
    String virtualPathToFileSystemPath(const String&);
    String m_localFileSystemBasePath;

    RefPtr<AsyncFileSystemTaskControllerEfl> m_taskController;
};

}

#endif // ENABLE(FILE_SYSTEM)

#endif // AsyncFileSystemEfl_h

