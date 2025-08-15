/*
 * Copyright (C) 2011 Samsung Electronics
 *
 */

#include "config.h"

#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)

#include "CameraManager.h"

#include "APICast.h"
#include "CSSValueKeywords.h"
#include "CameraManagerPrivateMMFW.h"
#include "Frame.h"
#include "HTMLNames.h"
#include "HTMLVideoElement.h"
#include "JSDOMWindow.h"
#include "JSDocument.h"
#include "Logging.h"
#include "MediaPlayer.h"
#include "MediaPlayerPrivateMMFW.h"
#include "ScriptController.h"

#if 0 // DEBUG
#undef LOG_ERROR
#define LOG_ERROR(...) fprintf(stderr, __VA_ARGS__)

#undef LOG
#define LOG fprintf
#define Media stderr
#endif

namespace WebCore {


CameraManager::CameraManager(int cameraDevice)
    : m_cameraDeivce(cameraDevice)
    , m_private(CameraManagerPrivate::create(this))
    , m_requestTimer(this, &CameraManager::requestTimerFired)
    , m_callbackTimer(this, &CameraManager::callbackTimerFired)
    , m_nextOperationId(0)
    , m_inProgress(false)
{
    LOG(Media, "%s\n", __func__);
}

CameraManager::~CameraManager()
{
    LOG(Media, "%s\n", __func__);

    m_requestTimer.stop();
    m_requestQueue.clear();

    m_callbackTimer.stop();
    m_callbackQueue.clear();
}

void CameraManager::scheduleRequest()
{
    LOG(Media, "%s\n", __func__);
    m_requestTimer.startOneShot(0);
}

void CameraManager::requestTimerFired(Timer<CameraManager>*)
{
    LOG(Media, "%s\n", __func__);
    if (m_requestQueue.isEmpty())
        return;

    CameraRequest request = m_requestQueue.first();

    if (m_inProgress)
        return;

    m_inProgress = true;

    LOG(Media, "%s : type[%d]\n", __func__, request.m_type);

    switch (request.m_type) {
    case requestCreatePreviewNode:
        m_private->startPreview(request.m_operationId);
        break;
    case requestCaptureImage:
        m_private->captureImage(request.m_operationId, request.m_options.m_fileName, request.m_options.m_highResolution);
        break;
    case requestStartVideoCapture:
        m_private->startVideoCapture(request.m_operationId, request.m_options.m_fileName, request.m_options.m_highResolution);
        break;
    default:
        ASSERT(false);
    }
}

void CameraManager::callbackTimerFired(Timer<CameraManager>*)
{
    LOG(Media, "%s\n", __func__);
    m_inProgress = false;

    if (m_callbackQueue.isEmpty())
        return;

    CameraCallback callback = m_callbackQueue.takeFirst();
    switch (callback.m_type) {
    case callbackPreview:
        if (callback.m_previewCallback && callback.m_document) {
            Document* doc = callback.m_document;
            JSDOMWindow* jsdomwin = doc->frame()->script()->globalObject(mainThreadNormalWorld());
            JSC::ExecState* exec = jsdomwin->globalExec();
            DOMWindow* domwin = static_cast<DOMWindow*>(jsdomwin->impl());
            JSC::JSValue jsdoc = toJS(exec, jsdomwin->globalObject(), domwin->document());
            JSDocument* castedThis = static_cast<JSDocument*>(JSC::asObject(jsdoc));

            //FIXME : This line of code should be reviewd by Jongseok Yang
            RefPtr<HTMLVideoElement> element = HTMLVideoElement::create(HTMLNames::videoTag, doc, false);
            element->setCamera(this);
            element->setSrc("camera://");
            element->scheduleLoad(HTMLMediaElement::MediaResource);
            element->ensureInlineStyleDecl()->setProperty(CSSPropertyVisibility, CSSValueHidden);

            addHTMLElement(element.get());

            JSC::JSValue result = toJSNewlyCreated(exec, castedThis->globalObject(), WTF::getPtr(element.release()));

            callback.m_previewCallback(toRef(exec, result), callback.m_userData);
        }
        break;
    case callbackCapture:
        if (callback.m_captureCallback) {
            String fileName = callback.m_fileName;
            callback.m_captureCallback(fileName.utf8().data(), callback.m_userData);
        }
        break;
    case callbackError:
        if (callback.m_errorCallback)
            callback.m_errorCallback(callback.m_errorCode, callback.m_userData);
        break;
    default:
        ASSERT(false);
    }

    if (!m_callbackQueue.isEmpty()) {
        m_callbackTimer.startOneShot(0);
        return;
    }

    if (!m_requestQueue.isEmpty())
        scheduleRequest();

}

int CameraManager::createPreviewNode(Document * doc, CameraPreviewCallback successCallback, CameraErrorCallback errorCallback, void* userData)
{
    LOG(Media, "%s\n", __func__);

    int operationId = ++m_nextOperationId;
    CameraRequest request = {requestCreatePreviewNode, successCallback, 0, errorCallback, {"", false}, doc, userData, operationId};
    m_requestQueue.append(request);
    m_requestTimer.startOneShot(0);
    return operationId;
}

int CameraManager::captureImage(const String& fileName, bool highRes, CameraCaptureCallback successCallback, CameraErrorCallback errorCallback, void* userData)
{
    LOG(Media, "%s\n", __func__);

    int operationId = ++m_nextOperationId;
    CameraRequest request = {requestCaptureImage, 0, successCallback, errorCallback, {fileName, highRes}, 0, userData, operationId};
    m_requestQueue.append(request);
    m_requestTimer.startOneShot(0);
    return operationId;
}

int CameraManager::startVideoCapture(const String& fileName, bool highRes, CameraCaptureCallback successCallback, CameraErrorCallback errorCallback, void* userData)
{
    LOG(Media, "%s\n", __func__);

    int operationId = ++m_nextOperationId;
    CameraRequest request = {requestStartVideoCapture, 0, successCallback, errorCallback, {fileName, highRes}, 0, userData, operationId};
    m_requestQueue.append(request);
    m_requestTimer.startOneShot(0);
    return operationId;
}

void CameraManager::stopVideoCapture()
{
    LOG(Media, "%s\n", __func__);

    CameraRequest request = m_requestQueue.first();

    if (request.m_type != requestStartVideoCapture)
        return;

    if (m_requestTimer.isActive()) {
        m_requestTimer.stop();
        processErrorCallback(request.m_operationId, errorInvalidState);
        return;
    }

    m_private->stopVideoCapture();
}

void CameraManager::cancel(int operationId)
{
    // remove the id from request-queue
    Deque<CameraRequest>::const_iterator i = m_requestQueue.begin();
    for ( ; i != m_requestQueue.end(); ++i)
        if (i->m_operationId == operationId) {
            m_requestQueue.remove(i);
            if (m_inProgress && i == m_requestQueue.begin())
                m_private->cancel();
            return;
        }

    // remove the id from callback-queue
    Deque<CameraCallback>::const_iterator j = m_callbackQueue.begin();
    for ( ; j != m_callbackQueue.end(); ++j)
        if (j->m_operationId == operationId) {
            if (j->m_type == callbackPreview) {
                if (!m_HTMLElementList->size())
                    m_private->stopPreview();
            } else if (j->m_type == callbackCapture)
                m_private->removeFile(j->m_fileName);
            m_callbackQueue.remove(j);
        }
}

void CameraManager::addHTMLElement(HTMLElement* element)
{
    if (!m_HTMLElementList)
        m_HTMLElementList = adoptPtr(new ListHashSet<HTMLElement*>);
    m_HTMLElementList->add(element);
}

void CameraManager::removeHTMLElement(HTMLElement* element)
{
    if (!m_HTMLElementList)
        return;
    m_HTMLElementList->remove(element);

    if (!m_HTMLElementList->size())
        m_private->stopPreview();
}

int CameraManager::getHeight()
{
    m_private->setCameraManager(this);
    return m_private->getHeight();
}

int CameraManager::getWidth()
{
    m_private->setCameraManager(this);
    return m_private->getWidth();
}

unsigned char* CameraManager::getStreamBuffer()
{
    m_private->setCameraManager(this);
    return m_private->getConvertedBuffer();
}

void CameraManager::processPreviewCallback(int operationId)
{
    LOG(Media, "%s\n", __func__);

    if (m_requestQueue.isEmpty())
        return;

    if (static_cast<CameraRequest>(m_requestQueue.first()).m_type != requestCreatePreviewNode)
        return;

    CameraRequest request = m_requestQueue.takeFirst();
    if (request.m_operationId != operationId)
        return;

    CameraCallback callback;
    callback.m_type = callbackPreview;
    callback.m_previewCallback = request.m_previewCallback;
    callback.m_document = request.m_document;
    callback.m_userData = request.m_userData;
    m_callbackQueue.append(callback);
    m_callbackTimer.startOneShot(0);
}

void CameraManager::processCaptureCallback(int operationId, const String& fileName)
{
    LOG(Media, "%s\n", __func__);

    if (m_requestQueue.isEmpty())
        return;

    requestType reqType = static_cast<CameraRequest>(m_requestQueue.first()).m_type;
    if (reqType != requestCaptureImage && reqType != requestStartVideoCapture)
        return;

    CameraRequest request = m_requestQueue.takeFirst();
    if (request.m_operationId != operationId)
        return;

    CameraCallback callback;
    callback.m_type = callbackCapture;
    callback.m_captureCallback = request.m_captureCallback;
    callback.m_fileName = fileName;
    callback.m_userData = request.m_userData;
    m_callbackQueue.append(callback);
    m_callbackTimer.startOneShot(0);
}

void CameraManager::processErrorCallback(int operationId, int errorcode)
{
    LOG(Media, "%s\n", __func__);

    if (m_requestQueue.isEmpty())
        return;

    CameraRequest request = m_requestQueue.takeFirst();
    if (request.m_operationId != operationId)
        return;

    CameraCallback callback;
    callback.m_type = callbackError;
    callback.m_errorCallback = request.m_errorCallback;
    callback.m_errorCode = errorcode;
    callback.m_userData = request.m_userData;
    m_callbackQueue.append(callback);
    m_callbackTimer.startOneShot(0);
}


}

#endif
