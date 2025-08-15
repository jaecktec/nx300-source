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

#include "config.h"
#include "AsyncFileSystemEfl.h"

#if ENABLE(TIZEN_FILE_SYSTEM)

#include "AsyncFileSystemCallbacksEfl.h"
#include "AsyncFileWriterEfl.h"
#include "CrossThreadTask.h"
#include "FileError.h"
#include "FileMetadata.h"
#include "FileSystem.h"
#include "GOwnPtr.h"
#include "LocalFileSystem.h"
#include "SecurityOrigin.h"
#include "WorkerContext.h"
#include "WorkerRunLoop.h"
#include "WorkerThread.h"
#include "dirent.h"
#include "sys/stat.h"
#include "sys/types.h"
#include "time.h"
#include "unistd.h"
#include <wtf/text/CString.h>

namespace WebCore {

static void openFileSystem(ScriptExecutionContext* context, const String& basePath, const String& identifier, AsyncFileSystem::Type type, bool create, PassOwnPtr<AsyncFileSystemCallbacks> callbacks, bool synchronous)
{
    AsyncFileSystem::openFileSystem(basePath, identifier, type, create, AsyncFileSystemCallbacksEfl::create(context, callbacks, synchronous));
}

void LocalFileSystem::readFileSystem(ScriptExecutionContext* context, AsyncFileSystem::Type type, PassOwnPtr<AsyncFileSystemCallbacks> callbacks, bool synchronous)
{
    openFileSystem(context, fileSystemBasePath(), context->securityOrigin()->databaseIdentifier(), type, false, callbacks, synchronous);
}

void LocalFileSystem::requestFileSystem(ScriptExecutionContext* context, AsyncFileSystem::Type type, long long, PassOwnPtr<AsyncFileSystemCallbacks> callbacks, bool synchronous)
{
    openFileSystem(context, fileSystemBasePath(), context->securityOrigin()->databaseIdentifier(), type, true, callbacks, synchronous);
}

bool AsyncFileSystem::isAvailable()
{
    return true;
}

PassOwnPtr<AsyncFileSystem> AsyncFileSystem::create(Type type)
{
    return adoptPtr(new AsyncFileSystemEfl(type));
}

void AsyncFileSystem::openFileSystem(const String& basePath, const String& storageIdentifier, Type type, bool create, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    if (basePath.isEmpty()) {
        callbacks->didFail(FileError::SECURITY_ERR);
        return;
    }

    String typeString = (type == AsyncFileSystem::Persistent) ? "Persistent" : "Temporary";

    String name = storageIdentifier;
    name += ":";
    name += typeString;

    callbacks->didOpenFileSystem(name, AsyncFileSystem::create(type));
}

AsyncFileSystemEfl::AsyncFileSystemEfl(Type type)
    : AsyncFileSystem(type)
    , m_localFileSystemBasePath(LocalFileSystem::localFileSystem().fileSystemBasePath())
{
}

AsyncFileSystemEfl::~AsyncFileSystemEfl()
{
}


void AsyncFileSystemEfl::stop()
{
}

bool AsyncFileSystemEfl::hasPendingActivity()
{
    return false;
}

bool AsyncFileSystemEfl::waitForOperationToComplete()
{
    return m_taskController->waitForTaskToComplete();
}

static void moveAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> helperCallbacks, const String& sourcePath, const String& destinationPath)
{
    if (!fileExists(sourcePath)) {
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
        return;
    }

    if (destinationPath.isEmpty()) {
        helperCallbacks->didFail(FileError::SECURITY_ERR);
        return;
    }

    if (rename(sourcePath.utf8().data(), destinationPath.utf8().data()) == -1)
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
    else
        helperCallbacks->didSucceed();
}

void AsyncFileSystemEfl::move(const String& srcPath, const String& destPath, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String sourceFileSystemPath = virtualPathToFileSystemPath(srcPath);
    String destinationFileSystemPath = virtualPathToFileSystemPath(destPath);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&moveAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), sourceFileSystemPath, destinationFileSystemPath));
}

