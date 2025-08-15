/*
 * Copyright (C) 2009-2010 Samsung Electronics
 *
 * All rights reserved.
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
 * THIS SOFTWARE IS PROVIDED BY APPLE COMPUTER, INC. ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL APPLE COMPUTER, INC. OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 * OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
#include "config.h"

#if ENABLE(TIZEN_INSTALL_CONTENT)
#include "InstallContentClientEfl.h"

#include "CachedImage.h"
#include "Image.h"
#include "SharedBuffer.h"
#include "ewk_private.h"

#include <dirent.h>
#include <dlfcn.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/vfs.h>
#include <vconf-keys.h>
#include <vconf.h>
#include <wtf/text/CString.h>
#include <wtf/text/WTFString.h>

typedef int (*register_file)(const char*);

const char* Unknown = "Unknown";
const char* imageExtensionJpeg = "jpg";
const char* imageExtensionJpegUpper = "JPG";
const char* imageExtensionJpeg1 = "jpeg";
const char* imageExtensionPng = "png";
const char* imageExtensionPngUpper = "Png";
const char* imageExtensionGif = "gif";
const char* imageExtensionGifUpper = "GIF";
const char* imageExtensionBmp = "bmp";
const char* imageExtensionBmpUpper = "BMP";

const char* tempSavePath = "/opt/apps/com.samsung.browser/data/temp";

const char* PHONE_STORAGE_PATH = "/opt/media/Downloads";
const char* MMC_STORAGE_PATH = "/opt/storage/sdcard/Downloads";

namespace WebCore {

InstallContentClientEfl::InstallContentClientEfl(Evas_Object* ewkView)
    : m_view(ewkView)
{
}

int InstallContentClientEfl::saveImage(const char* imageName)
{
    String fileName;
    String candidateImagePath;
    String candidateImageName;
    unsigned imageNameLength;
    char saveDir[255] = {0, };

    candidateImageName = String::fromUTF8(imageName);
    imageNameLength = candidateImageName.length();
    getDefaultDownloadDir((char*)saveDir);

    unsigned i = 1;
    while (1) {
        candidateImagePath = String((char*)saveDir) + String("/") + candidateImageName + String(".") + m_saveImageExtension;

        if (!access(candidateImagePath.utf8().data(), R_OK | W_OK)) {
            candidateImageName.replace(imageNameLength, 10, "-" + String::number(i));
            i++;
        } else {
            fileName = candidateImageName + String(".") + m_saveImageExtension;
            break;
        }
    }

    String saveImagePath = String((char*)saveDir) + String("/") + fileName;

    unsigned long fileSize;
    if (m_saveImageElement)
        fileSize = m_saveImageElement->cachedImage()->image()->decodedSize();
    else
        return ErrNullImage;

    if (access((char*)saveDir, R_OK | W_OK)) {
        if (mkdir((char*)saveDir, S_IRWXU | S_IRWXG | S_IRWXO)) {
            LOG_ERROR("%s directory cannot be created.", (char*)saveDir);
            return ErrNoCreatedDir;
        }
    } else
        LOG_ERROR("%s directory cannot be access.", (char*)saveDir);

    if (!m_saveImageElement->cachedImage() || !m_saveImageElement->cachedImage()->image()
        || m_saveImageElement->cachedImage()->image()->isNull() || !m_saveImageElement->cachedImage()->image()->data())
        return ErrNullImage;

    SharedBuffer* sharedBuffer = m_saveImageElement->cachedImage()->image()->data();

    FILE* imageFile = fopen(saveImagePath.utf8().data(), "w");
    if (!imageFile) {
        LOG_ERROR("%s file cannot be opened to write.\n", saveImagePath.utf8().data());
        return ErrFailToWriteImage;
    }

    const char *segment;
    unsigned pos = 0;
    while (unsigned length = sharedBuffer->getSomeData(segment, pos)) {
        if (length != fwrite(segment, sizeof(char), length, imageFile)) {
            LOG_ERROR("%s fail to write file.\n", saveImagePath.utf8().data());
            break;
        }
        pos += length;
    }
    fclose(imageFile);

    int result = registerContentToFileManager(fileName, fileSize);

    return result;
}

int InstallContentClientEfl::saveImageToTempDir(const String& imageName, String& filePath)
{
    String fileName;
    String candidateImagePath;
    String candidateImageName;
    unsigned imageNameLength;
    char saveDir[255] = {0, };

    candidateImageName = String::fromUTF8(imageName.utf8().data());
    imageNameLength = candidateImageName.length();
    strncpy(saveDir, tempSavePath, strlen(tempSavePath));

    unsigned i = 1;
    while (1) {
        candidateImagePath = String((char*)saveDir) + String("/") + candidateImageName + String(".") + m_saveImageExtension;

        if (!access(candidateImagePath.utf8().data(), R_OK | W_OK)) {
            candidateImageName.replace(imageNameLength, 10, "-" + String::number(i));
            i++;
        } else {
            fileName = candidateImageName + String(".") + m_saveImageExtension;
            break;
        }
    }

    String saveImagePath = String(saveDir) + String("/") + fileName;

    unsigned long fileSize;
    if (m_saveImageElement)
        fileSize = m_saveImageElement->cachedImage()->image()->decodedSize();
    else
        return ErrNullImage;

    if (access((char*)saveDir, F_OK)) {
        if (mkdir((char*)saveDir, S_IRWXU)) {
            LOG_ERROR("%s directory cannot be created.\n", (char*)saveDir);
            return ErrNoCreatedDir;
        }
    } else
        LOG_ERROR("%s directory is already created.\n", (char*)saveDir);

    if (!m_saveImageElement->cachedImage() || !m_saveImageElement->cachedImage()->image()
        || m_saveImageElement->cachedImage()->image()->isNull() || !m_saveImageElement->cachedImage()->image()->data())
        return ErrNullImage;

    SharedBuffer* sharedBuffer = m_saveImageElement->cachedImage()->image()->data();

    FILE* imageFile = fopen(saveImagePath.utf8().data(), "w");
    if (!imageFile) {
        LOG_ERROR("%s file cannot be opened to write.\n", saveImagePath.utf8().data());
        return ErrFailToWriteImage;
    }

    const char *segment;
    unsigned pos = 0;
    while (unsigned length = sharedBuffer->getSomeData(segment, pos)) {
        if (length != fwrite(segment, sizeof(char), length, imageFile)) {
            LOG_ERROR("%s fail to write file.\n", saveImagePath.utf8().data());
            break;
        }
        pos += length;
    }
    fclose(imageFile);

    filePath = saveImagePath;
    return 0;
}

int InstallContentClientEfl::removeImageFromTempDir(const char* fileName)
{
    String saveImagePath = String(tempSavePath) + String("/") + fileName;
    return unlink(saveImagePath.utf8().data());
}

int InstallContentClientEfl::removeTempDir()
{
    int ret = 0;
    char saveDir[255] = {0, };
    strncpy(saveDir, tempSavePath, strlen(tempSavePath));

    if (!access((char*)saveDir, F_OK)) {
        struct dirent *item;
        DIR* dp;

        dp = opendir((char*)saveDir);
        String saveDirTmp;
        if (dp) {
            for ( ; ; ) {
                saveDirTmp = String(saveDir) + String("/");

                item = readdir(dp);
                if (!item)
                    break;
                saveDirTmp = String(saveDir) + String("/") + String(item->d_name);
                unlink(saveDirTmp.utf8().data());
            }
            closedir(dp);
        }
        rmdir(saveDir);
    } else
        LOG_ERROR("There is no directory : dir = %s \n", saveDir);

    return ret;
}

int InstallContentClientEfl::registerContentToFileManager(const String& filePath, unsigned long fileSize)
{
    void* handle = 0;
    char defaultDir[255] = {0, };

    register_file mediaUtilsRegisterFile = 0;
    LOG_ERROR("filePath = %s, fileSize = %lu \n", filePath.utf8().data(), fileSize);

    if (!checkEnoughStorage(fileSize)) {
        LOG_ERROR("There are no space");
        return ErrNoEnoughStorage;
    }

    handle = dlopen(LIB_MI_PATH, RTLD_LAZY);
    if (!handle) {
        LOG_ERROR("dlopen error \n");
        return ErrFailToOpenMI;
    }

    mediaUtilsRegisterFile = (register_file) dlsym(handle, "media_file_register");


    if (dlerror() || !mediaUtilsRegisterFile) {
        LOG_ERROR("dlsym error \n");
        return ErrFailToOpenMI;
    }

    getDefaultDownloadDir((char*) defaultDir);

    String installPath = String(defaultDir) + "/" + filePath;

    LOG_ERROR("InstallPath = %s", installPath.utf8().data());
    int ret = mediaUtilsRegisterFile(installPath.utf8().data());

    if (handle)
        dlclose(handle);

    if (ret != ErrSuccessSave)
        return ErrFailToRegisterFile;

    return ErrSuccessSave;
}

void InstallContentClientEfl::getDefaultDownloadDir(char* path)
{
    void* handle = 0;
    int type;

    if (!path)
        return;

    handle = dlopen(LIB_MI_PATH, RTLD_LAZY);
    if (!handle)
        return;

    getStorageType(&type);

    if (type == StoreMMCType)
        strncpy(path, MMC_STORAGE_PATH, strlen(PHONE_STORAGE_PATH));
    else
        strncpy(path, PHONE_STORAGE_PATH, strlen(MMC_STORAGE_PATH));

    LOG_ERROR("DefaultDownloadDir = %s", path);

    if (handle)
        dlclose(handle);
}

bool InstallContentClientEfl::copyFile(char* src, char*dest)
{
#if 0
        FILE* fs = 0;
        FILE* fd = 0;
        int freadnum = 0;
        int fwritenum = 0;
        char buff[4096] = {0, };

        /* open files to copy */
        fs = fopen(src, "rb");
        if (!fs) {
            LOG_ERROR("Fail to open src file : %s", strerror(errno));
            return false;
        }

        fd = fopen(dest, "wb");
        if (!fd) {
            LOG_ERROR("Fail to open dest file : %s", strerror(errno));
            fclose(fs);
            return false;
        }

        /* actual copy */
        while (!feof(fs)) {
            memset(buff, 0x00, 4096);
            freadnum = fread(buff, sizeof(char), sizeof(buff), fs);
            if (freadnum > 0) {
                fwritenum = fwrite(buff, sizeof(char), freadnum, fd);
                if (fwritenum <= 0) {
                    LOG_ERROR("written = %d", fwritenum);
                    break;
                }
            } else {
                LOG_ERROR("read = %d", freadnum);
                break;
           }
        }

        fflush(fd);
        fsync(fileno(fd));
        fclose(fd);
        fclose(fs);
