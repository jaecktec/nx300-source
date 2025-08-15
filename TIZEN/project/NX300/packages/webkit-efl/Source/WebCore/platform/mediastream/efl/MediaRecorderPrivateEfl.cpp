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
#include "MediaRecorderPrivateEfl.h"

#if ENABLE(TIZEN_MEDIA_STREAM)

#include "MediaRecorder.h"
#include <wtf/text/WTFString.h>

#define CAMERA0_CAPS_0 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 240, height = (int) 320, framerate=(fraction)30/1, rotate=90"
#define CAMERA0_CAPS_90 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 320, height = (int) 240, framerate=(fraction)30/1, rotate=0"
#define CAMERA0_CAPS_180 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 240, height = (int) 320, framerate=(fraction)30/1, rotate=270"
#define CAMERA0_CAPS_270 "video/x-raw-yuv, format=(fourcc)SN12, width = (int) 320, height = (int) 240, framerate=(fraction)30/1, rotate=180"
#define ACAPS "audio/x-raw-int, endianness=(int)1234, signed=(boolean)true, width=(int)16, depth=(int)16, rate=(int)44100, channels=(int)2"

namespace WebCore {

PassOwnPtr<MediaRecorderPrivateInterface> MediaRecorderPrivate::create(MediaRecorder* recorder)
{
    return adoptPtr(new MediaRecorderPrivate(recorder));
}

MediaRecorderPrivate::MediaRecorderPrivate(MediaRecorder* recorder)
    : m_recorder(recorder)
    , m_pipeline(0)

{
    gst_init(0, 0);
    createPipeline();
}

MediaRecorderPrivate::~MediaRecorderPrivate()
{
    deletePipeline();
}

void MediaRecorderPrivate::createPipeline()
{
    if (m_pipeline)
        return;

    GstCaps *caps = gst_caps_from_string(CAMERA0_CAPS_0);
    GDateTime *dt;
    GTimeZone *tz;
    gchar *tstr;

    m_pipeline = gst_pipeline_new(0);
    m_bus = gst_pipeline_get_bus(GST_PIPELINE(m_pipeline));
    m_asrc = gst_element_factory_make("pulsesrc", 0);
    m_vsrc = gst_element_factory_make("camerasrc", 0);
    m_vfilter = gst_element_factory_make("capsfilter", "filter");
    m_aenc = gst_element_factory_make("savsenc_aac", 0);
    m_venc = gst_element_factory_make("omx_h264enc", 0);
    m_mux = gst_element_factory_make("ffmux_mp4", 0);
    m_fsink = gst_element_factory_make("filesink", 0);

    tz = g_time_zone_new_local();
    dt = g_date_time_new_now(tz);
    tstr = g_date_time_format(dt, "/opt/media/Videos/%s.mp4");
    g_object_set(m_fsink, "location", tstr, 0);
    g_date_time_unref(dt);
    g_time_zone_unref(tz);
    g_free(tstr);

    g_object_set(G_OBJECT(m_vfilter), "caps", caps, 0);
    gst_caps_unref(caps);

    gst_bin_add_many(GST_BIN(m_pipeline), m_vsrc, m_asrc, m_vfilter, m_aenc, m_venc,
                     m_mux, m_fsink, 0);
    gst_element_link_many(m_vsrc, m_vfilter, m_venc, m_mux, 0);
    gst_element_link_many(m_asrc, m_aenc, m_mux, 0);
    gst_element_link(m_mux, m_fsink);

    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_pipeline, GST_STATE_READY)) {
        g_warning("can't set pipeline to ready");
    }
}

void MediaRecorderPrivate::deletePipeline()
{
    if (!m_pipeline)
        return;

    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_pipeline, GST_STATE_NULL)) {
        g_warning("can't set pipeline to stop");
    }

    gst_object_unref(m_pipeline);
    m_pipeline = 0;
}

void MediaRecorderPrivate::start()
{
    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_pipeline, GST_STATE_PLAYING)) {
        g_warning("can't set pipeline to playing");
        return;
    }
}

void MediaRecorderPrivate::stop()
{
    if (GST_STATE_CHANGE_FAILURE == gst_element_set_state(m_pipeline, GST_STATE_PAUSED)) {
        g_warning("can't set pipeline to paused");
        return;
    }
}

void MediaRecorderPrivate::save()
{
    gst_element_send_event(m_pipeline, gst_event_new_eos());
    consumeEvents();
    deletePipeline();
}

void MediaRecorderPrivate::consumeEvents()
{
    GstBus *bus = gst_element_get_bus(GST_ELEMENT(m_pipeline));

    GstMessage *message = 0;
    while (1) {
        message = gst_bus_poll(bus, GST_MESSAGE_ANY, GST_SECOND * 0.1);
        if (!message) {
            g_warning("Message is NULL");
            break;
        }

        switch (message->type) {
            case GST_MESSAGE_EOS:
                gst_message_unref(message);
            break;
            default:
                gst_message_unref(message);
            break;
        }
    }
}

} // namespace WebCore

#endif // ENABLE(TIZEN_MEDIA_STREAM)