static void copyAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> helperCallbacks, const String& sourcePath, const String& destinationPath)
{
    if (!fileExists(sourcePath)) {
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
        return;
    }

    if (destinationPath.isEmpty()) {
        helperCallbacks->didFail(FileError::SECURITY_ERR);
        return;
    }

    if (link(sourcePath.utf8().data(), destinationPath.utf8().data()) == -1)
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
    else
        helperCallbacks->didSucceed();
}

void AsyncFileSystemEfl::copy(const String& srcPath, const String& destPath, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String sourceFileSystemPath = virtualPathToFileSystemPath(srcPath);
    String destinationFileSystemPath = virtualPathToFileSystemPath(destPath);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&copyAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), sourceFileSystemPath, destinationFileSystemPath));
}

static void removeAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> helperCallbacks, const String& path)
{
    if (deleteFile(path))
        helperCallbacks->didSucceed();
    else
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
}

void AsyncFileSystemEfl::remove(const String& path, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String fileSystemPath = virtualPathToFileSystemPath(path);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&removeAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), fileSystemPath));
}

static bool removeDirectoryEntries(const String& path)
{
    if (!fileExists(path))
        return false;

    bool result;
    DIR* directory = opendir(path.utf8().data());
    if (!directory)
        return false;

    struct dirent* directoryEntry;
    struct stat buf;
    char absolutePath[1204];

    while ((directoryEntry = readdir(directory))) {
        if (!strcmp(directoryEntry->d_name, ".") || !strcmp(directoryEntry->d_name, ".."))
            continue;

        int size = snprintf(absolutePath, 1024, "%s/%s", path.utf8().data(), directoryEntry->d_name);
        absolutePath[size] = '\0';

        if (lstat(absolutePath, &buf) == -1)
            return false;

        if (S_ISDIR(buf.st_mode))
            result = removeDirectoryEntries(String(absolutePath));
        else
            result = deleteFile(absolutePath);

        if (!result)
            return false;
    }

    closedir(directory);

    return deleteEmptyDirectory(path);
}

static void removeRecursivelyAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> helperCallbacks, const String& path)
{
    if (removeDirectoryEntries(path))
        helperCallbacks->didSucceed();
    else
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
}

void AsyncFileSystemEfl::removeRecursively(const String& path, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String fileSystemPath = virtualPathToFileSystemPath(path);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&removeRecursivelyAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), fileSystemPath));
}

static void readMetadataAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> helperCallbacks, const String& path)
{
    if (!fileExists(path)) {
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
        return;
    }

    struct stat buf;
    FileMetadata metadata;

    if (lstat(path.utf8().data(), &buf) == -1) {
        helperCallbacks->didFail(FileError::NOT_READABLE_ERR);
        return;
    }

    metadata.type = S_ISDIR(buf.st_mode) ? FileMetadata::TypeDirectory : FileMetadata::TypeFile;
    metadata.modificationTime = static_cast<double>(buf.st_mtime);
    metadata.length = static_cast<long long>(buf.st_size);
    metadata.platformPath = path;

    helperCallbacks->didReadMetadata(metadata);
}

void AsyncFileSystemEfl::readMetadata(const String& path, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String fileSystemPath = virtualPathToFileSystemPath(path);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&readMetadataAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), fileSystemPath));
}


static void createFileAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> helperCallbacks, const String& path)
{
    PlatformFileHandle handle;
    handle = openFile(path, OpenForWrite);

    if (handle != invalidPlatformFileHandle) {
        closeFile(handle);
        helperCallbacks->didSucceed();
    } else
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
}

void AsyncFileSystemEfl::createFile(const String& path, bool exclusive, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String fileSystemPath = virtualPathToFileSystemPath(path);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&createFileAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), fileSystemPath));
}

static void createDirectoryAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> helperCallbacks, const String& path)
{
    if (makeAllDirectories(path))
        helperCallbacks->didSucceed();
    else
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
}

void AsyncFileSystemEfl::createDirectory(const String& path, bool exclusive, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String fileSystemPath = virtualPathToFileSystemPath(path);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&createDirectoryAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), fileSystemPath));
}

