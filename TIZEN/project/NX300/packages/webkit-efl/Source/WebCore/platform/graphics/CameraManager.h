/*
 * Copyright (C) 2011 Samsung Electronics
 *
 */

#ifndef CameraManager_h
#define CameraManager_h

#include "CameraManagerPrivateInterface.h"
#include "Document.h"
#include "HTMLElement.h"
#include "JSValueRef.h"
#include "MediaPlayerPrivate.h"

#include <wtf/Deque.h>

namespace WebCore {

typedef void (*CameraCaptureCallback) (const char* fileName, void* user_param);
typedef void (*CameraErrorCallback) (int errorcode, void* user_param);
typedef void (*CameraPreviewCallback) (JSValueRef element, void* user_param);

class CameraManagerPrivateInterface;
class MediaPlayerPrivateInterface;
class HTMLVideoElement;

class CameraManager {
public:

    enum errorCode {
        errorInvalidParam,
        errorInvalidState,
        errorDevice,
        errorFileSystem,
        errorUnknown,
    };

    CameraManager(int cameraDevice);
    ~CameraManager();

    int createPreviewNode(Document*, CameraPreviewCallback, CameraErrorCallback, void* user_param);
    int captureImage(const String& fileName, bool highRes, CameraCaptureCallback, CameraErrorCallback, void* userData);
    int startVideoCapture(const String& fileName, bool highRes, CameraCaptureCallback, CameraErrorCallback, void* userData);
    void stopVideoCapture();

    void cancel(int operationId);

    int cameraDeivce() { return m_cameraDeivce; }

    void addHTMLElement(HTMLElement*);
    void removeHTMLElement(HTMLElement*);
    ListHashSet<HTMLElement*>* getHTMLElementList() { return m_HTMLElementList.get(); }

    int getHeight();
    int getWidth();

    unsigned char* getStreamBuffer();

    void processPreviewCallback(int operationId);
    void processCaptureCallback(int operationId, const String& fileName);
    void processErrorCallback(int operationId, int errorcode);


private:

    int m_cameraDeivce;

    OwnPtr<CameraManagerPrivateInterface> m_private;

    enum requestType {
        requestCreatePreviewNode,
        requestCaptureImage,
        requestStartVideoCapture,
    };

    struct CameraOptions {
        String m_fileName;
        bool m_highResolution;
    };

    struct CameraRequest {
        requestType m_type;
        CameraPreviewCallback m_previewCallback;
        CameraCaptureCallback m_captureCallback;
        CameraErrorCallback m_errorCallback;

        CameraOptions m_options;
        Document* m_document;
        void* m_userData;
        int m_operationId;
    };

    Deque<CameraRequest> m_requestQueue;
    Timer<CameraManager> m_requestTimer;

    enum callbackType {
        callbackDefault,
        callbackPreview,
        callbackCapture,
        callbackError,
    };

    struct CameraCallback {
        CameraCallback()
            : m_type(callbackDefault)
            , m_previewCallback(0)
            , m_fileName("")
            , m_document(0)
            , m_errorCode(0)
            , m_userData(0)
        {
        }

        callbackType m_type;
        union {
            CameraPreviewCallback m_previewCallback;
            CameraCaptureCallback m_captureCallback;
            CameraErrorCallback m_errorCallback;
        };
        String m_fileName;
        Document* m_document;
        int m_errorCode;
        void* m_userData;
        int m_operationId;
    };

    Deque<CameraCallback> m_callbackQueue;
    Timer<CameraManager> m_callbackTimer;

    int m_nextOperationId;

    bool m_inProgress;

    OwnPtr<ListHashSet<HTMLElement*> > m_HTMLElementList;

    void scheduleRequest();
    void requestTimerFired(Timer<CameraManager>*);
    void callbackTimerFired(Timer<CameraManager>*);

};

}

#endif
