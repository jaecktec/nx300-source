#ifndef UserMediaClientEfl_h
#define UserMediaClientEfl_h

#if ENABLE(TIZEN_MEDIA_STREAM)

#include "UserMediaClient.h"
#include "UserMediaRequest.h"

namespace WebCore {

class UserMediaClientEfl : public WebCore::UserMediaClient {
public:
    UserMediaClientEfl();
    ~UserMediaClientEfl();

    virtual void pageDestroyed();
    virtual void requestUserMedia(WTF::PassRefPtr<WebCore::UserMediaRequest>, const WebCore::MediaStreamSourceVector&);
    virtual void cancelUserMediaRequest(WebCore::UserMediaRequest*);
};

} // namespace WebCore

#endif // ENABLE(TIZEN_MEDIA_STREAM)

#endif // UserMediaClientEfl_h