#endif
    return true;
}

void InstallContentClientEfl::getStorageType(int *type)
{
    int value;

    if (!type) {
        LOG_ERROR("ERR_CONF_FAIL");
        return;
    }

    if (vconf_get_int(VCONFKEY_SETAPPL_DEFAULT_MEM_WAP_INT, &value)) {
        LOG_ERROR("ERR_CONF_FAIL");
        return;
    }

    switch (value) {
    case SETTING_DEF_MEMORY_PHONE:
        LOG_ERROR("Storage set - StorePhoneType \n");
        *type = StorePhoneType;
        break;
    case SETTING_DEF_MEMORY_MMC:
        *type = StoreMMCType;
        LOG_ERROR("Storage set - StoreMMCType \n");
        break;
    case SETTING_DEF_MEMORY_MAX:
        *type = StoreSystemType;
        LOG_ERROR("Storage set - StoreSystemType \n");
        break;
    default:
        LOG_ERROR("ERR_CONF_FAIL \n");
        break;
    }
}

bool InstallContentClientEfl::checkEnoughStorage(unsigned long fileSize)
{
    int type;
    storageSize availMemory = {0, 0};

    getStorageType(&type);

    if (type == StorePhoneType) {
        getAvailableMemory(StorePhoneType, &availMemory);

        if (availMemory.size <= 0)
            return false;

        if (availMemory.available < ((fileSize + SAVE_FILE_BUFFERING_SIZE_5MB) / availMemory.size)) /* 5MB buffering */
            return false;
    } else if (type == StoreMMCType) {
        getAvailableMemory(StoreMMCType, &availMemory);

        if (availMemory.size <= 0)
            return false;

        if (availMemory.available < ((fileSize + SAVE_FILE_BUFFERING_SIZE_5MB) / availMemory.size)) /* 5MB buffering */
            return false;
    }

    return true;
}

