/*
    Copyright (C) 2012 Samsung Electronics.

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2.1 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/

#include "config.h"
#include "MediaStreamPlayer.h"

#if ENABLE(TIZEN_MEDIA_STREAM)

#include "MediaStreamComponent.h"
#include "MediaStreamDescriptor.h"
#include "MediaStreamSource.h"
#include "SensorEventProvider.h"
#include "SensorItem.h"
#include "SensorManager.h"

#define CAMERA0_CAPS_0 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 240, height = (int) 320, framerate=(fraction)30/1, rotate=90"
#define CAMERA0_CAPS_90 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 320, height = (int) 240, framerate=(fraction)30/1, rotate=0"
#define CAMERA0_CAPS_180 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 240, height = (int) 320, framerate=(fraction)30/1, rotate=270"
#define CAMERA0_CAPS_270 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 320, height = (int) 240, framerate=(fraction)30/1, rotate=180"
#define CAMERA1_CAPS_0 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 240, height = (int) 320, framerate=(fraction)30/1, rotate=270"
#define CAMERA1_CAPS_90 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 320, height = (int) 240, framerate=(fraction)30/1, rotate=0"
#define CAMERA1_CAPS_180 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 240, height = (int) 320, framerate=(fraction)30/1, rotate=90"
#define CAMERA1_CAPS_270 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 320, height = (int) 240, framerate=(fraction)30/1, rotate=180"
#define ACAPS "audio/x-raw-int, endianness=(int)1234, signed=(boolean)true, width=(int)16, depth=(int)16, rate=(int)44100, channels=(int)2"

namespace WebCore {

PassRefPtr<MediaStreamPlayer> MediaStreamPlayer::create(MediaStreamCallback* callback)
{
    return adoptRef(new MediaStreamPlayer(callback));
}

MediaStreamPlayer::MediaStreamPlayer(MediaStreamCallback* callback)
    : m_callback(callback)
    , m_sensorItem(0)
    , m_apipeline(0)
    , m_vpipeline(0)
    , m_vcaps(0)
    , m_cameraId(0)
    , m_rotation(ROTATION_EVENT_0)
    , m_audioMuted(true)
    , m_audioCaptureStarted(false)
    , m_videoCaptureStarted(false)
{
    gst_init_check(0, 0, 0);
    registerRotationCallback(onRotationChanged);
}

MediaStreamPlayer::~MediaStreamPlayer()
{
    unregisterRotationCallback();
    deleteAudioPipeline();
    deleteVideoPipeline();
}

void MediaStreamPlayer::onRotationChanged(unsigned int event_type, sensor_event_data_t* event, void* data)
{
    MediaStreamPlayer* that = static_cast<MediaStreamPlayer*>(data);
    if (!that->m_vpipeline)
        return;

    that->m_rotation = *(int*)(event->event_data);
    that->deleteVideoPipeline();
    that->createVideoPipeline();

    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(that->m_vpipeline, GST_STATE_PLAYING))
        g_warning("can't set camerabin to play");

}

void MediaStreamPlayer::onCameraVideoStreamReceived(GstElement *sink, GstBuffer *buffer, GstPad *pad, MediaStreamPlayer* that)
{
    gint width,height;
    guint32 format;
    gdouble rate;

    const GstCaps* caps = gst_pad_get_negotiated_caps(pad);
    GstStructure* str = gst_caps_get_structure(caps, 0);
    gst_structure_get_int(str, "width", &width);
    gst_structure_get_int(str, "height",&height);
    gst_structure_get_fourcc(str, "format", &format);
    gst_structure_get_double(str, "framerate", &rate);

    that->m_callback->OnVideoCaptured((unsigned char*)buffer->data, buffer->size, width, height);
}

void MediaStreamPlayer::registerRotationCallback(sensor_callback_func_t callback)
{
    SensorEventProvider* provider = SensorManager::instance()->createOrGetSensorEventProvider(ACCELEROMETER_EVENT_ROTATION_CHECK, true);
    m_sensorItem = new SensorItem(provider, onRotationChanged, this);
    m_sensorItem->startUpdating();
}

void MediaStreamPlayer::unregisterRotationCallback()
{
    if (m_sensorItem) {
        if (m_sensorItem->updating()) {
            m_sensorItem->stopUpdating();
        }
        delete m_sensorItem;
    }
}

void MediaStreamPlayer::updateVideoCaps()
{
    if (m_vcaps)
        free(m_vcaps);

    switch (m_rotation) {
    case ROTATION_EVENT_0:
        m_vcaps = m_cameraId ? strdup(CAMERA1_CAPS_0) : strdup(CAMERA0_CAPS_0);
        break;
    case ROTATION_EVENT_90:
        m_vcaps = m_cameraId ? strdup(CAMERA1_CAPS_90) : strdup(CAMERA0_CAPS_90);
        break;
    case ROTATION_EVENT_180:
        m_vcaps = m_cameraId ? strdup(CAMERA1_CAPS_180) : strdup(CAMERA0_CAPS_180);
        break;
    case ROTATION_EVENT_270:
        m_vcaps = m_cameraId ? strdup(CAMERA1_CAPS_270) : strdup(CAMERA0_CAPS_270);
        break;
    default:
        break;
    }
}

void MediaStreamPlayer::createAudioPipeline()
{
    if (m_apipeline)
        return;

    GstCaps* caps = gst_caps_from_string(ACAPS);
    m_apipeline = gst_pipeline_new(0);

    m_asrc = gst_element_factory_make("pulsesrc", 0);
    m_afilter = gst_element_factory_make("capsfilter", 0);
    m_asink = gst_element_factory_make("pulsesink", 0);
    g_object_set(G_OBJECT(m_afilter), "caps", caps, 0);
    gst_caps_unref(caps);

    if (m_audioMuted)
        g_object_set(G_OBJECT(m_asink), "mute", TRUE, 0);

    gst_bin_add_many(GST_BIN(m_apipeline), m_asrc, m_afilter, m_asink, 0);
    gst_element_link_many(m_asrc, m_afilter, m_asink, 0);

    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_apipeline, GST_STATE_READY)) {
        g_warning("can't set pipeline to ready");
    }
}

void MediaStreamPlayer::deleteAudioPipeline()
{
    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_apipeline, GST_STATE_NULL)) {
        g_warning("can't set audio pipeline to stop");
    }

    gst_object_unref(m_apipeline);
    m_apipeline = 0;
}

void MediaStreamPlayer::createVideoPipeline()
{
    if (m_vpipeline)
        return;

    updateVideoCaps();
    GstCaps *caps = gst_caps_from_string(m_vcaps);

    m_vpipeline = gst_pipeline_new(0);
    m_vsrc = gst_element_factory_make("camerasrc", 0);
    m_vfilter = gst_element_factory_make("capsfilter", "filter");
    m_convert = gst_element_factory_make("fimcconvert", 0);
    m_vsink = gst_element_factory_make("fakesink", 0);
    m_fasink = gst_element_factory_make("fakesink", 0);

    g_object_set(G_OBJECT(m_vfilter), "caps", caps, 0);
    gst_caps_unref(caps);

    g_object_set(m_vsrc, "camera-id", m_cameraId, 0);
    g_object_set(m_vsink, "sync", FALSE, 0);
    g_object_set(m_vsink, "async", FALSE, 0);
    g_object_set(m_fasink, "sync", FALSE, 0);
    g_object_set(m_fasink, "async", FALSE, 0);
    g_signal_connect(m_vsink, "handoff", G_CALLBACK(onCameraVideoStreamReceived), this);
    g_object_set(G_OBJECT(m_vsink), "signal-handoffs", TRUE, 0);
    gst_bin_add_many(GST_BIN(m_vpipeline), m_vsrc, m_vfilter, m_convert, m_vsink, m_fasink,0);
    gst_element_link_many(m_vsrc, m_vfilter, m_convert, m_vsink, 0);

    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_vpipeline, GST_STATE_READY)) {
        g_warning("can't set pipeline to ready");
    }
}

void MediaStreamPlayer::deleteVideoPipeline()
{
    if (!m_vpipeline)
        return;

    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_vpipeline, GST_STATE_NULL)) {
        g_warning("can't set video pipeline to stop");
    }

    gst_object_unref(m_vpipeline);
    m_vpipeline = 0;
}

void MediaStreamPlayer::startAudioCapture(MediaStreamSource* source)
{
    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_apipeline, GST_STATE_PLAYING)) {
        g_warning("can't set audio pipeline to playing");
        return;
    }
    m_audioCaptureStarted = true;
}

void MediaStreamPlayer::stopAudioCapture()
{
    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_apipeline, GST_STATE_NULL)) {
        g_warning("can't set audio pipeline to stop");
        return;
    }
    m_audioCaptureStarted = false;
}

void MediaStreamPlayer::startVideoCapture(MediaStreamSource* source)
{
    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_vpipeline, GST_STATE_PLAYING)) {
        g_warning("can't set video pipeline to playing");
        return;
    }
    m_videoCaptureStarted = true;
}

void MediaStreamPlayer::stopVideoCapture()
{
    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_vpipeline, GST_STATE_NULL)) {
        g_warning("can't set video pipeline to stop");
        return;
    }
    m_videoCaptureStarted = false;
}

void MediaStreamPlayer::start(MediaStreamDescriptor* descriptor)
{
    for (int i = 0; i < descriptor->numberOfComponents(); i++) {
        MediaStreamSource* source = descriptor->component(i)->source();
        if (source->type() == MediaStreamSource::TypeAudio) {
            createAudioPipeline();
            startAudioCapture(source);
        } else if (source->type() == MediaStreamSource::TypeVideo) {
            m_cameraId = (source->name() == "Self camera") ? 1 : 0;
            createVideoPipeline();
            startVideoCapture(source);
        }
    }
}

void MediaStreamPlayer::stop()
{
    if (m_audioCaptureStarted)
        stopAudioCapture();

    if (m_videoCaptureStarted)
        stopVideoCapture();
}

void MediaStreamPlayer::setAudioMute(bool muted)
{
    if (!m_apipeline)
        return;

    m_audioMuted = muted;
    if (m_audioMuted)
        g_object_set(m_asink, "mute", true, 0);
    else
        g_object_set(m_asink, "mute", false, 0);
}

void MediaStreamPlayer::toggleCamera()
{
    if (!m_vpipeline)
        return;

    m_cameraId = m_cameraId ? 0 : 1;
    deleteVideoPipeline();
    createVideoPipeline();

    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_vpipeline, GST_STATE_PLAYING))
        g_warning("can't set camerabin to play");
}

} // namespace WebCore

#endif // ENABLE(TIZEN_MEDIA_STREAM)
