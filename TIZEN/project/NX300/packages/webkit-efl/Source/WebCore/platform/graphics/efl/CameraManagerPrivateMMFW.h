/*
 */

#ifndef CameraManagerPrivateMMFW_h
#define CameraManagerPrivateMMFW_h

#include "CameraManager.h"
#include "CameraManagerPrivateInterface.h"

#include <Ecore.h>
#include <mm_camcorder.h>

namespace WebCore {

class CameraManagerPrivate : public CameraManagerPrivateInterface {
public:

    enum opState {
        opInit,
        opStartPreview,
        opStartCaptureImage,
        opStartCaptureVideo,
    };

    static PassOwnPtr<CameraManagerPrivate> create(CameraManager* cameraManger)
    {
        return adoptPtr(new CameraManagerPrivate(cameraManger));
    }

    // CameraManagerPrivate(CameraManager* cameraManger);
    virtual ~CameraManagerPrivate();

    virtual void setCameraManager(CameraManager* camera) { m_cameraManager = camera; }
    CameraManager* cameraManager() { return m_cameraManager; }

    virtual void startPreview(int operationId);
    virtual void stopPreview();
    virtual void captureImage(int operationId, const String& fileName, bool highRes);
    virtual void startVideoCapture(int operationId, const String& fileName, bool highRes);
    virtual void stopVideoCapture();
    virtual void cancel();

    virtual void removeFile(const String& fileName);

    virtual unsigned char* getConvertedBuffer() { return m_cameraConvertedBuffer; }

    virtual void setState(int state) { m_state = state; }
    virtual int state() { return m_state; }

    void setOperation(int op) { m_operation = op; }
    int operation() { return m_operation; }

    bool isPreviewState() { return m_isPreviewState; }

    const String& fileName() const { return m_fileName; }

    int getHeight() { return m_cameraHeight; }
    int getWidth() { return m_cameraWidth; }

    MMHandleType getHandle() { return m_cameraHandle; }

    bool convertCameraBuffer(void *streamData);

    void startCameraUpdateTimer();
    void stopCameraUpdateTimer();

    void processCaptureCallback(const String& fileName);
    void processErrorCallback(int errorcode);
    void processPreviewCallback();

private:
    CameraManagerPrivate(CameraManager* cameraManger);

    bool initCamera();
    bool resetCameraState();
    void destroyCamera();

    bool setCameraPreviewAttr();
    bool setCameraImageCaptureAttr(bool highRes);
    bool setCameraVideoCaptureAttr(const String& capturePath, unsigned int maxTimeInSeconds);

    CameraManager* m_cameraManager;

    MMHandleType m_cameraHandle;

    // Evas_Object* m_cameraCanvas;

    unsigned char* m_cameraConvertedBuffer;

    int m_cameraWidth;
    int m_cameraHeight;

    int m_operation;

    int m_state;

    bool m_isPreviewState;

    String m_fileName;

    int m_operationId;

};

}

#endif // CameraManagerPrivateMMFW_h
