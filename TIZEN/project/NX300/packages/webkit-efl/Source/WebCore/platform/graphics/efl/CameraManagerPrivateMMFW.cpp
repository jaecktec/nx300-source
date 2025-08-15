/*
 * Copyright (C) 2011 SAMSUNG Electronics
 *
 */

#include "config.h"

#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
#include "CameraManagerPrivateMMFW.h"

#include "Logging.h"
#include "MediaPlayerPrivateMMFW.h"
#include "RenderObject.h"

#include <Ecore.h>
#include <Eina.h>
// Use Camcorder API
#include <mm_camcorder.h>
// Image rotation, coversion, resize
#include <mm_util_imgp.h>
#include <wtf/ListHashSet.h>

#if 0 // DEBUG
#undef LOG_ERROR
#define LOG_ERROR(...) fprintf(stderr, __VA_ARGS__)

#undef LOG
#define LOG fprintf
#define Media stderr
#endif

using namespace std;

namespace WebCore {

static ListHashSet<const CameraManagerPrivate*>* gCameraPrivateData = 0;

void addCameraPrivateData(CameraManagerPrivate* data)
{
    if (!gCameraPrivateData)
        gCameraPrivateData = new ListHashSet<const CameraManagerPrivate*>;

    gCameraPrivateData->add(data);
}

void removeCameraPrivateData(CameraManagerPrivate* data)
{
    if (gCameraPrivateData)
        gCameraPrivateData->remove(data);
}

bool isValidCameraPrivateData(CameraManagerPrivate* data)
{
    if (gCameraPrivateData && gCameraPrivateData->contains(data))
        return true;

    return false;
}

CameraManagerPrivate::CameraManagerPrivate(CameraManager* cameraManger)
    : m_cameraManager(cameraManger)
    , m_cameraHandle(0)
    , m_cameraConvertedBuffer(0)
    , m_cameraWidth(0)
    , m_cameraHeight(0)
    , m_operation(opInit)
    , m_state(MM_CAMCORDER_STATE_NULL)
    , m_fileName("")
    , m_operationId(0)
{
    LOG(Media, "%s\n", __func__);
    addCameraPrivateData(this);
}

CameraManagerPrivate::~CameraManagerPrivate()
{
    LOG(Media, "%s\n", __func__);
    removeCameraPrivateData(this);
    stopCameraUpdateTimer();
    destroyCamera();
}



#define CAMERA_FPS 0.0

static int cameraMessageCallback(int msg, void* msgParam, void* userParam)
{
    CameraManagerPrivate* camera = reinterpret_cast<CameraManagerPrivate*>(userParam);

    MMMessageParamType* param = (MMMessageParamType*) msgParam;

    LOG(Media, "%s : msg[%d]\n", __func__, msg);

    switch (msg) {
    case MM_MESSAGE_CAMCORDER_ERROR:
        LOG(Media, "%s : MM_MESSAGE_CAMCORDER_ERROR\n", __func__);
         // TO DO : ErrorCallBack
        break;
    case MM_MESSAGE_CAMCORDER_STATE_CHANGED:
        LOG(Media, "%s : MM_MESSAGE_CAMCORDER_STATE_CHANGED\n", __func__);
        switch (param->state.current) {
        case MM_CAMCORDER_STATE_NULL:
            LOG(Media, "%s : >MM_CAMCORDER_STATE_NULL\n", __func__);
            break;
        case MM_CAMCORDER_STATE_READY:
            LOG(Media, "%s : >MM_CAMCORDER_STATE_READY\n", __func__);
            break;
        case MM_CAMCORDER_STATE_PREPARE:
            LOG(Media, "%s : >MM_CAMCORDER_STATE_PREPARE\n", __func__);
            break;
        case MM_CAMCORDER_STATE_CAPTURING:
            LOG(Media, "%s : >MM_CAMCORDER_STATE_CAPTURING\n", __func__);
            break;
        case MM_CAMCORDER_STATE_RECORDING:
            LOG(Media, "%s : >MM_CAMCORDER_STATE_RECORDING\n", __func__);
             // TO DO : callback for startVideoCapture
            break;
        case MM_CAMCORDER_STATE_PAUSED:
            LOG(Media, "%s : >MM_CAMCORDER_STATE_PAUSED\n", __func__);
            break;
        default:
            LOG(Media, "%s : >[%d]\n", __func__, param->state.current);
            break;
        }

        break;
    case MM_MESSAGE_CAMCORDER_CAPTURED:
    {
        LOG(Media, "%s : MM_MESSAGE_CAMCORDER_CAPTURED\n", __func__);
        int mode = 0;
        if (mm_camcorder_get_attributes(camera->getHandle(), 0, MMCAM_MODE, &mode, (void*)0) != MM_ERROR_NONE) {
            LOG_ERROR("MM_MESSAGE_CAMCORDER_CAPTURED : Error mm_camcorder_get_attributes\n");
            break;
        }

        if (mode == MM_CAMCORDER_MODE_IMAGE) {
            mm_camcorder_capture_stop(camera->getHandle());
            camera->processCaptureCallback(camera->fileName());
        } else {
            MMCamRecordingReport* report;
            if (param)
                report = (MMCamRecordingReport*)(param->data);
            else
                return FALSE;

            if (report->recording_filename) {
                camera->processCaptureCallback(report->recording_filename);
                free(report->recording_filename);
            }
            if (report)
                free(report);
        }
    }
        break;
    case MM_MESSAGE_CAMCORDER_RECORDING_STATUS:
        LOG(Media, "%s : MM_MESSAGE_CAMCORDER_RECORDING_STATUS\n", __func__);
        break;
    case MM_MESSAGE_CAMCORDER_MAX_SIZE:
        LOG(Media, "%s : MM_MESSAGE_CAMCORDER_MAX_SIZE\n", __func__);
         /* After reaching max size, Camcorder starts to drop all buffers that it receives.
                       You have to call mm_camcorder_commit() to finish recording. */
        if (mm_camcorder_commit(camera->getHandle()) != MM_ERROR_NONE) {
            LOG_ERROR("MM_MESSAGE_CAMCORDER_MAX_SIZE : Error, mm_camcorder_commit\n");
            camera->processErrorCallback(WebCore::CameraManager::errorDevice);
        }
        break;
    case MM_MESSAGE_CAMCORDER_NO_FREE_SPACE:
        LOG(Media, "%s : MM_MESSAGE_CAMCORDER_NO_FREE_SPACE\n", __func__);
         /* If there is no free space to save recording frame, Camcorder starts to drop all buffers that it receives.
                       You have to call mm_camcorder_commit() to finish recording. */
        if (mm_camcorder_commit(camera->getHandle()) != MM_ERROR_NONE) {
            LOG_ERROR("MM_MESSAGE_CAMCORDER_NO_FREE_SPACE : Error, mm_camcorder_commit\n");
            camera->processErrorCallback(WebCore::CameraManager::errorDevice);
        }
        break;
    case MM_MESSAGE_CAMCORDER_TIME_LIMIT:
        LOG(Media, "%s : MM_MESSAGE_CAMCORDER_TIME_LIMIT\n", __func__);
        /* After reaching time limit, Camcorder starts to drop all buffers that it receives.
                     You have to call mm_camcorder_commit() to finish recording. */
        if (mm_camcorder_commit(camera->getHandle()) != MM_ERROR_NONE) {
            LOG_ERROR("MM_MESSAGE_CAMCORDER_TIME_LIMIT : Error, mm_camcorder_commit\n");
            camera->processErrorCallback(WebCore::CameraManager::errorDevice);
        }
        break;
    case MM_MESSAGE_CAMCORDER_FOCUS_CHANGED:
        LOG(Media, "%s : MM_MESSAGE_CAMCORDER_FOCUS_CHANGED\n", __func__);
        break;
    case MM_MESSAGE_CAMCORDER_STATE_CHANGED_BY_ASM:
        LOG(Media, "%s : MM_MESSAGE_CAMCORDER_STATE_CHANGED_BY_ASM\n", __func__);
        break;
    case MM_MESSAGE_READY_TO_RESUME:
        LOG(Media, "%s : MM_MESSAGE_READY_TO_RESUME\n", __func__);
        if (camera->isPreviewState())
            camera->startPreview(0);
        break;
    default:
        break;
    }

    return true;
}


static bool cameraImageCaptureCallback(MMCamcorderCaptureDataType *src, MMCamcorderCaptureDataType *thumb, void *userParam)
{
    CameraManagerPrivate* camera = reinterpret_cast<CameraManagerPrivate*>(userParam);

    LOG(Media, "%s : [%s]\n", __func__, camera->fileName().utf8().data());

    FILE* fp = 0;

    if (camera->operation() != CameraManagerPrivate::opStartCaptureImage) {
        LOG_ERROR("%s : invalid operation [%d]\n", __func__, camera->operation());
        return false;
    }

    if (!camera->fileName().length()) {
        LOG_ERROR("%s : no filename\n", __func__);
        camera->processErrorCallback(CameraManager::errorUnknown);
        return false;
    }

    fp = fopen(camera->fileName().utf8().data(), "w+");
    if (!fp) {
        LOG_ERROR("%s : Error, fopen\n", __func__);
        camera->processErrorCallback(CameraManager::errorFileSystem);
        return false;
    }

    if (fwrite(src->data, src->length, 1, fp) != 1) {
        LOG_ERROR("%s : Error, fwrite\n", __func__);
        fclose(fp);
        camera->processErrorCallback(CameraManager::errorFileSystem);
        return false;
    }

    fclose(fp);
    return true;
}


static bool cameraVideoStreamCallback(MMCamcorderVideoStreamDataType *stream, void *userParam)
{
    // LOG(Media, "%s\n", __func__);

    CameraManagerPrivate* camera = reinterpret_cast<CameraManagerPrivate*>(userParam);

    if (isValidCameraPrivateData(camera)) {
        if (camera->convertCameraBuffer(stream)) {
            camera->startCameraUpdateTimer();
            return true;
        }
    }

    return false;
}

static gboolean cameraUpdateTimerCallback(void* data)
{
    // LOG(Media, "%s\n", __func__);

    CameraManagerPrivate* camera = reinterpret_cast<CameraManagerPrivate*>(data);

    if (isValidCameraPrivateData(camera)) {
        // LOG(Media, "%s : valid private\n", __func__);

        if (camera->cameraManager() && camera->cameraManager()->getHTMLElementList()) {
            ListHashSet<HTMLElement*>* elementList = camera->cameraManager()->getHTMLElementList();
            ListHashSet<HTMLElement*>::iterator end = elementList->end();
            for (ListHashSet<HTMLElement*>::iterator it = elementList->begin(); it != end; ++it) {
                HTMLElement* element = *it;
                if (element->renderer())
                    element->renderer()->repaint();
            }
        }
    }

    return FALSE;
}

bool CameraManagerPrivate::initCamera()
{
    LOG(Media, "%s\n", __func__);

    MMCamPreset camInfo;

    if (m_cameraManager) {
        if (!m_cameraManager->cameraDeivce())
            camInfo.videodev_type = MM_VIDEO_DEVICE_CAMERA0;
        else
            camInfo.videodev_type = MM_VIDEO_DEVICE_CAMERA1;
    } else
        camInfo.videodev_type = MM_VIDEO_DEVICE_CAMERA0;

    if (m_cameraHandle == (MMHandleType)0) {
        if (mm_camcorder_create(&m_cameraHandle, &camInfo) != MM_ERROR_NONE) {
            LOG_ERROR("Error : mm_camcorder_create");
            return false;
        }

        mm_camcorder_set_message_callback(m_cameraHandle, (MMMessageCallback)cameraMessageCallback, (void*)this);
        mm_camcorder_set_video_capture_callback(m_cameraHandle, (mm_camcorder_video_capture_callback)cameraImageCaptureCallback, (void*)this);
        mm_camcorder_set_video_stream_callback(m_cameraHandle, (mm_camcorder_video_stream_callback)cameraVideoStreamCallback, (void*)this);
    }
    return true;

}

bool CameraManagerPrivate::resetCameraState()
{
    LOG(Media, "%s\n", __func__);

    initCamera();

    MMCamcorderStateType state;
    mm_camcorder_get_state(m_cameraHandle, &state);

    switch (state) {
    case MM_CAMCORDER_STATE_CAPTURING:
    case MM_CAMCORDER_STATE_RECORDING:
    case MM_CAMCORDER_STATE_PAUSED:
        if (mm_camcorder_cancel(m_cameraHandle) != MM_ERROR_NONE) {
            LOG_ERROR("Error : mm_camcorder_cancel\n");
            return false;
        }

    case MM_CAMCORDER_STATE_PREPARE:
        if (mm_camcorder_stop(m_cameraHandle) != MM_ERROR_NONE) {
            LOG_ERROR("Error : mm_camcorder_stop\n");
            return false;
        }

    case MM_CAMCORDER_STATE_READY:
        if (mm_camcorder_unrealize(m_cameraHandle) != MM_ERROR_NONE) {
            LOG_ERROR("Error : mm_camcorder_unrealize\n");
            return false;
        }

    default:
        break;
    }

    if (m_cameraConvertedBuffer)
        free(m_cameraConvertedBuffer);
    m_cameraConvertedBuffer = 0;

    return true;

}


void CameraManagerPrivate::destroyCamera()
{
    LOG(Media, "%s\n", __func__);

    m_operation = opInit;
    resetCameraState();

    if (mm_camcorder_destroy(m_cameraHandle) != MM_ERROR_NONE)
        LOG_ERROR("%s : Error, mm_camcorder_destroy\n", __func__);

    m_cameraHandle = (MMHandleType)0;

    // evas_object_image_free(m_cameraCanvas);
    // m_cameraCanvas = 0;

    if (m_cameraConvertedBuffer)
        free(m_cameraConvertedBuffer);
    m_cameraConvertedBuffer = 0;

}

void CameraManagerPrivate::startPreview(int operationId)
{
    LOG(Media, "%s\n", __func__);

    m_operationId = operationId;

    if (!resetCameraState()) {
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    if (!setCameraPreviewAttr()) {
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    m_operation = opStartPreview;

    if (mm_camcorder_realize(m_cameraHandle)!= MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_realize\n", __func__);
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    if (mm_camcorder_start(m_cameraHandle)!= MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_start\n", __func__);
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    processPreviewCallback();

}

void CameraManagerPrivate::stopPreview()
{
    LOG(Media, "%s\n", __func__);
    resetCameraState();

    m_isPreviewState = false;
}


void CameraManagerPrivate::captureImage(int operationId, const String& fileName, bool highRes)
{
    LOG(Media, "%s\n", __func__);

    m_operationId = operationId;

    if (!resetCameraState()) {
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    if (!setCameraImageCaptureAttr(highRes)) {
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    m_operation = opStartCaptureImage;

    m_fileName = fileName;

    if (mm_camcorder_realize(m_cameraHandle)!= MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_realize\n", __func__);
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    if (mm_camcorder_start(m_cameraHandle)!= MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_start\n", __func__);
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    if (mm_camcorder_capture_start(m_cameraHandle) != MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_capture_start\n", __func__);
        processErrorCallback(CameraManager::errorDevice);
        return;
    }
}

void CameraManagerPrivate::startVideoCapture(int operationId, const String& fileName, bool highRes)
{
    LOG(Media, "%s\n", __func__);

    m_operationId = operationId;
#if 0
    if (!filename || !strlen(filename)) {
        processErrorCallback(CameraManager::errorInvalidParam);
        return;
    }
#endif

    if (!resetCameraState()) {
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    if (!setCameraVideoCaptureAttr(fileName, 180)) {
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    m_operation = opStartCaptureVideo;

    m_fileName = fileName;

    if (mm_camcorder_realize(m_cameraHandle)!= MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_realize\n", __func__);
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    if (mm_camcorder_start(m_cameraHandle)!= MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_start\n", __func__);
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    if (mm_camcorder_record(m_cameraHandle) != MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_record\n", __func__);
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

}

void CameraManagerPrivate::stopVideoCapture()
{
    LOG(Media, "%s\n", __func__);

    if (m_cameraHandle == (MMHandleType)0) {
        LOG_ERROR("%s : Error, no handle\n", __func__);
        processErrorCallback(CameraManager::errorDevice);
        return;
    }

    MMCamcorderStateType state;
    mm_camcorder_get_state(m_cameraHandle, &state);

    switch (state) {
    case MM_CAMCORDER_STATE_PAUSED:
    case MM_CAMCORDER_STATE_RECORDING:
        if (mm_camcorder_commit(m_cameraHandle) != MM_ERROR_NONE) {
            LOG_ERROR("%s : Error, mm_camcorder_commit\n", __func__);
            processErrorCallback(CameraManager::errorDevice);
            return;
        }
        break;
    default :
        processErrorCallback(CameraManager::errorInvalidState);
        break;
    }
}

void CameraManagerPrivate::cancel()
{
    LOG(Media, "%s\n", __func__);

    if (m_cameraHandle == (MMHandleType)0) {
        LOG_ERROR("%s : Error, no handle\n", __func__);
        return;
    }

    MMCamcorderStateType state;
    mm_camcorder_get_state(m_cameraHandle, &state);

    m_operation = opInit;

    if (m_isPreviewState && m_cameraManager->getHTMLElementList()->size()
        && (state == MM_CAMCORDER_STATE_PAUSED || state == MM_CAMCORDER_STATE_RECORDING)) {
        if (mm_camcorder_cancel(m_cameraHandle) != MM_ERROR_NONE)
            LOG_ERROR("%s : Error, mm_camcorder_cancel\n", __func__);

        if (m_fileName.length())
            remove(m_fileName.utf8().data());

        return;
    }

    resetCameraState();

    if (state == MM_CAMCORDER_STATE_PAUSED || state == MM_CAMCORDER_STATE_RECORDING) {
        if (m_fileName.length())
            remove(m_fileName.utf8().data());
    }

}

void CameraManagerPrivate::removeFile(const String& fileName)
{
    if (fileName.length())
        remove(fileName.utf8().data());
}

bool CameraManagerPrivate::setCameraPreviewAttr()
{
    LOG(Media, "%s\n", __func__);

    int ret = MM_ERROR_NONE;
    char* errName = 0;

    int camAttrWidth, camAttrHeight;

    if (m_cameraHandle == (MMHandleType)0)
        return false;

    // because of current Camcorder FW implementaion, the stream buffer should be roated.
// camWidth = m_cameraHeight;
// camHeight = m_cameraWidth;

    m_cameraWidth = 480;
    m_cameraHeight = 640;

    camAttrWidth = m_cameraHeight;
    camAttrHeight = m_cameraWidth;

    ret = mm_camcorder_set_attributes(m_cameraHandle, &errName,
                                        MMCAM_CAMERA_WIDTH, camAttrWidth,
                                        MMCAM_CAMERA_HEIGHT, camAttrHeight,
                                        MMCAM_CAMERA_FORMAT, MM_PIXEL_FORMAT_I420,
                                        MMCAM_CAMERA_FPS, 15,
                                        MMCAM_DISPLAY_SURFACE, MM_DISPLAY_SURFACE_NULL,
                                        MMCAM_DISPLAY_GEOMETRY_METHOD, MM_CAMCORDER_FULL,
                                        (void*)0);

    if (ret != MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_set_attributes [%s]\n", __func__, errName);
        if (errName) {
            free(errName);
            errName = 0;
        }
        return false;
    }

    return true;
}


bool CameraManagerPrivate::setCameraImageCaptureAttr(bool highRes)
{
    LOG(Media, "%s\n", __func__);

    int ret = MM_ERROR_NONE;
    char* errName = 0;
    int imageHeight = 0;
    int imageWidth = 0;
    int camAttrWidth;
    int camAttrHeight;

    if (m_cameraHandle == (MMHandleType)0)
        return false;

    // because of current Camcorder FW implementaion, the stream buffer should be roated.
    m_cameraWidth = 480;
    m_cameraHeight = 640;

    if (highRes) {
        imageWidth = 3264;
        imageHeight = 2448;
    } else {
        imageWidth = 640;
        imageHeight = 480;
    }

    camAttrWidth = m_cameraHeight;
    camAttrHeight = m_cameraWidth;

    ret = mm_camcorder_set_attributes(m_cameraHandle, &errName,
                                        MMCAM_MODE, MM_CAMCORDER_MODE_IMAGE,
                                        MMCAM_IMAGE_ENCODER, MM_IMAGE_CODEC_JPEG,
                                        MMCAM_CAMERA_WIDTH, camAttrWidth,
                                        MMCAM_CAMERA_HEIGHT, camAttrHeight,
                                        MMCAM_CAMERA_FORMAT, MM_PIXEL_FORMAT_I420,
                                        MMCAM_CAMERA_FPS, 15,
                                        MMCAM_DISPLAY_SURFACE, MM_DISPLAY_SURFACE_NULL,
                                        MMCAM_CAPTURE_FORMAT, MM_PIXEL_FORMAT_ENCODED,
                                        MMCAM_CAPTURE_WIDTH, imageWidth,
                                        MMCAM_CAPTURE_HEIGHT, imageHeight,
                                        MMCAM_TAG_ORIENTATION, MM_CAMCORDER_TAG_ORT_0R_VR_0C_VT,
                                        MMCAM_TAG_ENABLE, true,
                                        (void*)0);

    if (ret != MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_set_attributes [%s]\n", __func__, errName);
        if (errName) {
            free(errName);
            errName = 0;
        }
        return false;
    }

    return true;

}



bool CameraManagerPrivate::setCameraVideoCaptureAttr(const String& capturePath, unsigned int maxTimeInSeconds)
{
    LOG(Media, "%s\n", __func__);

    int ret = MM_ERROR_NONE;
    char* errName = 0;

    int camAttrWidth, camAttrHeight;

    if (m_cameraHandle == (MMHandleType)0)
        return false;

    m_cameraWidth = 480;
    m_cameraHeight = 640;

    // because of current Camcorder FW implementaion, the stream buffer should be roated.
    camAttrWidth = m_cameraHeight;
    camAttrHeight = m_cameraWidth;

    ret = mm_camcorder_set_attributes(m_cameraHandle, &errName,
                MMCAM_MODE, MM_CAMCORDER_MODE_VIDEO,
                MMCAM_AUDIO_DEVICE, MM_AUDIO_DEVICE_MIC,
                MMCAM_AUDIO_ENCODER, MM_AUDIO_CODEC_AAC,
                MMCAM_VIDEO_ENCODER, MM_VIDEO_CODEC_MPEG4,
                MMCAM_FILE_FORMAT, MM_FILE_FORMAT_3GP,
                MMCAM_CAMERA_WIDTH, camAttrWidth,
                MMCAM_CAMERA_HEIGHT, camAttrHeight,
                MMCAM_CAMERA_FORMAT, MM_PIXEL_FORMAT_I420,
                MMCAM_CAMERA_FPS, 15,
                MMCAM_DISPLAY_SURFACE, MM_DISPLAY_SURFACE_NULL,
                MMCAM_TARGET_TIME_LIMIT, maxTimeInSeconds,
                MMCAM_AUDIO_SAMPLERATE, 44100,
                MMCAM_AUDIO_FORMAT, MM_CAMCORDER_AUDIO_FORMAT_PCM_S16_LE,
                MMCAM_AUDIO_CHANNEL, 2,
                MMCAM_AUDIO_INPUT_ROUTE, MM_AUDIOROUTE_CAPTURE_NORMAL,
                MMCAM_TARGET_FILENAME, capturePath.utf8().data(), capturePath.length(),
                (void*)0);

    if (ret != MM_ERROR_NONE) {
        LOG_ERROR("%s : Error, mm_camcorder_set_attributes [%s]\n", __func__, errName);
        if (errName) {
            free(errName);
            errName = 0;
        }
        return false;
    }

    return true;
}


void CameraManagerPrivate::startCameraUpdateTimer()
{
    // LOG(Media, "%s\n", __func__);

    if (m_cameraHandle == (MMHandleType)0) {
        stopCameraUpdateTimer();
        return;
    }

    g_timeout_add(CAMERA_FPS, cameraUpdateTimerCallback, this);
}


void CameraManagerPrivate::stopCameraUpdateTimer()
{
}


bool CameraManagerPrivate::convertCameraBuffer(void *streamData)
{
    LOG(Media, "%s\n", __func__);

    unsigned int dstWidth = 0;
    unsigned int dstHeight = 0;

    unsigned int srcWidth = 0;
    unsigned int srcHeight = 0;
    unsigned int dstSize = 0;

    unsigned char *tempBuffer1 = 0;
    unsigned char *tempBuffer2 = 0;

    MMCamcorderVideoStreamDataType* stream = reinterpret_cast<MMCamcorderVideoStreamDataType*>(streamData);

    if (!stream)
        return false;

    if (m_cameraWidth <= 0 || m_cameraHeight <= 0)
         return false;

    if (!m_cameraConvertedBuffer) {
        unsigned int size = 0;
        mm_util_get_image_size(MM_UTIL_IMG_FMT_BGRA8888, m_cameraWidth, m_cameraHeight, &size);
        m_cameraConvertedBuffer = (unsigned char *)calloc(1, size);
    }

    // Rotate 270
    srcWidth = stream->width;
    srcHeight = stream->height;

    dstWidth = stream->height;
    dstHeight = stream->width;

    mm_util_get_image_size(MM_UTIL_IMG_FMT_I420, dstWidth, dstHeight, &dstSize);
    tempBuffer1 = (unsigned char *)calloc(1, dstSize);

    if (mm_util_rotate_image((unsigned char*)stream->data, srcWidth, srcHeight, MM_UTIL_IMG_FMT_I420, tempBuffer1, &dstWidth, &dstHeight, MM_UTIL_ROTATE_270) < 0) {
        LOG_ERROR("%s : Error, mm_util_rotate_image\n", __func__);
        free(tempBuffer1);
        return false;
    }

    // Resize
    srcWidth = dstWidth;
    srcHeight = dstHeight;

    dstWidth = (unsigned int)m_cameraWidth;
    dstHeight = (unsigned int)m_cameraHeight;

    if (dstHeight != srcHeight || dstWidth != srcWidth) {
        mm_util_get_image_size(MM_UTIL_IMG_FMT_I420, dstWidth, dstHeight, &dstSize);
        tempBuffer2 = (unsigned char *)calloc(1, dstSize);

        if (mm_util_resize_image(tempBuffer1, srcWidth, srcHeight, MM_UTIL_IMG_FMT_I420, tempBuffer2, &dstWidth, &dstHeight) < 0) {
            LOG_ERROR("Error : mm_util_resize_image");
            free(tempBuffer1);
            free(tempBuffer2);
            return false;
        }

        if (mm_util_convert_colorspace(tempBuffer2, dstWidth, dstHeight, MM_UTIL_IMG_FMT_I420, m_cameraConvertedBuffer, MM_UTIL_IMG_FMT_BGRA8888) < 0) {
            LOG_ERROR("Error : mm_util_convert_colorspace");
            free(tempBuffer1);
            free(tempBuffer2);
            return false;
        }
        free(tempBuffer2);

    } else { // Same size between source and destination
        if (mm_util_convert_colorspace(tempBuffer1, srcWidth, srcHeight, MM_UTIL_IMG_FMT_I420, m_cameraConvertedBuffer, MM_UTIL_IMG_FMT_BGRA8888) < 0) {
            LOG_ERROR("Error : mm_util_convert_colorspace");
            free(tempBuffer1);
            return false;
        }
    }

    free(tempBuffer1);

    return true;
}

void CameraManagerPrivate::processPreviewCallback()
{
    LOG(Media, "%s\n", __func__);

    if (m_operation == opInit)
        return;

    m_isPreviewState = true;
    m_operation = opInit;
    if (m_cameraManager)
        m_cameraManager->processPreviewCallback(m_operationId);
}

void CameraManagerPrivate::processCaptureCallback(const String& fileName)
{
    LOG(Media, "%s\n", __func__);

    if (m_operation == opInit)
        return;

    m_operation = opInit;
    if (m_cameraManager)
        m_cameraManager->processCaptureCallback(m_operationId, fileName);
}

void CameraManagerPrivate::processErrorCallback(int errorcode)
{
    LOG(Media, "%s\n", __func__);

    if (m_operation == opInit)
        return;

    m_operation = opInit;
    if (m_cameraManager)
        m_cameraManager->processErrorCallback(m_operationId, errorcode);
}

}

#endif
