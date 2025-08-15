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

#ifndef InstallContentClientEflEfl_h
#define InstallContentClientEflEfl_h

#if ENABLE(TIZEN_INSTALL_CONTENT)
#include "HTMLImageElement.h"
#include "InstallContentClient.h"

#include <wtf/text/CString.h>
#include <wtf/text/WTFString.h>

namespace WebCore {

typedef enum {
    ErrSuccessSave = 0,
    ErrNoCreatedDir = -1,
    ErrCannotAccessedDir = -2,
    ErrNullImage = -3,
    ErrCannotOpenImage = -4,
    ErrFailToWriteImage = -5,
    ErrNoEnoughStorage = -6,
    ErrFailToOpenMI = -7,
    ErrFailToRegisterFile = -8 /* Fail to register content to file manager */
} errorType;

typedef enum {
    StoreNoneType=-1,
    StorePhoneType,
    StoreMMCType,
    StoreSystemType
} storeType;

typedef struct {
    unsigned long available;
    unsigned long size;
} storageSize;

#define SAVE_FILE_BUFFERING_SIZE_5MB (5 * 1024 * 1024)
#define LIB_MI_PATH "/usr/lib/libmedia-utils.so"

class InstallContentClientEfl : public InstallContentClient {

public:
    InstallContentClientEfl(Evas_Object* ewkView);

    virtual void getImageNameFromPath(HTMLImageElement* saveImageElement, const String& imagePath, String& imageName, String& extension);

    virtual int saveImage(const char* imageName);
    virtual void getDefaultDownloadDir(char* path);

    virtual int saveImageToTempDir(const String& imageName, String& filePath);
    virtual int removeImageFromTempDir(const char* filePath);
    virtual int removeTempDir();
    virtual void setHTMLImageElement(HTMLImageElement* saveImageElement) { m_saveImageElement = saveImageElement; }
    virtual void setSaveImageExtension(String& extension) { m_saveImageExtension = extension; }

private:
    void getStorageType(int *type);
    void getAvailableMemory(storeType storageType, storageSize *availableMemory);
    bool checkEnoughStorage(unsigned long fileSize);

    bool copyFile(char* src, char* desc);
    int registerContentToFileManager(const String& filePath, unsigned long fileSize);

    HTMLImageElement* m_saveImageElement;
    String m_saveImageExtension;
    Evas_Object* m_view;
};

}
#endif
#endif // InstallContentClientEflEfl_h
