/*
 * Copyright (C) 2007, 2009 Apple Inc.  All rights reserved.
 * Copyright (C) 2007 Collabora Ltd. All rights reserved.
 * Copyright (C) 2007 Alp Toker <alp@atoker.com>
 * Copyright (C) 2009-2010 ProFUSION embedded systems
 * Copyright (C) 2009-2010 Samsung Electronics
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * aint with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#ifndef MediaPlayerPrivateMMFW_h
#define MediaPlayerPrivateMMFW_h

#if ENABLE(VIDEO) && ENABLE(TIZEN_MM_PLAYER)

#include "MediaPlayerPrivate.h"
#include "Timer.h"

#include <Ecore.h>
#include <Ecore_Evas.h>
#include <Edje.h>
#include <Evas.h>

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
#include <Ecore_X.h>
#endif
#endif

// to use mm-player library
#include <mm.h>
#include <mm_message.h>
#include <mm_player.h>
#include <mm_player_internal.h>
#include <mm_session.h>
#include <mm_types.h>
#include <mm_util_imgp.h>

typedef enum MediaPlayerState {
    MediaPlayerStateNull = 0,
    MediaPlayerStateInit,
    MediaPlayerStateBuffering,
    MediaPlayerStateBufferingDone,
    MediaPlayerStateReady,
    MediaPlayerStatePlaying,
    MediaPlayerStatePaused,
    MediaPlayerStateDestroyed
} MediaPlayerState;

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING) && USE(TIZEN_TEXTURE_MAPPER)
#include "GraphicsContext3D.h"
#include "GraphicsLayer.h"
#include "TextureMapperGL.h"
#if ENABLE(TIZEN_WEBKIT2)
#include "SharedPixmapEfl.h"
#endif
#endif

#if ENABLE(TIZEN_MEDIA_STREAM)
#include "MediaStreamPlayer.h"
#endif // ENABLE(TIZEN_MEDIA_STREAM)

namespace WebCore {

class GraphicsContext;
class IntSize;
class IntRect;

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if !USE(TIZEN_TEXTURE_MAPPER)
class EflLayer;
#endif
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
class VideoBufferClient;
#endif
#endif

class MediaPlayerPrivate : public MediaPlayerPrivateInterface
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING) && USE(TIZEN_TEXTURE_MAPPER)
        , public TextureMapperPlatformLayer
#endif
#if ENABLE(TIZEN_MEDIA_STREAM)
        , public MediaStreamCallback
#endif // ENABLE(TIZEN_MEDIA_STREAM)
{
public:
    static void registerMediaEngine(MediaEngineRegistrar);
    ~MediaPlayerPrivate();

    IntSize naturalSize() const;
    bool isVideo() const;
    bool hasVideo() const;
    bool hasAudio() const;
    void setIsVideo();

    void load(const String&);
    void cancelLoad();

    void play();
    void pause();

    bool paused() const;
    bool seeking() const;

    float duration() const;
    float currentTime() const;
    void setProgress();
    void seek(float);

    void setRate(float);
    void setVolume(float);

    bool supportsMuting() const { return true; }
    void setMuted(bool);

    int dataRate() const;

    MediaPlayer::NetworkState networkState() const;
    MediaPlayer::ReadyState readyState() const;
        
    PassRefPtr<TimeRanges> buffered() const;
    float maxTimeBuffered() const;
    float maxTimeSeekable() const;
    unsigned bytesLoaded() const;
    bool totalBytesKnown() const;
    unsigned totalBytes() const;

    void setVisible(bool);
    void setSize(const IntSize&);

    void commitLoad();
    void prepareToPlay();
    void loadStateChanged();
    void rateChanged();
    void sizeChanged();
    void timeChanged();
    void volumeChanged();
    void didEnd();
    void loadingFailed();

    void repaint();
    void paint(GraphicsContext*, const IntRect&);
    void paintCurrentFrameInContext(GraphicsContext*, const IntRect&);
#if ENABLE(TIZEN_MEDIA_STREAM)
    void paintCameraPreview();
#endif // ENABLE(TIZEN_MEDIA_STREAM)
    bool supportsFullscreen() const;

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if USE(TIZEN_TEXTURE_MAPPER)
    // whether accelerated rendering is supported by the media engine for the current media.
    virtual bool supportsAcceleratedRendering() const { return true; }
    // called when the rendering system flips the into or out of accelerated rendering mode.
    virtual void acceleratedRenderingStateChanged() { }
    // Const-casting here is safe, since all of TextureMapperPlatformLayer's functions are const.g
    virtual PlatformLayer* platformLayer() const;
    virtual void paintToTextureMapper(TextureMapper*, const FloatRect&, const TransformationMatrix&, float, BitmapTexture*);
    virtual PassRefPtr<Image> paintToImage() { return 0; }

    virtual int pixmapID();
#else
    virtual bool supportsAcceleratedRendering() const;
    virtual void acceleratedRenderingStateChanged();
    virtual PlatformLayer* platformLayer() const;
#endif
    void setNeedsUpdate(bool needsUpdate) { m_needsUpdate = needsUpdate; }
    bool needsUpdate() { return m_needsUpdate; }
    void setVideoRect();
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    void createPixmapBuffer(int, int, bool forceMode = false);
    void setVideoBufferClient(VideoBufferClient*);
    VideoBufferClient* getVideoBufferClient() { return m_videoBufferClient; }
#endif
#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)

    virtual bool hasSingleSecurityOrigin() const { return true; }

    void setRootView();
    void executeExternalPlayer();
    void enterFullscreen();
    void exitFullscreen();
    void restartVideoPlayer(bool);
    void pauseAllPlayers();
    void pausePlayer();

    MediaPlayer::MovieLoadType movieLoadType() const;
    void stop();
    void stopInternal();
    void pauseOrResume(bool);
    void setVideoBuffer(IntSize);
    int getStatus() { return m_playerStatus; }
    void setStatus(int);
    void destroyEmbedPlayer();
    bool getNeedDestroy() { return m_needDestroy; }
    void setNeedDestroy(bool needDestroy) { m_needDestroy = needDestroy; }

    void showVideoLoadingIcon();
    void hideVideoLoadingIcon();
    void updateLoadingIcon();
    unsigned char* getEmbedCanvasBuffer() { return m_frameBuffer; }
    const unsigned char* embedBuffer() const { return m_frameBuffer; }
    IntSize getContentSize() { return IntSize(m_contentWidth, m_contentHeight); }
    void setStartedPlaying(bool startedPlaying) { m_startedPlaying = startedPlaying; }
    IntSize getVideoBoxSize() { return m_size; }
    MediaPlayer* getMMPlayer() {return m_player;}

    void startResizing(IntSize size) { m_resizingSize = size; m_isResizing = true; }
    IntSize getResizingSize() { return m_resizingSize; }
    void endResizing() { m_isResizing = false; }
    bool isResizing() { return m_isResizing; }

    void videoUpdateStart();
    void videoUpdatePause();
    void videoUpdateStop();

    void receiveMessageError(MediaPlayer::NetworkState);
    void receiveMessagePaused();
    void receiveMessageBeginOfStream();
    void receiveMessageBuffering(int);
    void setMediaMetaData();
    void setMediaError();

    bool fullscreen() { return m_isFullscreen; }
    void createFullscreenWindow();
    void destroyFullscreenWindow();
    void setFullscreenVideo();
    void showFullscreenControlPanel();
    void hideFullscreenControlPanel();
    void toggleFullscreenControlPanel();
    void setFullscreenCurrentTime(float) const;
    void setFullscreenDuration(float) const;
    void setFullscreenBuffered(int) const;
    void setFullscreenSeekStart(int);
    void setFullscreenSeeking(int);
    void setFullscreenSeekEnd();

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if ENABLE(TIZEN_WEBKIT2)
    void updateFrameBuffer(unsigned char*, unsigned char*, int);
    void setPlatformLayer(void*);
#endif
#endif
private:
    MediaPlayerPrivate(MediaPlayer*);
    static PassOwnPtr<MediaPlayerPrivateInterface> create(MediaPlayer* handlePlayer);

    static void getSupportedTypes(WTF::HashSet<WTF::String>&);
    static MediaPlayer::SupportsType supportsType(const WTF::String& type, const WTF::String& codecs);
    static bool isAvailable() { return true; }

    void updateStates();
    void cancelSeek();
    float maxTimeLoaded() const;

    int initializeVideoPlayer();
    void internalPlay();

    MediaPlayer* m_player;
    WTF::String m_url;
    bool m_seeking;
    float m_rate;
    bool m_isEndReached;
    double m_volume;
    MediaPlayer::NetworkState m_networkState;
    MediaPlayer::ReadyState m_readyState;
    bool m_startedPlaying;
    mutable bool m_isStreaming;
    mutable bool m_isLocalFile;
    IntSize m_size;

    IntSize m_resizingSize;
    bool m_isResizing;

    bool m_visible;
    bool m_errorOccured;
    MediaPlayer::Preload m_preload;
    bool m_delayingLoad;
    bool m_delayingPlay;

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if USE(TIZEN_TEXTURE_MAPPER)
    mutable RefPtr<BitmapTexture> m_videoTexture;
    mutable IntSize m_textureSize;
#if ENABLE(TIZEN_WEBKIT2)
    GraphicsLayer* m_platformLayer;
#endif
#else
    RefPtr<EflLayer> m_platformLayer;
#endif // USE(TIZEN_TEXTURE_MAPPER)
    bool m_acceleratedCompositing;
    mutable bool m_needsUpdate;
#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)

    IntRect m_frame;
    int m_playerStatus;
    int m_contentSeekPosition;
    int m_contentDuration;
    bool m_startCalled;
    bool m_needDestroy;
    bool m_hasVideo;
    bool m_hasAudio;
    bool m_isVideo;

    Evas_Object* m_bufferingProgressbar;
    Evas_Object* m_bufferingProgressbarBg;
    Evas_Object* m_rootView;
    bool m_isEmbedVideo;
    unsigned char* m_frameBuffer;
    int m_contentWidth;
    int m_contentHeight;
    bool m_isSizeChanged;
    bool m_suspended;
    MMHandleType m_mmPlayerHandle;

    Ecore_Timer* m_embedVideoUpdateTimer;
    Ecore_Timer* m_resumeVideoTimer;
    Ecore_Timer* m_progressTimer;

    Ecore_Timer* m_embedVideoLoadingTimer;
    int m_loadingIconIndex;
    unsigned char* m_backupBuffer;

    // fullscreen implementation
    Evas_Object* m_fullscreenWindow;
    Evas_Object* m_fullscreenEventBox;
    Evas_Object* m_fullscreenControlPanel;
    Evas_Object* m_fullscreenBackButton;
    Evas_Object* m_fullscreenPlayPauseButton;
    Evas_Object* m_fullscreenProgressBg;
    Evas_Object* m_fullscreenProgressBuffered;
    Evas_Object* m_fullscreenProgressPtr;
    Evas_Object* m_fullscreenCurrentTime;
    Evas_Object* m_fullscreenDuration;
    bool m_isFullscreen;
    Ecore_X_Window m_pX11Id; // for Fullscreen Window
    int m_rotationAngle;

#if ENABLE(TIZEN_MEDIA_STREAM)
    virtual void OnVideoCaptured(unsigned char*, int, int, int);

    unsigned char* m_capturedFrame;
    int m_capturedSize;
    int m_capturedWidth;
    int m_capturedHeight;

    bool m_isMediaStream;
    guint m_mediaStreamTimer;

    RefPtr<MediaStreamPlayer> m_mediaStreamPlayer;
#endif // ENABLE(TIZEN_MEDIA_STREAM)

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if ENABLE(TIZEN_WEBKIT2)
    OwnPtr<SharedPixmapEfl> m_sharedPixmap;
#endif
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    VideoBufferClient* m_videoBufferClient;
    Ecore_X_Damage m_damageForVideoBuffer;
    Ecore_Event_Handler *m_damageEventHandler;
    int m_nativeWindow;
    int m_pixmap;
#endif
#endif
};
}
#endif // ENABLE(VIDEO) && ENABLE(TIZEN_MM_PLAYER)
#endif // MediaPlayerPrivateMMFW_h
