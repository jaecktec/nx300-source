
#ifndef PlatformCertificateInfo_h
#define PlatformCertificateInfo_h

#include "ArgumentDecoder.h"
#include "ArgumentEncoder.h"
#include <WebCore/ResourceResponse.h>

namespace WebKit {

class PlatformCertificateInfo {
public:
    PlatformCertificateInfo()
    {
    }

    explicit PlatformCertificateInfo(const WebCore::ResourceResponse&)
    {
    }

    void encode(CoreIPC::ArgumentEncoder*) const
    {
    }

    static bool decode(CoreIPC::ArgumentDecoder*, PlatformCertificateInfo&)
    {
        return true;
    }
};

} // namespace WebKit

#endif // PlatformCertificateInfo_h