static void objectExistsAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> helperCallbacks, const String& path, FileMetadata::Type type)
{
    if (!fileExists(path)) {
        helperCallbacks->didFail(FileError::NOT_FOUND_ERR);
        return;
    }

    struct stat buf;
    if (lstat(path.utf8().data(), &buf) == -1) {
        helperCallbacks->didFail(FileError::NOT_READABLE_ERR);
        return;
    }

    if (S_ISDIR(buf.st_mode) && (type !=FileMetadata::TypeDirectory))
        helperCallbacks->didFail(FileError::TYPE_MISMATCH_ERR);
    else if (!S_ISDIR(buf.st_mode) && (type !=FileMetadata::TypeFile))
        helperCallbacks->didFail(FileError::TYPE_MISMATCH_ERR);
    else
        helperCallbacks->didSucceed();
}

void AsyncFileSystemEfl::fileExists(const String& path, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String fileSystemPath = virtualPathToFileSystemPath(path);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&objectExistsAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), fileSystemPath, FileMetadata::TypeFile));
}


void AsyncFileSystemEfl::directoryExists(const String& path, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String fileSystemPath = virtualPathToFileSystemPath(path);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&objectExistsAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), fileSystemPath, FileMetadata::TypeDirectory));
}

static void readDirectoryAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> callbacks, const String& path)
{
    if (!fileExists(path)) {
        callbacks->didFail(FileError::NOT_FOUND_ERR);
        return;
    }

    DIR* directory = opendir(path.utf8().data());
    if (!directory) {
        callbacks->didFail(FileError::NOT_FOUND_ERR);
        return;
    }

    struct dirent* directoryEntry;
    struct stat buf;
    bool isEntryDirectory;
    char absolutePath[1204];

    while ((directoryEntry = readdir(directory))) {
        if (!strcmp(directoryEntry->d_name, ".") || !strcmp(directoryEntry->d_name, ".."))
            continue;

        int size = snprintf(absolutePath, 1024, "%s%s", path.utf8().data(), directoryEntry->d_name);
        absolutePath[size] = '\0';

        if (lstat(absolutePath, &buf) == -1) {
            callbacks->didFail(FileError::NOT_READABLE_ERR);
            return;
        }

        if (S_ISDIR(buf.st_mode))
            isEntryDirectory = true;
        else
            isEntryDirectory = false;

        callbacks->didReadDirectoryEntry(String(directoryEntry->d_name), isEntryDirectory);
    }

    closedir(directory);

    callbacks->didReadDirectoryEntries(false);
}

void AsyncFileSystemEfl::readDirectory(const String& path, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String fileSystemPath = virtualPathToFileSystemPath(path);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&readDirectoryAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), fileSystemPath));
}

static void createWriterAsync(ScriptExecutionContext*, PassOwnPtr<AsyncFileSystemCallbacksEfl> helperCallbacks, AsyncFileWriterClient* client, const String& path, AsyncFileSystemTaskControllerEfl* taskController)
{
    long long fileSize = 0;
    getFileSize(path, fileSize);

    helperCallbacks->didCreateFileWriter(AsyncFileWriterEfl::create(client, path, taskController), fileSize);
}

void AsyncFileSystemEfl::createWriter(AsyncFileWriterClient* client, const String& path, PassOwnPtr<AsyncFileSystemCallbacks> callbacks)
{
    String fileSystemPath = virtualPathToFileSystemPath(path);
    String mode = m_taskController->uniqueMode();
    m_taskController->postTaskToMainThread(createCallbackTask(&createWriterAsync, AsyncFileSystemCallbacksEfl::create(m_taskController.get(), callbacks, mode), AllowCrossThreadAccess(client), fileSystemPath, AllowCrossThreadAccess(m_taskController.get())));
}

void AsyncFileSystemEfl::setTaskController(PassRefPtr<AsyncFileSystemTaskControllerEfl> taskController)
{
    m_taskController = taskController;
}

String AsyncFileSystemEfl::virtualPathToFileSystemPath(const String& virtualPath)
{
    String fileSystemPath = m_localFileSystemBasePath;
    fileSystemPath.append(virtualPath);
    return fileSystemPath;
}

} // namespace WebCore

#endif // ENABLE(FILE_SYSTEM)
