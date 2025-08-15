/*
 * Copyright (C) 2011 Samsung Electronics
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
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. AND ITS CONTRIBUTORS ``AS IS''
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL APPLE INC. OR ITS CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 */

/* #if ENABLE(TIZEN_DOWNLOAD)
 * This file is contributed to webkit.org. (https://bugs.webkit.org/show_bug.cgi?id=70231)
 * This comment will be deleted after landing the contributed code. */

#ifndef WebURLRequestEfl_h
#define WebURLRequestEfl_h

#include "WebURLRequest.h"
#include <wtf/Forward.h>
#include <wtf/RefCounted.h>

namespace WebKit {

class WebURLRequestEfl : public RefCounted<WebURLRequestEfl> {
public:
    static PassRefPtr<WebURLRequestEfl> create(const WebURLRequest* request)
    {
        return adoptRef(new WebURLRequestEfl(request));
    }

    const String cookies() const;

private:
    explicit WebURLRequestEfl(const WebURLRequest*);

    const WebURLRequest* m_request;
};

} // namespace WebKit

#endif // WebURLRequestEfl_h

/* #endif */
