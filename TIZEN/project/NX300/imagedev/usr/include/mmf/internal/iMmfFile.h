/**
 * @file    iMmfFile.h
 * @brief   Multimedia Framework File Abstraction Class Interface
 *
 * @author  Waikhom Bimolchand Singh (b.waikhom@samsung.com)
 *
 * <B><I>
 * Copyright 2009 by DSC Development Center, SDIC, Co., LTD.,
 * 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyeonggi-Do, Korea 443-742
 * All rights reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Digital Imaging Co., LTD. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung.</I></B>
 */

#include <MmfCommon.h>

#ifndef _I_MMF_FILE_H_
#define _I_MMF_FILE_H_

enum { 
	WR_BUF_MODE,
	WR_DIRECT_MODE
};


class iMmfFile {
public:
    enum { 
        OF_MAKE  = 0,  //!< OF_MAKE = _O_CREATE | _O_TRUNC | _O_BINARY 
        OF_RDONLY = 1, //!< OF_RDONLY = _O_RDONLY | _O_BINARY 
        OF_WRONLY = 2, //!< OF_WRONLY = _O_WRONLY | _O_BINARY 
        OF_RDWR = 3    //!< OF_RDWR = _O_CREATE | _O_RDWR | _O_BINARY 
    };

    enum {
        POS_BEGIN   = 0, //!< Beginning of the file
        POS_CURRENT = 1, //!< Current position in the file
        POS_END     = 2  //!< End of the file
    };

    virtual ~iMmfFile() {};

    static iMmfFile *Create(char *fileName, int flag, int mode = WR_DIRECT_MODE);
    static void Destroy(iMmfFile *pFile);

    virtual long Read(void *ptr, long size) = 0;
    virtual long Write(void *ptr, long size) = 0;
    virtual tInt64 Seek(tInt64 offset, int whence) = 0;
    virtual tInt64 Tell() = 0;
    virtual int Flush() = 0;
    virtual tInt64 GetSize() = 0;

protected:
private:
    virtual int Open(char *fileName, int flag) = 0;
    virtual int Close() = 0;
};

#endif /* _I_MMF_FILE_H_ */