void InstallContentClientEfl::getAvailableMemory(storeType storageType, storageSize *availableMemory)
{
    int ret;
    char defaultDownloadPath[256];
    struct statfs fileSysInfo = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    if (storageType != StorePhoneType && storageType != StoreMMCType) {
        LOG_ERROR("Invalid storage type");
        return;
    }

    memset(defaultDownloadPath, 0x00, 256);
    getDefaultDownloadDir((char*)defaultDownloadPath);

    if (storageType == StorePhoneType) {
        if (defaultDownloadPath)
            ret = statfs(defaultDownloadPath, &fileSysInfo);
    } else if (storageType == StoreMMCType) {
        if (defaultDownloadPath)
            ret = statfs(defaultDownloadPath, &fileSysInfo);
        else
            return;
    } else {
        LOG_ERROR("Invaild storage type - [%d]", storageType);
        return;
    }

    if (ret) {
        LOG_ERROR("Phone file path :statfs error - [%d]", ret);
        return;
    }

    availableMemory->available= fileSysInfo.f_bavail;
    availableMemory->size= fileSysInfo.f_bsize;
    LOG_ERROR("Memory type : %d", storageType);
    LOG_ERROR("Available Memory(f_bavail) : %lu", fileSysInfo.f_bavail);
    LOG_ERROR("Available Memory(f_bsize) : %d", fileSysInfo.f_bsize);
    LOG_ERROR("Available Memory(kbytes) : %lu", (fileSysInfo.f_bavail / 1024) * fileSysInfo.f_bsize);
}

