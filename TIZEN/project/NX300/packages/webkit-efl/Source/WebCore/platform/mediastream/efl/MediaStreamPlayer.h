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

#ifndef MediaStreamPlayer_h
#define MediaStreamPlayer_h

#if ENABLE(TIZEN_MEDIA_STREAM)

#include <wtf/RefCounted.h>
#include <wtf/RefPtr.h>

#include <gst/gst.h>
#include <sensor.h>

namespace WebCore {

class MediaStreamDescriptor;
class MediaStreamSource;
class SensorItem;

class MediaStreamCallback {
public:
    virtual void OnVideoCaptured(unsigned char* frame, int size, int width, int height) = 0;

protected:
    virtual ~MediaStreamCallback() {}
};

class MediaStreamPlayer : public RefCounted<MediaStreamPlayer> {
public:
    virtual ~MediaStreamPlayer();

    static PassRefPtr<MediaStreamPlayer> create(MediaStreamCallback*);

    void start(MediaStreamDescriptor*);
    void stop();

    void setAudioMute(bool muted);
    void toggleCamera();

private:
    MediaStreamPlayer(MediaStreamCallback*);

    static void onRotationChanged(unsigned int event_type, sensor_event_data_t* event, void* data);
    static void onCameraVideoStreamReceived(GstElement *sink, GstBuffer *buffer, GstPad *pad, MediaStreamPlayer* that);

    void registerRotationCallback(sensor_callback_func_t callback);
    void unregisterRotationCallback();

    void updateVideoCaps();

    void createAudioPipeline();
    void deleteAudioPipeline();

    void createVideoPipeline();
    void deleteVideoPipeline();

    void startAudioCapture(MediaStreamSource*);
    void stopAudioCapture();

    void startVideoCapture(MediaStreamSource*);
    void stopVideoCapture();

    MediaStreamCallback* m_callback;
    SensorItem* m_sensorItem;

    GstElement *m_apipeline;
    GstElement *m_vpipeline;
    GstElement *m_vsrc, *m_vsink, *m_vfilter, *m_convert, *m_fasink;
    GstElement *m_asrc, *m_afilter, *m_asink;
    gchar *m_vcaps;

    int m_cameraId;
    int m_rotation;

    bool m_audioMuted;
    bool m_audioCaptureStarted;
    bool m_videoCaptureStarted;
};

} // namespace WebCore

#endif // ENABLE(TIZEN_MEDIA_STREAM)

#endif // MediaStreamPlayer_h