void InstallContentClientEfl::getImageNameFromPath(HTMLImageElement* saveImageElement, const String& imagePath, String& imageName, String& extension)
{
    if (imagePath.startsWith("data:image/")) {
        String removedPrefixUrl = imagePath.substring(strlen("data:image/"));
        int semicolonPosition = removedPrefixUrl.find(';');
        extension = removedPrefixUrl.substring(0, semicolonPosition);
        imageName = String(Unknown);
    } else {
        int dotPos;
        int endPos;
        int lastDivPos;
        String url;
        String lastComponent;

        endPos = imagePath.length();
        lastDivPos = imagePath.reverseFind('/');
        lastComponent = imagePath.substring(lastDivPos + 1, endPos);

        if (lastComponent.find('.') != notFound) {
            String tempLastComponent;
            String tempExtension;
            String tempFileName;
            int extensionEndPos = 0;

            tempLastComponent = lastComponent;
            do {
                dotPos = tempLastComponent.find('.');
                imageName = tempLastComponent.substring(0, dotPos);
                // Image url sometimes doesn't have image name. For example, "http://xxxx/.jpg?xxx
                // In that case, we add "No-Name" image name.
                if (dotPos == 0 && imageName.length() == 0)
                    imageName = "No-Name";

                tempExtension = tempLastComponent.substring(dotPos + 1, 4);
                if (!strcmp(tempExtension.utf8().data(), imageExtensionJpeg1))
                    extensionEndPos = 4;
                else
                    extensionEndPos = 3;

                extension = tempLastComponent.substring(dotPos + 1, extensionEndPos);
                // Downcase image extension. If image extesion has upper case, we change it with lower case.
                extension = extension.lower();
                endPos = tempLastComponent.length();
                tempLastComponent = tempLastComponent.substring(dotPos + extensionEndPos, endPos);

                // Monitor if tempLastComponent is exist. To prevent infinite loop.
                if (tempLastComponent.length() <= 0 || dotPos == -1) {
                    extension = String("");
                    imageName = lastComponent;
                    LOG_ERROR("There is no image name. So, use original name");
                    return;
                }

            } while (strcmp(extension.utf8().data(), imageExtensionJpeg)
                     && strcmp(extension.utf8().data(), imageExtensionJpeg1)
                     && strcmp(extension.utf8().data(), imageExtensionGif)
                     && strcmp(extension.utf8().data(), imageExtensionBmp)
                     && strcmp(extension.utf8().data(), imageExtensionPng));

            unsigned int maxPos = 0;
            unsigned int pos = 0;

            // In URL Encoding Spec, below characters are reserved. So, the characters can be appended to file extension.
            if ((pos = imageName.reverseFind('&')) != notFound)
                if (pos > maxPos)
                    maxPos = pos;
            if ((pos = imageName.reverseFind('$')) != notFound)
                if (pos > maxPos)
                    maxPos = pos;
            if ((pos = imageName.reverseFind('+')) != notFound)
                if (pos > maxPos)
                    maxPos = pos;
            if ((pos = imageName.reverseFind(',')) != notFound)
                if (pos > maxPos)
                    maxPos = pos;
            if ((pos = imageName.reverseFind(':')) != notFound)
                if (pos > maxPos)
                    maxPos = pos;
            if ((pos = imageName.reverseFind(';')) != notFound)
                if (pos > maxPos)
                    maxPos = pos;
            if ((pos = imageName.reverseFind('=')) != notFound)
                if (pos > maxPos)
                    maxPos = pos;
            if ((pos = imageName.reverseFind('?')) != notFound)
                if (pos > maxPos)
                    maxPos = pos;
            if ((pos = imageName.reverseFind('@')) != notFound)
                if (pos > maxPos)
                    maxPos = pos;

            if (maxPos > 0)
                tempFileName = imageName.substring(maxPos + 1, imageName.length());
            else
                tempFileName = imageName;

            imageName = decodeURLEscapeSequences(tempFileName);
        } else if (!lastComponent.isEmpty() && (lastComponent.find('.') == notFound)) {
            Image* targetImage = saveImageElement->cachedImage()->image();
            extension = targetImage->filenameExtension();
            imageName = lastComponent;
        } else {
            LOG_ERROR("Cannot find file extension. So, image name is set to Unknown.\n");
            extension = String("");
            imageName = String(Unknown);
        }
    }
}
}
#endif
