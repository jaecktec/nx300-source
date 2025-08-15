/*
 * Copyright (C) 2007, 2009 Apple Inc.  All rights reserved.
 * Copyright (C) 2007 Collabora Ltd.  All rights reserved.
 * Copyright (C) 2009-2010 SAMSUNG Electronics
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

#include "config.h"

#if ENABLE(VIDEO) && ENABLE(TIZEN_MM_PLAYER)

#include "MediaPlayerPrivateMMFW.h"

#include "Chrome.h"
#include "ChromeClient.h"
#include "Frame.h"
#include "FrameLoaderClientEfl.h"
#include "FrameView.h"
#include "GraphicsContext.h"
#include "HTMLMediaElement.h"
#include "HTMLNames.h"
#include "IntRect.h"
#include "KURL.h"
#include "MIMETypeRegistry.h"
#include "MediaPlayer.h"
#include "NotImplemented.h"
#include "Page.h"
#include "PlatformContextCairo.h"
#include "ResourceHandle.h"
#include "ScrollView.h"
#include "Settings.h"
#include "TimeRanges.h"
#include "Widget.h"

#include <Ecore.h>
#include <Ecore_Evas.h>
#include <Ecore_X.h>
#include <Elementary.h>
#include <Evas.h>
#include <cairo.h>

#if USE(SOUP)
#include "SoupURIUtils.h"
#include <libsoup/soup.h>
#endif

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if !USE(TIZEN_TEXTURE_MAPPER)
#include "EflLayer.h"
#endif
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
#include <cairo-xlib.h>
#include "LayerTextureManager.h"
#endif
#endif

#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
#include "CameraManager.h"
#include "HTMLVideoElement.h"
#endif

#if ENABLE(TIZEN_FILE_SYSTEM)
#include "AsyncFileSystem.h"
#include "DOMFileSystemBase.h"
#include "LocalFileSystem.h"
#endif

#if ENABLE(TIZEN_MEDIA_STREAM)
#include "MediaStream.h"
#include "MediaStreamRegistry.h"
#endif // ENABLE(TIZEN_MEDIA_STREAM)

using namespace std;

namespace WebCore {

#define MM_PLAY_GET_HEXADECIMAL(p) ((p / 16) * 16)
#define MM_PLAY_TIME_ARGS(t) (t) / (60 * 60), ((t) / 60) % 60, (t) % 60

static const char html5VideoPlayIcon[] = "/usr/share/ewebkit-0/images/html5_video_play.png";
static const char fullscreenControlBackButton[] = "/usr/share/ewebkit-0/images/html5_video_control_back.png";
static const char fullscreenControlPlayButton[] = "/usr/share/ewebkit-0/images/html5_video_control_play.png";
static const char fullscreenControlPauseButton[] = "/usr/share/ewebkit-0/images/html5_video_control_pause.png";
static const char playerTimeFormat[] = "%02u:%02u:%02u";
static const char fullscreenFontName[] = "Arial";

static const int cEvasIconSize = 60;
static const int cFullscreenControlPanelHeight = 68;
static const int cFullscreenButtonSize = 56;
static const int cFullscreenTimeWidth = 64;
static const int cFullscreenTimePadding = 1;
static const int cFullscreenFontSize = 14;
static const int cFullscreenProgressPtrWidth = 4;
static const int cMaxAudioHandle = 8;
static const int cMaxVideoHandle = 2;
static const float cVideoFPS = 0.01;
static const float cVideoResumeTime = 0.5;
static const float cProgressTime = 0.3;

static const float cVideoLoadingTime = 0.05;
static const int cNumberOfLoadingIconImages = 30;
static const char* fullscreenLoadingIcon[cNumberOfLoadingIconImages] = {
    "/usr/share/ewebkit-0/images/html5_video_loading_01.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_02.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_03.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_04.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_05.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_06.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_07.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_08.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_09.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_10.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_11.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_12.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_13.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_14.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_15.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_16.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_17.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_18.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_19.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_20.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_21.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_22.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_23.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_24.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_25.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_26.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_27.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_28.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_29.png",
    "/usr/share/ewebkit-0/images/html5_video_loading_30.png"
};

struct MediaPlayerPendingList {
    MediaPlayerPrivate* player;
    struct MediaPlayerPendingList* next;
};

static MediaPlayerPrivate* gVideoPlayer[cMaxVideoHandle] = {0}; // handles for embedded video
static struct MediaPlayerPendingList* gVideoPendingList = 0;

static MediaPlayerPrivate* gAudioPlayer[cMaxAudioHandle] = {0}; // handles for audio
static struct MediaPlayerPendingList* gAudioPendingList = 0;

#if ENABLE(TIZEN_MEDIA_STREAM)
static bool gIsCameraPreviewPainted = false;
#endif

// Functions for media handle management
// It's not possible to create unlimited mm-player handles, so it's required to set the limit of number of handles.
void deleteMediaHandle(void* data)
{
    int i, j;

    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return;

    if (mediaPlayer->isVideo()) {
        // video handle
        for (i = 0; i < cMaxVideoHandle; i++) {
            // find video handle to remove
            if (gVideoPlayer[i] == mediaPlayer) {
                LOG(Media, "%s() --- video handle %d: %p\n", __FUNCTION__, i, mediaPlayer);
                for (j = i; j < cMaxVideoHandle - 1; j++)
                    gVideoPlayer[j] = gVideoPlayer[j + 1]; // shift remaining video handles
                gVideoPlayer[j] = 0; // set null
                break;
            }
        }
    } else {
        // audio handle
        for (i = 0; i < cMaxAudioHandle; i++) {
            // find audio handle to remove
            if (gAudioPlayer[i] == mediaPlayer) {
                LOG(Media, "%s() --- audio handle %d: %p\n", __FUNCTION__, i, mediaPlayer);
                for (j = i; j < cMaxAudioHandle - 1; j++)
                    gAudioPlayer[j] = gAudioPlayer[j + 1]; // shift remaining audio handles
                gAudioPlayer[j] = 0; // set null
                break;
            }
        }
    }
}

bool removeOneAudioHandle()
{
    int i;

    for (i = 0; i < cMaxAudioHandle; i++) {
        if (gAudioPlayer[i]->getStatus() != MediaPlayerStatePlaying) {
            LOG(Media, "%s() !!! audio handle not playing %d: %p\n", __FUNCTION__, i, gAudioPlayer[i]);
            break;
        }
        LOG(Media, "%s() xxx playing %d: %p\n", __FUNCTION__, i, gAudioPlayer[i]);
    }

    i = i % cMaxAudioHandle; //  remove first one if all audios are playing.

    // remove audio handle if duration exist otherwise wait for initialized
    if (gAudioPlayer[i]->duration() > 0) {
         // destroy handle immediately
        LOG(Media, "%s() !!! audio handle remove %d: %p\n", __FUNCTION__, i, gAudioPlayer[i]);
        gAudioPlayer[i]->destroyEmbedPlayer();
        return true;
    }

    // need to be wait to obtain meta information
    LOG(Media, "%s() Wait for initialize and destroy.\n", __FUNCTION__);
    gAudioPlayer[i]->setNeedDestroy(true);
    return false;
}

int findEmptyAudioHandleIndex()
{
    int i;

    for (i = 0; i < cMaxAudioHandle; i++) {
        // find empty handle index
        if (!gAudioPlayer[i]) {
            LOG(Media, "%s() !!! audio handle %d\n", __FUNCTION__, i);
            return i;
        }
    }

    // no empty handle in the array. remove first one which is not playing.
    if (removeOneAudioHandle()) {
        LOG(Media, "%s() last index removed\n", __FUNCTION__);
        return cMaxAudioHandle - 1;
    }

    LOG(Media, "%s() need destroy.\n", __FUNCTION__);
    return -1;
}

bool removeOneVideoHandle()
{
    int i;

    for (i = 0; i < cMaxVideoHandle; i++) {
        if (gVideoPlayer[i]->getStatus() != MediaPlayerStatePlaying) {
            LOG(Media, "%s() !!! video handle not playing %d: %p\n", __FUNCTION__, i, gVideoPlayer[i]);
            break;
        }
        LOG(Media, "%s() xxx playing %d: %p\n", __FUNCTION__, i, gVideoPlayer[i]);
    }

    i = i % cMaxVideoHandle; //  remove first one if all audios are playing.

    // remove video handle if duration exist otherwise wait for initialized
    if (gVideoPlayer[i]->duration() > 0) {
        // destroy handle immediately
        LOG(Media, "%s() !!! video handle remove %d: %p\n", __FUNCTION__, i, gVideoPlayer[i]);
        gVideoPlayer[i]->destroyEmbedPlayer();
        return true;
    }

    // need to be wait to obtain meta information
    LOG(Media, "%s() Wait for initialize and destroy.\n", __FUNCTION__);
    gVideoPlayer[i]->setNeedDestroy(true);
    return false;
}

int findEmptyVideoHandleIndex()
{
    int i;

    for (i = 0; i < cMaxVideoHandle; i++) {
        // find empty handle index
        if (!gVideoPlayer[i]) {
            LOG(Media, "%s() !!! video handle %d\n", __FUNCTION__, i);
            return i;
        }
    }

    // no empty handle in the array. remove first one which is not playing.
    if (removeOneVideoHandle()) {
        LOG(Media, "%s() last index removed\n", __FUNCTION__);
        return cMaxVideoHandle - 1;
    }

    LOG(Media, "%s() need destroy.\n", __FUNCTION__);
    return -1;
}

bool addMediaHandle(void* data)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return false;

    if (mediaPlayer->isVideo()) {
        // video handle
        int index = findEmptyVideoHandleIndex();

        if (index == -1)
            return false;

        LOG(Media, "%s() +++ video handle %d: %p\n", __FUNCTION__, index, mediaPlayer);
        gVideoPlayer[index] = mediaPlayer;

        return true;
    }

    // audio handle
    int index = findEmptyAudioHandleIndex();

    if (index == -1)
        return false;

    LOG(Media, "%s() +++ audio handle %d: %p\n", __FUNCTION__, index, mediaPlayer);
    gAudioPlayer[index] = mediaPlayer;

    return true;
}

bool findPendingMediaHandle(void* data)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return false;

    struct MediaPlayerPendingList* pItem;
    if (mediaPlayer->isVideo())
        pItem = gVideoPendingList;
    else
        pItem = gAudioPendingList;

    if (!pItem)
        return false;

    while (pItem) {
        if (pItem->player == mediaPlayer)
            return true;

        pItem = pItem->next;
    }

    return false;
}

void addPendingMediaHandle(void* data)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return;

    // check handle is already exist
    if (findPendingMediaHandle(mediaPlayer))
        return;

    struct MediaPlayerPendingList* mediaItem;
    mediaItem = static_cast<struct MediaPlayerPendingList*>(malloc(sizeof(struct MediaPlayerPendingList)));
    if (!mediaItem)
        return;

    LOG(Media, "%s() add handle %p\n", __FUNCTION__, mediaPlayer);
    mediaItem->player = mediaPlayer;
    mediaItem->next = 0;

    if (mediaPlayer->isVideo()) {
        // video handle
        if (!gVideoPendingList) {
            gVideoPendingList = mediaItem;
            return;
        }

        struct MediaPlayerPendingList* pItem = gVideoPendingList;
        while (pItem->next)
            pItem = pItem->next;

        pItem->next = mediaItem;
    } else {
        // audio handle
        if (!gAudioPendingList) {
            gAudioPendingList = mediaItem;
            return;
        }

        struct MediaPlayerPendingList* pItem = gAudioPendingList;
        while (pItem->next)
            pItem = pItem->next;

        pItem->next = mediaItem;
    }
}

MediaPlayerPrivate* getPendingAudioHandle()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    // empty list
    if (!gAudioPendingList)
        return 0;

    // get first handle from the list
    MediaPlayerPrivate* mediaPlayer = gAudioPendingList->player;

    struct MediaPlayerPendingList* pItem = gAudioPendingList;
    gAudioPendingList = pItem->next;

    free(pItem);
    pItem = 0;

    LOG(Media, "%s() return handle %p\n", __FUNCTION__, mediaPlayer);
    return mediaPlayer;
}

int getNumberOfPendingAudioHandle()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    struct MediaPlayerPendingList* pItem = gAudioPendingList;
    if (!pItem)
        return 0;

    int countHandle = 0;
    while (pItem) {
        pItem = pItem->next;
        countHandle++;
    }

    return countHandle;
}

MediaPlayerPrivate* getPendingVideoHandle()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    // empty list
    if (!gVideoPendingList)
        return 0;

    // get first handle from the list
    MediaPlayerPrivate* mediaPlayer = gVideoPendingList->player;

    struct MediaPlayerPendingList* pItem = gVideoPendingList;
    gVideoPendingList = pItem->next;

    free(pItem);
    pItem = 0;

    LOG(Media, "%s() return handle %p\n", __FUNCTION__, mediaPlayer);
    return mediaPlayer;
}

int getNumberOfPendingVideoHandle()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    struct MediaPlayerPendingList* pItem = gVideoPendingList;
    if (!pItem)
        return 0;

    int countHandle = 0;
    while (pItem) {
        pItem = pItem->next;
        countHandle++;
    }

    return countHandle;
}

struct _HTML5Video {
    char* path;
    char* cookie;
};

// Timer funtions
Eina_Bool timerEmbedStop(void* data)
{
    LOG(Media, "%s()\n", __FUNCTION__);
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->destroyEmbedPlayer();
    return EINA_FALSE;
}

Eina_Bool timerEmbedInvalidateRect(void* data)
{
#ifdef __VIDEO_DEBUG_PRINT /*  check FPS */
    static int fps = 0;
    fps++;
    static struct timeval tp;
    static time_t ptp = 0;
    gettimeofday(&tp, 0);
    if (ptp != tp.tv_sec) {
        ptp = tp.tv_sec;
        LOG(Media, "timerEmbedInvalidateRect [FPS:%d]\n", fps);
        fps = 0;
    }
#endif
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    mediaPlayer->repaint();
    return EINA_TRUE;
}

Eina_Bool timerResumeVideo(void* data)
{
    LOG(Media, "%s()\n", __FUNCTION__);
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(mediaPlayer->getMMPlayer()->mediaPlayerClient());
    if (mediaElement && mediaElement->canPlay())
        mediaElement->togglePlayState();

    return EINA_FALSE;
}

Eina_Bool timerRecvInterrupted(void* data)
{
    LOG(Media, "%s()\n", __FUNCTION__);
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->setStatus(MediaPlayerStatePaused);
    mediaPlayer->setStartedPlaying(false);
    mediaPlayer->videoUpdatePause();

    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(mediaPlayer->getMMPlayer()->mediaPlayerClient());
    if (mediaElement)
        mediaElement->pause();

    return EINA_FALSE;
}

Eina_Bool timerRecvBeginOfStream(void* data)
{
    LOG(Media, "%s()\n", __FUNCTION__);
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->receiveMessageBeginOfStream();

    return EINA_FALSE;
}

Eina_Bool timerMediaMetaData(void* data)
{
    LOG(Media, "%s()\n", __FUNCTION__);
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->setMediaMetaData();

    return EINA_FALSE;
}

Eina_Bool timerUpdateLoadingIcon(void* data)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->updateLoadingIcon();

    return EINA_TRUE;
}

Eina_Bool timerSetMediaError(void* data)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->setMediaError();
    mediaPlayer->exitFullscreen();

    return EINA_FALSE;
}

Eina_Bool timerResizeVideo(void* data)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    MediaPlayerPrivate* mediaPlayer = reinterpret_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->setVideoBuffer(mediaPlayer->getResizingSize());
    mediaPlayer->sizeChanged();
    mediaPlayer->endResizing();

    return EINA_FALSE;
}

Eina_Bool timerRepaintVideo(void* data)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    MediaPlayerPrivate* mediaPlayer = reinterpret_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->setNeedsUpdate(true);
    mediaPlayer->repaint();

    return EINA_FALSE;
}

Eina_Bool timerSetFullscreenVideo(void* data)
{
    LOG(Media, "%s()\n", __FUNCTION__);
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->setFullscreenVideo();

    return EINA_FALSE;
}

Eina_Bool timerProgress(void* data)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return EINA_FALSE;

    mediaPlayer->setProgress();

    return EINA_TRUE;
}

// Callback functions for fullscreen video
void callbackEventFullscreenMouse(void* data, Evas*, Evas_Object*, void*)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return;

    mediaPlayer->toggleFullscreenControlPanel();
}

void callbackEventFullscreenBack(void* data, Evas*, Evas_Object*, void*)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return;

    mediaPlayer->exitFullscreen();
}

void callbackEventFullscreenPlayPause(void* data, Evas*, Evas_Object*, void*)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return;

    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(mediaPlayer->getMMPlayer()->mediaPlayerClient());
    if (!mediaElement)
        return;

    mediaElement->togglePlayState();
}

void callbackEventFullscreenSeekStart(void* data, Evas*, Evas_Object*, void* event)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return;

    Evas_Event_Mouse_Down* pEvent = (Evas_Event_Mouse_Down*)event;
    mediaPlayer->setFullscreenSeekStart(pEvent->output.x);
}

void callbackEventFullscreenSeekMove(void* data, Evas*, Evas_Object*, void* event)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return;

    Evas_Event_Mouse_Move* pEvent = (Evas_Event_Mouse_Move*)event;
    mediaPlayer->setFullscreenSeeking(pEvent->cur.output.x);
}

void callbackEventFullscreenSeekEnd(void* data, Evas*, Evas_Object*, void*)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    if (!mediaPlayer)
        return;

    mediaPlayer->setFullscreenSeekEnd();
}

// data structure for registering ewk callback
struct ewkCallbackNode {
    MediaPlayerPrivate* mediaPlayer;
    Evas_Object* rootView;
    struct ewkCallbackNode* next;
} ewkCallbackNode;

// root nodes for ewk callbacks
struct ewkCallbackNode* ewkCallbackPauseOrResumeRoot = 0;

// ewk callback functions for pause/resume media
void callbackPauseOrResume(void* data, Evas_Object* rootView, void* eventInfo)
{
    struct ewkCallbackNode* node = ewkCallbackPauseOrResumeRoot;
    while (node) {
        if (node->mediaPlayer && node->rootView == rootView)
            node->mediaPlayer->pauseOrResume(*(bool*)eventInfo);
        node = node->next;
    }
}

void addEwkCallback(Evas_Object* rootView, const char* event, Evas_Smart_Cb func, struct ewkCallbackNode** root, void* data)
{
    struct ewkCallbackNode* node;

    node = (struct ewkCallbackNode*)malloc(sizeof(struct ewkCallbackNode));
    if (!node) {
        LOG(Media, "%s() malloc fail!\n", __FUNCTION__);
        return;
    }

    // make a node
    node->mediaPlayer = static_cast<MediaPlayerPrivate*>(data);
    node->rootView = rootView;
    node->next = 0;

    // add evas callback if it is not added
    struct ewkCallbackNode* ptr;
    bool isExist = false;
    ptr = *root;
    while (ptr) {
        // check evas object is in the list
        if (ptr->rootView == rootView) {
            isExist = true;
            break;
        }
        ptr = ptr->next;
    }
    if (!isExist) {
        LOG(Media, "%s() +++++ add evas callback! (%p)\n", __FUNCTION__, rootView);
        evas_object_smart_callback_add(rootView, event, func, 0);
    }

    if (!*root) {
        // make root and add evas callback
        *root = node;
    } else {
        // append the node to last of the linked list
        struct ewkCallbackNode* ptr = *root;
        isExist = false;
        while (ptr) {
            if (ptr->mediaPlayer == node->mediaPlayer) {
                LOG(Media, "%s() already in the list. (mp: %p)", __FUNCTION__, ptr->mediaPlayer);
                isExist = true;
                break;
            }
            if (!ptr->next)
                break;
            ptr = ptr->next;
        }
        if (!isExist)
            ptr->next = node;
    }
}

void delEwkCallback(Evas_Object* rootView, const char* event, Evas_Smart_Cb func, struct ewkCallbackNode** root, void* data)
{
    struct ewkCallbackNode* node;

    if (!*root)
        return;

    if ((*root)->mediaPlayer == data) {
        // remove root node and make root with next node
        node = (*root)->next;
        free(*root);
        *root = node;
    } else {
        // remove matched node and re-link list
        struct ewkCallbackNode* ptr = *root;
        while (node = ptr->next) {
            if (node->mediaPlayer == data) {
                ptr->next = node->next;
                free(node);
                break;
            }
            ptr = ptr->next;
        }
    }

    // del evas callback if evas object is not in the list
    struct ewkCallbackNode* ptr;
    bool isExist = false;
    ptr = *root;
    while (ptr) {
        // check evas object is in the list
        if (ptr->rootView == rootView) {
            isExist = true;
            break;
        }
        ptr = ptr->next;
    }
    if (!isExist) {
        LOG(Media, "%s() ----- del evas callback! (%p)\n", __FUNCTION__, rootView);
        evas_object_smart_callback_del(rootView, event, func);
    }
}

// message callback function for audio and video
static int callbackEmbedMediaMessage(int message, void* param, void* userParam)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(userParam);
    MMMessageParamType* msgParam = static_cast<MMMessageParamType*>(param);
    switch (message) {
    case MM_MESSAGE_ERROR:
        LOG(Media, "%s (%d:MM_MESSAGE_ERROR)\n", __FUNCTION__, message);
        mediaPlayer->receiveMessageError(MediaPlayer::FormatError);
        break;
    case MM_MESSAGE_UNKNOWN:
        LOG(Media, "%s (%d:UNKNOWN)\n", __FUNCTION__, message);
        mediaPlayer->receiveMessageError(MediaPlayer::FormatError);
        break;
    case MM_MESSAGE_RESUMED_BY_REW:
        LOG(Media, "%s (%d:MM_MESSAGE_RESUMED_BY_REW)\n", __FUNCTION__, message);
        mediaPlayer->play();
        break;
    case MM_MESSAGE_FILE_NOT_SUPPORTED:
        LOG(Media, "MM_MESSAGE_FILE_NOT_SUPPORTED %08x\n", message);
        mediaPlayer->receiveMessageError(MediaPlayer::DecodeError);
        break;
    case MM_MESSAGE_FILE_NOT_FOUND:
        LOG(Media, "MM_MESSAGE_FILE_NOT_FOUND %08x\n", message);
        mediaPlayer->receiveMessageError(MediaPlayer::NetworkError);
        break;
    case MM_MESSAGE_DRM_NOT_AUTHORIZED:
        LOG(Media, "MM_MESSAGE_DRM_NOT_AUTHORIZED %08x\n", message);
        mediaPlayer->receiveMessageError(MediaPlayer::FormatError);
        break;
    case MM_MESSAGE_STATE_INTERRUPTED:
        switch (msgParam->code) {
        case MM_MSG_CODE_INTERRUPTED_BY_OTHER_APP:
            LOG(Media, "MM_MSG_CODE_INTERRUPTED_BY_OTHER_APP\n");
            break;
        case MM_MSG_CODE_INTERRUPTED_BY_CALL_START:
            LOG(Media, "MM_MSG_CODE_INTERRUPTED_BY_CALL_START\n");
            break;
        case MM_MSG_CODE_INTERRUPTED_BY_CALL_END:
            LOG(Media, "MM_MSG_CODE_INTERRUPTED_BY_CALL_END\n");
            break;
        case MM_MSG_CODE_INTERRUPTED_BY_EARJACK_UNPLUG:
            LOG(Media, "MM_MSG_CODE_INTERRUPTED_BY_EARJACK_UNPLUG\n");
            break;
        case MM_MSG_CODE_INTERRUPTED_BY_RESOURCE_CONFLICT:
            LOG(Media, "MM_MSG_CODE_INTERRUPTED_BY_RESOURCE_CONFLICT\n");
            break;
        case MM_MSG_CODE_INTERRUPTED_BY_ALARM_START:
            LOG(Media, "MM_MSG_CODE_INTERRUPTED_BY_ALARM_START\n");
            break;
        case MM_MSG_CODE_INTERRUPTED_BY_ALARM_END:
            LOG(Media, "MM_MSG_CODE_INTERRUPTED_BY_ALARM_END\n");
            break;
        }
        ecore_timer_add(0.0, timerRecvInterrupted, mediaPlayer);
        break;
    case MM_MESSAGE_READY_TO_RESUME:
        LOG(Media, "MM_MESSAGE_READY_TO_RESUME %08x\n", message);
        break;
    case MM_MESSAGE_CONNECTING:
        LOG(Media, "MM_MESSAGE_CONNECTING %08x\n", message);
        break;
    case MM_MESSAGE_CONNECTED:
        LOG(Media, "MM_MESSAGE_CONNECTED %08x\n", message);
        break;
    case MM_MESSAGE_CONNECTION_TIMEOUT:
        LOG(Media, "MM_MESSAGE_CONNECTION_TIMEOUT %08x\n", message);
        mediaPlayer->stopInternal();
        break;
    case MM_MESSAGE_UPDATE_SUBTITLE :
        LOG(Media, "%s (%d:MM_MESSAGE_UPDATE_SUBTITLE)\n", __FUNCTION__, message);
        break;
    case MM_MESSAGE_BUFFERING:
        LOG(Media, "%s (%d:MM_MESSAGE_BUFFERING) : %d\n", __FUNCTION__, message, msgParam->connection.buffering);
        mediaPlayer->receiveMessageBuffering(msgParam->connection.buffering);
        break;
    case MM_MESSAGE_BEGIN_OF_STREAM:
        LOG(Media, "%s (%d:MM_MESSAGE_BEGIN_OF_STREAM)\n", __FUNCTION__, message);
        ecore_timer_add(0.0, timerRecvBeginOfStream, mediaPlayer);
        break;
    case MM_MESSAGE_END_OF_STREAM:
        LOG(Media, "%s (%d:MM_MESSAGE_END_OF_STREAM)\n", __FUNCTION__, message);
        mediaPlayer->didEnd();
        break;
    case MM_MESSAGE_STATE_CHANGED:
        switch (msgParam->state.current) {
        case MM_PLAYER_STATE_NONE:
            LOG(Media, "%s (MM_PLAYER_STATE_NONE)\n", __FUNCTION__);
            break;
        case MM_PLAYER_STATE_READY:
            LOG(Media, "%s (MM_PLAYER_STATE_READY)\n", __FUNCTION__);
            break;
        case MM_PLAYER_STATE_PLAYING:
            LOG(Media, "%s (MM_PLAYER_STATE_PLAYING)\n", __FUNCTION__);
            mediaPlayer->hideVideoLoadingIcon();
            mediaPlayer->videoUpdateStart();
            break;
        case MM_PLAYER_STATE_PAUSED:
            LOG(Media, "%s (MM_PLAYER_STATE_PAUSED)\n", __FUNCTION__);
            mediaPlayer->videoUpdatePause();
            mediaPlayer->receiveMessagePaused();
            break;
        }
        break;
        default :
        LOG(Media, "No message %08x\n", message);
        break;
    }
    return MM_ERROR_NONE;
}

// Callback function for receiving video frame
static bool callbackEmbedVideoFrame(void* stream, int streamSize, void* userParam, int width, int height)
{
    MediaPlayerPrivate* mediaPlayer = static_cast<MediaPlayerPrivate*>(userParam);
    if (!mediaPlayer)
        return false;

    if (!stream || streamSize <= 0)
        return false;

    if (mediaPlayer->isResizing())
        return true;

    IntSize contentInfo = mediaPlayer->getContentSize();
    if (contentInfo.width() != width || contentInfo.height() != height) {
        LOG(Media, "%s(): set video buffer", __FUNCTION__);
        mediaPlayer->startResizing(IntSize(width, height));
        ecore_timer_add(0.0, timerResizeVideo, mediaPlayer);
        return true;
    }

    unsigned char* buffer = mediaPlayer->getEmbedCanvasBuffer();
    if (!buffer) {
        LOG(Media, "%s(): buffer is NULL\n", __FUNCTION__);
        return false;
    }

#if ENABLE(TIZEN_WEBKIT2)
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    mediaPlayer->updateFrameBuffer((unsigned char*)buffer, (unsigned char*)stream, streamSize);
#endif
#else
    memcpy(buffer, stream, streamSize); // RGBA frame
    if (mediaPlayer->fullscreen())
        return false; // do not paint embedded video if video mode is fullscreen
#endif

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    mediaPlayer->setNeedsUpdate(true);
#endif

    return true;
}

#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
static Eina_Bool callbackEmbedVideoPixmapUpdate(void* data, int type, void* event) {
    MediaPlayerPrivate* mediaPlayer = reinterpret_cast<MediaPlayerPrivate*>(data);
    mediaPlayer->setNeedsUpdate(true);
    mediaPlayer->repaint();
    return ECORE_CALLBACK_PASS_ON;
}
#endif

PassOwnPtr<MediaPlayerPrivateInterface> MediaPlayerPrivate::create(MediaPlayer* player)
{
    LOG(Media, "%s()\n", __FUNCTION__);
    return adoptPtr(new MediaPlayerPrivate(player));
}

void MediaPlayerPrivate::registerMediaEngine(MediaEngineRegistrar registrar)
{
    LOG(Media, "%s()\n", __FUNCTION__);
    if (isAvailable())
        registrar(create, getSupportedTypes, supportsType, 0, 0, 0);
}

MediaPlayerPrivate::MediaPlayerPrivate(MediaPlayer* player)
    : m_player(player)
    , m_rate(1.0f)
    , m_isEndReached(false)
    , m_volume(0.5f)
    , m_networkState(MediaPlayer::Empty)
    , m_readyState(MediaPlayer::HaveNothing)
    , m_startedPlaying(false)
    , m_isStreaming(false)
    , m_isLocalFile(false)
    , m_size(IntSize())
    , m_visible(false)
    , m_errorOccured(false)
    , m_delayingLoad(false)
    , m_delayingPlay(false)
    , m_playerStatus(MediaPlayerStateNull)
    , m_contentSeekPosition(0)
    , m_contentDuration(0)
    , m_startCalled(false)
    , m_needDestroy(false)
    , m_hasVideo(false)
    , m_hasAudio(false)
    , m_isVideo(false)
    , m_frameBuffer(0)
    , m_contentWidth(0)
    , m_contentHeight(0)
    , m_mmPlayerHandle(0)
    , m_embedVideoUpdateTimer(0)
    , m_resumeVideoTimer(0)
    , m_progressTimer(0)
    , m_embedVideoLoadingTimer(0)
    , m_loadingIconIndex(0)
    , m_backupBuffer(0)
    , m_fullscreenWindow(0)
    , m_fullscreenEventBox(0)
    , m_fullscreenControlPanel(0)
    , m_fullscreenBackButton(0)
    , m_fullscreenPlayPauseButton(0)
    , m_fullscreenProgressBg(0)
    , m_fullscreenProgressBuffered(0)
    , m_fullscreenProgressPtr(0)
    , m_fullscreenCurrentTime(0)
    , m_fullscreenDuration(0)
    , m_isFullscreen(false)
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    , m_videoBufferClient(0)
    , m_damageForVideoBuffer(0)
    , m_damageEventHandler(0)
    , m_nativeWindow(0)
    , m_pixmap(0)
#endif
{
    LOG(Media, "%s()\n", __FUNCTION__);

    m_bufferingProgressbar = 0;
    m_bufferingProgressbarBg = 0;
    m_rootView = 0;
    m_isEmbedVideo = false;
    m_isSizeChanged = false;
    m_suspended = false;
    m_seeking = false;
    m_pX11Id = 0;
    m_rotationAngle = 0;

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    m_acceleratedCompositing = false;
    m_needsUpdate = false;
#if ENABLE(TIZEN_WEBKIT2)
    m_platformLayer = 0;
    /* It is required for create display */
    m_sharedPixmap = SharedPixmapEfl::create(1, 1, true);
#endif
#endif

#if ENABLE(TIZEN_MEDIA_STREAM)
    m_capturedFrame = 0;
    m_capturedSize = 0;
    m_capturedWidth = 0;
    m_capturedHeight = 0;
    m_isMediaStream = false;
    m_mediaStreamTimer = 0;
    m_mediaStreamPlayer = MediaStreamPlayer::create(this);
#endif

#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    Display* display = (Display*)ecore_x_display_get();
    m_nativeWindow = XCreateSimpleWindow(display, XDefaultRootWindow(display),
            0, 0, 1, 1, 0,
            BlackPixel(display, 0), WhitePixel(display, 0));
#endif
}

MediaPlayerPrivate::~MediaPlayerPrivate()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    destroyFullscreenWindow();

    videoUpdateStop();
    hideVideoLoadingIcon();
    if (m_rootView) {
        LOG(Media, "%s() evas_object_smart_callback_del()\n", __FUNCTION__);
        if (ewkCallbackPauseOrResumeRoot)
            delEwkCallback(m_rootView, "html5video,pauseresume", callbackPauseOrResume, &ewkCallbackPauseOrResumeRoot, this);
        m_rootView = 0;
    }

    setNeedDestroy(true);
    destroyEmbedPlayer();
    if (m_frameBuffer)
        free(m_frameBuffer);

#if ENABLE(TIZEN_MEDIA_STREAM)
    if (m_capturedFrame)
        free(m_capturedFrame);
    m_isMediaStream = false;
#endif

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if ENABLE(TIZEN_WEBKIT2)
    m_sharedPixmap.clear();
#endif
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    Display* display = (Display*)ecore_x_display_get();
    if (m_nativeWindow)
        XDestroyWindow(display, m_nativeWindow);
    if (m_damageForVideoBuffer)
        ecore_x_damage_free (m_damageForVideoBuffer);
    if (m_damageEventHandler)
        ecore_event_handler_del (m_damageEventHandler);
    if (m_pixmap)
        XFreePixmap(display, m_pixmap);
#endif
#endif
}

#if ENABLE(TIZEN_MEDIA_STREAM)
static gboolean repaintCameraPreview(void* data)
{
    if (gIsCameraPreviewPainted)
        return FALSE;

    MediaPlayerPrivate* mp = static_cast<MediaPlayerPrivate*>(data);
    if (!mp)
        return FALSE;

    mp->paintCameraPreview();
    mp->repaint();

    return FALSE;
}

void MediaPlayerPrivate::OnVideoCaptured(unsigned char* frame, int size, int width, int height)
{
    if (gIsCameraPreviewPainted)
        return;

    if (m_isMediaStream) {
        if (width <= 0 || height <= 0)
            return;

        if (m_capturedSize != size) {
            if (m_capturedFrame) {
                free(m_capturedFrame);
                m_capturedFrame = 0;
            }
            m_capturedFrame = (unsigned char*)malloc(size);
        }

        memcpy(m_capturedFrame, frame, size);
        m_capturedSize = size;
        m_capturedWidth = width;
        m_capturedHeight = height;

        m_mediaStreamTimer = g_idle_add(repaintCameraPreview, this);
    }
}
#endif

void MediaPlayerPrivate::load(const String& url)
{
    LOG(Media, "%s() %s\n", __FUNCTION__, url.utf8().data());

#if ENABLE(TIZEN_MEDIA_STREAM)
    MediaStreamDescriptor* descriptor = MediaStreamRegistry::registry().lookupMediaStreamDescriptor(url);
    if (descriptor) {
        m_url = url;
        m_isMediaStream = true;
        m_player->setVisible(true);
        updateStates();

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
        if (!platformLayer()) {
            acceleratedRenderingStateChanged();
        }
#endif

        HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
        if (mediaElement) {
            LOG(Media, "%s() pause media.\n", __FUNCTION__);
            mediaElement->setMuted(true);
            mediaElement->play();
        }

        return;
    }
#endif

    m_url = url;

#if ENABLE(TIZEN_FILE_SYSTEM)
    if (m_url.contains("filesystem:")) {
        AsyncFileSystem::Type type;
        String filePath;
        const KURL filesystemURL(ParsedURLString, m_url.utf8().data());
        DOMFileSystemBase::crackFileSystemURL(filesystemURL, type, filePath);
        m_url = "file://" + LocalFileSystem::localFileSystem().fileSystemBasePath() + filePath;
        LOG_ERROR("[MediaPlayerPrivate::load] %s", m_url.utf8().data());
    }
#endif

    if (m_url.startsWith("rtsp://"))
        m_isStreaming = true;
    else
        m_isStreaming = false;

    if (m_url.startsWith("file://"))
        m_isLocalFile = true;
    else
        m_isLocalFile = false;

    m_startedPlaying = false;
    m_delayingLoad = true;
    m_contentSeekPosition = 0;
    m_contentDuration = 0;
    m_errorOccured = false;
    m_needDestroy = false;
    m_delayingPlay = false;

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    if (!platformLayer())
        acceleratedRenderingStateChanged();
#endif

    setRootView();
    setIsVideo();

    if (isVideo() && !m_isEmbedVideo) {
        // external video
        LOG(Media, "%s() external video\n", __FUNCTION__);
        updateStates();

        // set media control pause
        HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
        if (mediaElement && !mediaElement->canPlay()) {
            LOG(Media, "%s() pause media.\n", __FUNCTION__);
            mediaElement->togglePlayState();
        }

        repaint(); // paint video rect after load finish
    } else {
        // embedded video & audio
        LOG(Media, "%s() embedded video or audio\n", __FUNCTION__);
        if (m_networkState != MediaPlayer::Loading) {
            m_networkState = MediaPlayer::Loading;
            m_player->networkStateChanged();
        }
        if (m_readyState != MediaPlayer::HaveNothing) {
            m_readyState = MediaPlayer::HaveNothing;
            m_player->readyStateChanged();
        }

        m_delayingLoad = false;
        internalPlay();
    }
}

void MediaPlayerPrivate::commitLoad()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (isVideo() && m_isEmbedVideo)
        internalPlay();
    else
        updateStates();
}

void MediaPlayerPrivate::setRootView()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (m_player->frameView()) {
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
        if (m_player->mediaPlayerClient()) {
            Document* document = m_player->mediaPlayerClient()->mediaPlayerOwningDocument();
            if (document && document->settings())
                m_isEmbedVideo = document->settings()->acceleratedCompositingForVideoEnabled()
                                    && document->settings()->acceleratedCompositingEnabled();
        }
#endif
        m_rootView = evas_object_smart_parent_get(m_player->frameView()->root()->evasObject());
        if (!m_rootView) {
            LOG(Media, "%s() cannot get web view.\n", __FUNCTION__);
            return;
        }
        // always register for all media.
        addEwkCallback(m_rootView, "html5video,pauseresume", callbackPauseOrResume, &ewkCallbackPauseOrResumeRoot, this);
    }
}

void MediaPlayerPrivate::prepareToPlay()
{
    LOG(Media, "%s() readyState: %d, networkState: %d\n", __FUNCTION__, m_readyState, m_networkState);

    if (m_readyState == MediaPlayer::HaveMetadata) {
        m_readyState = MediaPlayer::HaveFutureData;
        m_player->readyStateChanged();
    }

    if (m_delayingLoad) {
        m_delayingLoad = false;
        commitLoad();
    }
}

void MediaPlayerPrivate::play()
{
    LOG(Media, "%s()\n", __FUNCTION__);

#if ENABLE(TIZEN_MEDIA_STREAM)
    if (m_isMediaStream) {
        MediaStreamDescriptor* descriptor = MediaStreamRegistry::registry().lookupMediaStreamDescriptor(m_url);
        if (descriptor)
            m_mediaStreamPlayer->start(descriptor);
        m_startedPlaying = true;
        return;
    }
#endif

    if (!m_url || m_url.length() <= 0)
        return;
#if !ENABLE(TIZEN_WEBKIT2)
    // in case of webkit2, can not get rootView. (currently ACCELERATED_COMPOSITING is disabled)
    if (!m_rootView) {
        LOG(Media, "%s() m_rootView is null.\n", __FUNCTION__);
        setRootView();
    }
#endif
    if (!m_isEmbedVideo && isVideo()) {
        updateStates();

        if (m_startedPlaying) // prevent executing external video-player twice
            return;

        executeExternalPlayer();

        m_startedPlaying = true;
        return;
    }

    // initialize player again if it is destoyed
    if (!m_mmPlayerHandle) {
        LOG(Media, "%s() MediaPlayerStateDestroyed\n", __FUNCTION__);
        internalPlay();
        return;
    }

    if (m_readyState < MediaPlayer::HaveMetadata) {
        LOG(Media, "%s() can not play immediately. Should be wait for ready.\n", __FUNCTION__);
        m_delayingPlay = true;
        return;
    }

    if (!m_startCalled) { // mm_player_start required for the first time
        LOG(Media, "%s() play!\n", __FUNCTION__);
        if (mm_player_start(m_mmPlayerHandle) == MM_ERROR_NONE) {
            setStatus(MediaPlayerStatePlaying);
            m_startCalled = true;
            showFullscreenControlPanel();
            return;
        }

        LOG(Media, "return error from mm_player_start\n");
    } else {
        LOG(Media, "%s() Try resume\n", __FUNCTION__);
        if (mm_player_resume(m_mmPlayerHandle) == MM_ERROR_NONE) {
            setStatus(MediaPlayerStatePlaying);
            showFullscreenControlPanel();
            return;
        }

        LOG(Media, "return error from mm_player_resume\n");
    }

    // could not play media
    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
    if (mediaElement && !mediaElement->canPlay()) {
        LOG(Media, "%s() pause media.\n", __FUNCTION__);
        mediaElement->togglePlayState();
    }
}

void MediaPlayerPrivate::pause()
{
    LOG(Media, "%s()\n", __FUNCTION__);

#if ENABLE(TIZEN_MEDIA_STREAM)
    if (m_isMediaStream) {
        m_mediaStreamPlayer->stop();
        m_startedPlaying = false;
        return;
    }
#endif
 
    m_delayingPlay = false;

    if (!m_mmPlayerHandle)
        return;

    LOG(Media, "url = %s\n", m_url.utf8().data());
    if (mm_player_pause(m_mmPlayerHandle) != MM_ERROR_NONE) {
        LOG(Media, "%s return error from mm_player_pause\n", __FUNCTION__);
        stopInternal();
        return;
    }
    m_startedPlaying = false;

    if (m_readyState >= MediaPlayer::HaveMetadata) {
        setStatus(MediaPlayerStatePaused);
        showFullscreenControlPanel();
    }
}

float MediaPlayerPrivate::duration() const
{
    // infinite duration means live stream
    if (m_isStreaming)
        return numeric_limits<float>::infinity();

    return m_contentDuration / 1000.0;
}

float MediaPlayerPrivate::currentTime() const
{
    if (m_isEndReached && m_contentDuration > 0)
        return m_contentDuration / 1000.0;

    return m_contentSeekPosition / 1000.0;
}

void MediaPlayerPrivate::setProgress()
{
    if (!m_mmPlayerHandle)
        return;

    if (getStatus() != MediaPlayerStatePlaying)
        return;

    if (m_embedVideoLoadingTimer)
        return;

    if (m_seeking)
        return;

    int position = 0;
    if (mm_player_get_position(m_mmPlayerHandle, MM_PLAYER_POS_FORMAT_TIME, &position) == MM_ERROR_NONE) {
        if (position > 0) {
            m_contentSeekPosition = position;
            setFullscreenCurrentTime(m_contentSeekPosition);
        }
    }

    // in case of fullscreen, display buffering progress.
    if (m_isFullscreen)
        maxTimeLoaded();
}

void MediaPlayerPrivate::seek(float time)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (time < 0.0)
        return;
    if (!duration())
        return;
    if (time != duration()) {
        LOG(Media, "%s() time != duration\n", __FUNCTION__);
        m_isEndReached = false;
    }

    m_contentSeekPosition = static_cast<int>(time * 1000);
    if (m_mmPlayerHandle)
        mm_player_set_position(m_mmPlayerHandle, MM_PLAYER_POS_FORMAT_TIME, m_contentSeekPosition);

    // timeChanged should be needed to update the progress bar&current time after seeking.
    // To inform that the seeking is ended.
    timeChanged();
}

void MediaPlayerPrivate::cancelSeek()
{
    notImplemented();
}

bool MediaPlayerPrivate::paused() const
{
    LOG(Media, "%s()\n", __FUNCTION__);

#if ENABLE(TIZEN_MEDIA_STREAM)
    if (m_isMediaStream)
        return !m_startedPlaying;
#endif

    // in case of external video
    if (isVideo() && !m_isEmbedVideo)
        return !m_startedPlaying;

    // in case of embedded video or audio
    return (m_playerStatus != MediaPlayerStatePlaying);
}

bool MediaPlayerPrivate::seeking() const
{
    LOG(Media, "%s()\n", __FUNCTION__);

    return false;
}

// Returns the size of the video
IntSize MediaPlayerPrivate::naturalSize() const
{
    if (!hasVideo()) // audio
        return IntSize(0, 0);

    // return media size if it's available
    if (m_contentWidth > 0 && m_contentHeight > 0)
        return IntSize(m_contentWidth, m_contentHeight);

    // These values are specified in the spec.
    static const int cDefaultWidth = 300;
    static const int cDefaultHeight = 150;

    return IntSize(cDefaultWidth, cDefaultHeight);
}

bool MediaPlayerPrivate::isVideo() const
{
    return m_isVideo;
}

bool MediaPlayerPrivate::hasVideo() const
{
    if (!isVideo())
        return false;

    return m_hasVideo;
}

bool MediaPlayerPrivate::hasAudio() const 
{
    return m_hasAudio;
}

void MediaPlayerPrivate::setIsVideo()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
    if (mediaElement)
        m_isVideo = mediaElement->isVideo();
}

void MediaPlayerPrivate::setVolume(float volume)
{
    LOG(Media, "%s() volume: %f\n", __FUNCTION__, volume);

    m_volume = volume;

    MMPlayerVolumeType volumeInformation;
    memset(&volumeInformation, 0, sizeof(MMPlayerVolumeType));

    for (int nCount = 0; nCount < MM_CHANNEL_NUM; nCount++)
        volumeInformation.level[nCount] = volume;

    if (!m_mmPlayerHandle)
        return;

    if (mm_player_set_volume(m_mmPlayerHandle, &volumeInformation) != MM_ERROR_NONE)
        LOG(Media, "%s fail mm_player_set_volume\n", __FUNCTION__);
}

void MediaPlayerPrivate::setMuted(bool muted)
{
    LOG(Media, "%s()\n", __FUNCTION__);

#if ENABLE(TIZEN_MEDIA_STREAM)
    if (m_isMediaStream) {
        m_mediaStreamPlayer->setAudioMute(muted);
        return;
    }
#endif

    if (!m_mmPlayerHandle)
        return;

    if (mm_player_set_mute(m_mmPlayerHandle, static_cast<int>(muted)) != MM_ERROR_NONE)
        LOG(Media, "%s fail mm_player_set_mute \n", __FUNCTION__);
}

void MediaPlayerPrivate::volumeChanged()
{
    notImplemented();
}

void MediaPlayerPrivate::setRate(float rate)
{
    LOG(Media, "%s() rate: %f\n", __FUNCTION__, rate);

    if (!m_mmPlayerHandle || !m_isLocalFile)
        return;

    if (mm_player_set_play_speed(m_mmPlayerHandle, rate) != MM_ERROR_NONE) {
        LOG(Media, "%s() error set rate\n", __FUNCTION__);
        return;
    }

    m_rate = rate;
}

int MediaPlayerPrivate::dataRate() const
{
    notImplemented();
    return 1;
}

MediaPlayer::NetworkState MediaPlayerPrivate::networkState() const
{
    LOG(Media, "%s()\n", __FUNCTION__);

    return m_networkState;
}

MediaPlayer::ReadyState MediaPlayerPrivate::readyState() const
{
    LOG(Media, "%s()\n", __FUNCTION__);

    return m_readyState;
}

PassRefPtr<TimeRanges> MediaPlayerPrivate::buffered() const
{
    RefPtr<TimeRanges> timeRanges = TimeRanges::create();
    float loaded = maxTimeLoaded();

    if (!m_errorOccured && !m_isStreaming && loaded > 0)
        timeRanges->add(0, loaded);

    return timeRanges.release();
}

float MediaPlayerPrivate::maxTimeBuffered() const
{
    // rtsp streams are not buffered
    return m_isStreaming ? 0 : maxTimeLoaded();
}

float MediaPlayerPrivate::maxTimeSeekable() const
{
    // infinite duration means live stream
    if (m_isStreaming)
        return numeric_limits<float>::infinity();

    if (m_networkState == MediaPlayer::Loaded)
        return duration();

    return maxTimeLoaded();
}

float MediaPlayerPrivate::maxTimeLoaded() const
{
    // can not get buffering position in case of local file
    if (m_isLocalFile)
        return duration();

    if (!m_mmPlayerHandle)
        return 0.0;

    int startPos = 0;
    int stopPos = 0;
    mm_player_get_buffer_position(m_mmPlayerHandle, MM_PLAYER_POS_FORMAT_PERCENT, &startPos, &stopPos);
    setFullscreenBuffered(stopPos);

    return duration() * (stopPos / 100.0);
}

unsigned MediaPlayerPrivate::bytesLoaded() const
{
    notImplemented();
    return 1;
}

bool MediaPlayerPrivate::totalBytesKnown() const
{
    notImplemented();
    return totalBytes() > 0;
}

unsigned MediaPlayerPrivate::totalBytes() const
{
    notImplemented();
    return 1;
}

void MediaPlayerPrivate::cancelLoad()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    stop();
}

void MediaPlayerPrivate::updateStates()
{
    LOG(Media, "%s()\n", __FUNCTION__);
    
    if (m_networkState != MediaPlayer::Loaded) {
        m_networkState = MediaPlayer::Loaded;
        m_player->networkStateChanged();
    }
    if (m_readyState != MediaPlayer::HaveEnoughData) {
        m_readyState = MediaPlayer::HaveEnoughData;
        m_player->readyStateChanged();
    }
}

void MediaPlayerPrivate::loadStateChanged()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    updateStates();
}

void MediaPlayerPrivate::rateChanged()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    updateStates();
}

void MediaPlayerPrivate::sizeChanged()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    m_player->sizeChanged();
}

void MediaPlayerPrivate::timeChanged()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    m_player->timeChanged();
}

void MediaPlayerPrivate::didEnd()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    m_isEndReached = true;
    timeChanged();
}

void MediaPlayerPrivate::loadingFailed()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (m_networkState != MediaPlayer::NetworkError) {
        m_networkState = MediaPlayer::NetworkError;
        m_player->networkStateChanged();
    }
    if (m_readyState != MediaPlayer::HaveNothing) {
        m_readyState = MediaPlayer::HaveNothing;
        m_player->readyStateChanged();
    }
    stop();
}

void MediaPlayerPrivate::setSize(const IntSize& size)
{
    m_size = size;
}

void MediaPlayerPrivate::setVisible(bool visible)
{ 
    m_visible = visible;

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    if (!m_isEmbedVideo)
        return;
#endif
}

void MediaPlayerPrivate::repaint()
{
    if (m_isFullscreen)
        return;

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if !USE(TIZEN_TEXTURE_MAPPER)
    if (isVideo() && m_platformLayer && supportsAcceleratedRendering())
        m_platformLayer->setNeedsDisplayInRect(FloatRect(0, 0, m_contentWidth, m_contentHeight));
#else
#if ENABLE(TIZEN_WEBKIT2)
    if (isVideo() && supportsAcceleratedRendering())
        m_platformLayer->setContentsToMedia(this);
#endif
#endif
#endif

    m_player->repaint();
}

#if ENABLE(TIZEN_MEDIA_STREAM)
void MediaPlayerPrivate::paintCameraPreview()
{
    gIsCameraPreviewPainted = true;

    callbackEmbedVideoFrame(m_capturedFrame, m_capturedSize, this, m_capturedWidth, m_capturedHeight);

    gIsCameraPreviewPainted = false;
}
#endif // ENABLE(TIZEN_MEDIA_STREAM)

void MediaPlayerPrivate::paint(GraphicsContext* context, const IntRect& rect)
{
    if (context->paintingDisabled()) {
        LOG(Media, "disabled\n");
        return;
    }

#if ENABLE(TIZEN_WAC_CAMERA_SUPPORT)
    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
    CameraManager* cameramManager = 0;

    if (mediaElement && mediaElement->getCamera()) {
        cameramManager = mediaElement->getCamera();

        if (!cameramManager->getStreamBuffer())
             return;

        int stride = 0;
        cairo_surface_t* surface;
        cairo_format_t cairoFormat = CAIRO_FORMAT_ARGB32;

        stride = cairo_format_stride_for_width(cairoFormat, cameramManager->getWidth());
        surface = cairo_image_surface_create_for_data(cameramManager->getStreamBuffer(), CAIRO_FORMAT_ARGB32,
                                                      cameramManager->getWidth(), cameramManager->getHeight(),
                                                      stride);

        if (cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS) {
            LOG(Media, "%s : Error cairo_surface_status\n", __FUNCTION__);
            return;
        }

        int posX = 0;
        int posY = 0;
        int widthForDisplay = 0;
        int heightForDisplay = 0;

        widthForDisplay = rect.width();
        heightForDisplay = cameramManager->getHeight() * rect.width() / cameramManager->getWidth();

        if (heightForDisplay > rect.height()) {
            widthForDisplay = widthForDisplay * rect.height() / heightForDisplay;
            heightForDisplay = rect.height();
        }

        posX = rect.x() + (rect.width() - widthForDisplay) / 2;
        posY = rect.y() + (rect.height() - heightForDisplay) / 2;

        cairo_t* cr = context->platformContext()->cr();
        cairo_save(cr);
        cairo_translate(cr, posX, posY);
        cairo_rectangle(cr, 0, 0, cameramManager->getWidth(), cameramManager->getHeight());
        cairo_fill(cr);
        int scaleFactorX = 0;
        int scaleFactorY = 0;
        scaleFactorX = widthForDisplay * 100 / cameramManager->getWidth();
        scaleFactorY = heightForDisplay * 100 / cameramManager->getHeight();
        cairo_scale(cr, static_cast<double>(scaleFactorX) / 100, static_cast<double>(scaleFactorY) / 100);
        cairo_set_source_surface(cr, surface, 0, 0);
        cairo_paint(cr);
        cairo_restore(cr);
        cairo_surface_destroy(surface);
        return;
    }
#endif

    if (!m_player->visible())
        return;

    m_frame = rect;

    if (isVideo()) {
        if (m_isEmbedVideo) {
            /* paint for capture api */
            cairo_t* cr = context->platformContext()->cr();
            cairo_surface_t* videoSurface;
            videoSurface = cairo_image_surface_create_for_data(m_frameBuffer, CAIRO_FORMAT_ARGB32,
                                                 m_contentWidth, m_contentHeight, m_contentWidth * 4);
            cairo_save(cr);
            cairo_rectangle(cr, rect.x(), rect.y(), rect.width(), rect.height());
            cairo_set_source_surface(cr, videoSurface, 0, 0);
            cairo_fill(cr);
            cairo_restore(cr);
            cairo_surface_destroy(videoSurface);
        } else {
            if (!m_bufferingProgressbar) {
                /* Black screen & Play Icon */
                cairo_t* cr = context->platformContext()->cr();
                cairo_surface_t* buttonImage;
                buttonImage = cairo_image_surface_create_from_png(html5VideoPlayIcon);
                double buttonWidth = cairo_image_surface_get_width(buttonImage);
                double buttonHeight = cairo_image_surface_get_height(buttonImage);
                double x = (rect.width() - buttonWidth) / 2.0;
                double y = (rect.height() - buttonHeight) / 2.0;

                cairo_save(cr);
                cairo_translate(cr, rect.x(), rect.y());
                cairo_rectangle(cr, 0, 0, rect.width(), rect.height());
                cairo_set_source_rgb(cr, (double)0.0, (double)0.0, (double)0.0);
                cairo_fill(cr);
                cairo_set_source_surface(cr, buttonImage, x, y);
                cairo_paint(cr);
                cairo_restore(cr);
                cairo_surface_destroy(buttonImage);
            } else {
                /* black screen  */
                cairo_t* cr = context->platformContext()->cr();
                cairo_save(cr);
                cairo_rectangle(cr, rect.x(), rect.y(), rect.width(), rect.height());
                cairo_set_source_rgb(cr, (double)0.0, (double)0.0, (double)0.0);
                cairo_fill(cr);
                cairo_restore(cr);
            }
        }
    }
}

void MediaPlayerPrivate::paintCurrentFrameInContext(GraphicsContext* context, const IntRect& rect)
{
#if !ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    unsigned char* buffer = getEmbedCanvasBuffer();
    if (!buffer) {
        LOG(Media, "%s(): buffer is NULL\n", __FUNCTION__);
        return;
    }
#endif

    if (m_contentWidth <= 0 || m_contentHeight <= 0) {
        LOG(Media, "%s(): m_contentWidth <= 0 || m_contentHeight <= 0\n", __FUNCTION__);
        return;
    }

#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    Display* display = (Display*)ecore_x_display_get();
    cairo_surface_t* surface = cairo_xlib_surface_create(display, m_pixmap, DefaultVisual(display, DefaultScreen(display)), m_contentWidth, m_contentHeight);
#else
    int stride = cairo_format_stride_for_width(CAIRO_FORMAT_ARGB32, m_contentWidth);
    cairo_surface_t* surface = cairo_image_surface_create_for_data(buffer, CAIRO_FORMAT_ARGB32, m_contentWidth, m_contentHeight, stride);
#endif

    if (cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS) {
        LOG(Media, "%s : Error cairo_surface_status\n", __FUNCTION__);
        return;
    }

#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    double w = m_contentWidth;
    double h = m_contentHeight;
#else
    double w = cairo_image_surface_get_width(surface);
    double h = cairo_image_surface_get_height(surface);
#endif
    double x = (rect.width() - w) / 2.0;
    double y = (rect.height() - h) / 2.0;

    cairo_t* cr = context->platformContext()->cr();
    cairo_save(cr);

    cairo_translate(cr, rect.x(), rect.y());
    cairo_rectangle(cr, 0, 0, rect.width(), rect.height());
    cairo_fill(cr);

    cairo_set_source_surface(cr, surface, x, y);
    cairo_paint(cr);

    cairo_restore(cr);
    cairo_surface_destroy(surface);
}

static HashSet<String> mimeTypeCache()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    static HashSet<String> cache;
    static bool typeListInitialized = false;

    if (!typeListInitialized) {
        cache.add(String("audio/3gpp"));
        cache.add(String("audio/3gpp2"));
        cache.add(String("audio/aac"));
        cache.add(String("audio/mp3"));
        cache.add(String("audio/mp4"));
        cache.add(String("audio/mpeg"));
        cache.add(String("audio/ogg"));
        cache.add(String("audio/wav"));
        cache.add(String("audio/webm"));
        cache.add(String("audio/x-m4a"));
        cache.add(String("audio/x-midi"));
        cache.add(String("audio/x-mpeg"));
        cache.add(String("audio/x-ogg"));
        cache.add(String("audio/x-vorbis"));
        cache.add(String("audio/x-vorbis+ogg"));
        cache.add(String("audio/x-wav"));

        cache.add(String("video/m4v"));
        cache.add(String("video/mp4"));
        cache.add(String("video/mpeg"));
        cache.add(String("video/ogg"));
        cache.add(String("video/webm"));
        cache.add(String("video/x-m4v"));
        cache.add(String("video/x-ogg"));
        cache.add(String("video/x-theora"));
        cache.add(String("video/x-theora+ogg"));

        cache.add(String("application/vnd.apple.mpegurl"));
    }

    return cache;
}

void MediaPlayerPrivate::getSupportedTypes(HashSet<String>& types)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    types = mimeTypeCache();
}

MediaPlayer::SupportsType MediaPlayerPrivate::supportsType(const String& type, const String& codecs)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (type.isNull() || type.isEmpty())
        return MediaPlayer::IsNotSupported;

    // spec says we should not return "probably" if the codecs string is empty
    if (mimeTypeCache().contains(type))
        return codecs.isEmpty() ? MediaPlayer::MayBeSupported : MediaPlayer::IsSupported;

    return MediaPlayer::IsNotSupported;
}

bool MediaPlayerPrivate::supportsFullscreen() const
{
    LOG(Media, "%s()\n", __FUNCTION__);

    return hasVideo();
}

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if USE(TIZEN_TEXTURE_MAPPER)
void MediaPlayerPrivate::paintToTextureMapper(TextureMapper* textureMapper, const FloatRect& targetRect, const TransformationMatrix& matrix, float opacity, BitmapTexture* mask)
{
    IntSize contentSize(m_contentWidth, m_contentHeight);

    if (!m_videoTexture)
        m_videoTexture = textureMapper->createTexture();

    if (m_textureSize != contentSize) {
        m_textureSize.setWidth(m_contentWidth);
        m_textureSize.setHeight(m_contentHeight);
        m_videoTexture->reset(m_textureSize, false);
    }

    if (m_needsUpdate) {
        IntRect target(0, 0, m_textureSize.width(), m_textureSize.height());
        m_videoTexture->updateContents(m_frameBuffer, target);
        m_needsUpdate = false;
    }

    TextureMapperGL* texmapGL = static_cast<TextureMapperGL*>(textureMapper);
    texmapGL->drawTexture(*m_videoTexture.get(), targetRect, matrix, opacity, mask);
}

PlatformLayer* MediaPlayerPrivate::platformLayer() const
{
    return const_cast<MediaPlayerPrivate*>(this);
}
#else
bool MediaPlayerPrivate::supportsAcceleratedRendering() const
{
    return true;
}

void MediaPlayerPrivate::acceleratedRenderingStateChanged()
{
    if (!m_player)
        return;

    MediaPlayerClient* client = m_player->mediaPlayerClient();
    if (!client)
        return;

    bool composited = client->mediaPlayerRenderingCanBeAccelerated(m_player);
    if (composited == m_acceleratedCompositing)
        return;

    m_acceleratedCompositing = composited;
    if (m_acceleratedCompositing && !m_platformLayer.get()) {
        LOG(AcceleratedCompositing, "[%p] MediaPlayerPrivate::%s()\n", this, __FUNCTION__);
        m_platformLayer = EflLayer::create(0);
        m_platformLayer->setContentsToVideo(this);
    }
}

PlatformLayer* MediaPlayerPrivate::platformLayer() const
{
    return m_acceleratedCompositing ? m_platformLayer.get() : 0;
}
#endif // USE(TIZEN_TEXTURE_MAPPER)

void MediaPlayerPrivate::setVideoRect()
{
    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
    if (!mediaElement || !mediaElement->renderer())
        return;

    RenderBox* renderer = toRenderBox(mediaElement->renderer());
    if (!renderer)
        return;

    int x = renderer->offsetLeft();
    int y = renderer->offsetTop();
    int w = renderer->offsetWidth();
    int h = renderer->offsetHeight();

    m_frame.setX(x);
    m_frame.setY(y);
    m_frame.setWidth(w);
    m_frame.setHeight(h);
}
#endif

void MediaPlayerPrivate::internalPlay()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (!addMediaHandle(this)) {
        // Media handle does not removed immediately
        // Add this MediaPlayerPrivate handle to pending list
        // keep initializing after destroy another handle
        addPendingMediaHandle(this);
        return;
    }

    m_startCalled = false;

    setStatus(MediaPlayerStateInit);

    if (!m_mmPlayerHandle) {
        if (mm_player_create(&m_mmPlayerHandle) != MM_ERROR_NONE) {
            LOG(Media, "%s return error from mm_player_create\n", __FUNCTION__);
            return;
        }
    }
    mm_session_init(MM_SESSION_TYPE_SHARE);

    initializeVideoPlayer();
    if (mm_player_realize(m_mmPlayerHandle) != MM_ERROR_NONE) {
        LOG(Media, "%s return error from mm_player_realize\n", __FUNCTION__);
        m_networkState = MediaPlayer::NetworkError;
        setMediaError();
        return;
    }

    // set seek positon if the previous video position is available
    if (m_contentSeekPosition > 0) {
        LOG(Media, "%s continue playing... position: %d\n", __FUNCTION__, m_contentSeekPosition);
        mm_player_set_position(m_mmPlayerHandle, MM_PLAYER_POS_FORMAT_TIME, m_contentSeekPosition);
        if (isVideo()) {
            char* pErrorName = 0;
            int error = MM_ERROR_NONE;

            error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName, "display_visible", 0, static_cast<void*>(0));
            if (error != MM_ERROR_NONE) {
                LOG(Media, "%s failed mm_player_set_attribute\n", __FUNCTION__);
                if (pErrorName) {
                    free(pErrorName);
                    pErrorName = 0;
                }
            }
        }
    }

    // hide display in case of audio tag
    if (!isVideo()) {
        LOG(Media, "%s() hide display surface!!\n", __FUNCTION__);
        char* pErrorName = 0;
        int error = MM_ERROR_NONE;

        error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName, "display_surface_type", MM_DISPLAY_SURFACE_NULL, static_cast<void*>(0));
        if (error != MM_ERROR_NONE) {
            LOG(Media, "%s failed mm_player_set_attribute\n", __FUNCTION__);
            if (pErrorName) {
                free(pErrorName);
                pErrorName = 0;
            }
        }
    }

    // embedded video & audio played more than once or
    // in case of m3u: m3u does not support pre-load by mm_player_pause
    if (m_readyState >= MediaPlayer::HaveMetadata || m_url.endsWith(".m3u", 0) || m_url.endsWith(".m3u8", 0)) {
        if (mm_player_start(m_mmPlayerHandle) != MM_ERROR_NONE) {
            LOG(Media, "%s return error from mm_player_start\n", __FUNCTION__);
            HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
            if (mediaElement && !mediaElement->canPlay()) {
                LOG(Media, "%s() pause media.\n", __FUNCTION__);
                mediaElement->togglePlayState();
            }
            return;
        }
        m_startCalled = true;
        setStatus(MediaPlayerStatePlaying);
        showFullscreenControlPanel();
    } else {
        // explicit load operation for audio and embedded video
        if (mm_player_pause(m_mmPlayerHandle) != MM_ERROR_NONE) {
            LOG(Media, "%s return error from mm_player_pause\n", __FUNCTION__);
            return;
        }
    }

    // start progress timer
    if (!m_progressTimer)
        m_progressTimer = ecore_timer_add(cProgressTime, timerProgress, this);

    // set initial volume
    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
    if (mediaElement)
        setVolume(mediaElement->volume());
}

void MediaPlayerPrivate::videoUpdateStart()
{
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    return; // not required when using pixmap buffer
#endif // ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)

    LOG(Media, "%s()\n", __FUNCTION__);

    if (!isVideo())
        return; /* use video update timer when only video element. */

    if (!m_mmPlayerHandle) {
        videoUpdateStop();
        return;
    }

    if (m_embedVideoUpdateTimer > 0)
         ecore_timer_thaw(m_embedVideoUpdateTimer);
    else
        m_embedVideoUpdateTimer = ecore_timer_add(cVideoFPS, timerEmbedInvalidateRect, this);
}

void MediaPlayerPrivate::videoUpdatePause()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (m_embedVideoUpdateTimer > 0)
         ecore_timer_freeze(m_embedVideoUpdateTimer);
}

void MediaPlayerPrivate::videoUpdateStop()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (m_embedVideoUpdateTimer > 0) {
        ecore_timer_del(m_embedVideoUpdateTimer);
        m_embedVideoUpdateTimer = 0;
    }
}

void MediaPlayerPrivate::executeExternalPlayer()
{
    LOG(Media, "%s()\n", __FUNCTION__);

#if USE(SOUP)
    struct _HTML5Video html5video;

    if (m_isLocalFile)
        html5video.path = soup_uri_decode(m_url.utf8().data());
    else {
        html5video.path = static_cast<char*>(malloc(m_url.utf8().length() + 1));
        if (!html5video.path) {
            LOG(Media, "%s() malloc fail!\n", __FUNCTION__);
            return;
        }
        memcpy(html5video.path, m_url.utf8().data(), m_url.utf8().length() + 1);
    }

    SoupSession* session = ResourceHandle::defaultSession();
    SoupCookieJar* cookieJar = SOUP_COOKIE_JAR(soup_session_get_feature(session, SOUP_TYPE_COOKIE_JAR));
    SoupURI* uri = soup_uri_new(m_url.utf8().data());
    EINA_SAFETY_ON_NULL_RETURN(uri);
    html5video.cookie = soup_cookie_jar_get_cookies(cookieJar, uri, FALSE);

#if !ENABLE(TIZEN_WEBKIT2)
    // webkit1: use evas callback call
    evas_object_smart_callback_call(m_rootView, "html5video,request", &html5video);
#else
    // webkit2: use webkit2 callback
    m_player->frameView()->frame()->loader()->client()->postProcessHTML5Video(m_url, String(html5video.cookie));
#endif

    if (html5video.path) {
        if (m_isLocalFile)
            g_free(html5video.path);
        else
            free(html5video.path);
    }
    soup_uri_free(uri);
    if (html5video.cookie)
        g_free(html5video.cookie);
#endif // USE(SOUP)
}

void MediaPlayerPrivate::enterFullscreen()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (!m_isEmbedVideo)
        return;

    if (!m_fullscreenWindow)
        createFullscreenWindow();

    restartVideoPlayer(true);

    setFullscreenVideo();

    evas_object_show(m_fullscreenWindow);
}

void MediaPlayerPrivate::exitFullscreen()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (!m_isEmbedVideo || !m_fullscreenWindow)
        return;

    evas_object_hide(m_fullscreenWindow);

    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
    if (mediaElement)
        mediaElement->exitFullscreen();

    restartVideoPlayer(false);
}

void MediaPlayerPrivate::restartVideoPlayer(bool isFullscreen)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    // stop embedded player handle
    destroyEmbedPlayer();

    m_isFullscreen = isFullscreen;

    // continue playing if it's fullscreen
    if (m_isFullscreen) {
        pauseAllPlayers();
        internalPlay();
    }
}

void MediaPlayerPrivate::pauseAllPlayers()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    int i;

    // pause video
    for (i = 0; i < cMaxVideoHandle; i++) {
        if (gVideoPlayer[i]) {
            LOG(Media, "%s() video %p pause\n", __FUNCTION__, gVideoPlayer[i]);
            gVideoPlayer[i]->pausePlayer();
        }
    }

    // pause audio
    for (i = 0; i < cMaxAudioHandle; i++) {
        if (gAudioPlayer[i]) {
            LOG(Media, "%s() audio %p pause\n", __FUNCTION__, gAudioPlayer[i]);
            gAudioPlayer[i]->pausePlayer();
        }
    }
}

void MediaPlayerPrivate::pausePlayer()
{
    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
    if (mediaElement && !mediaElement->canPlay()) {
        LOG(Media, "%s() pause media.\n", __FUNCTION__);
        mediaElement->togglePlayState();
    }
}

void MediaPlayerPrivate::setVideoBuffer(IntSize sizeBuffer)
{
    LOG(Media, "%s() %d, %d\n", __FUNCTION__, sizeBuffer.width(), sizeBuffer.height());

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    setNeedsUpdate(false);
#endif

    if (m_frameBuffer) {
        free(m_frameBuffer);
        m_frameBuffer = 0;
    }

    // remove m_backupBuffer because m_frameBuffer will be changed.
    if (m_backupBuffer) {
        free(m_backupBuffer);
        m_backupBuffer = 0;
    }

    m_contentWidth = sizeBuffer.width();
    m_contentHeight = sizeBuffer.height();

    m_frameBuffer = static_cast<unsigned char*>(malloc(m_contentWidth * m_contentHeight * 4));
    if (!m_frameBuffer) {
        LOG(Media, "%s(): m_frameBuffer malloc fail!!\n", __FUNCTION__);
        return;
    }
    memset(m_frameBuffer, 0, m_contentWidth * m_contentHeight * 4);

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if ENABLE(TIZEN_WEBKIT2)
    if (m_sharedPixmap.get())
        m_sharedPixmap.clear();

    m_sharedPixmap = SharedPixmapEfl::create(m_contentWidth, m_contentHeight, true);
#endif
#endif

    if (m_isFullscreen) {
        LOG(Media, "%s() fullscreen!\n", __FUNCTION__);
        ecore_timer_add(0.0, timerSetFullscreenVideo, this);
    }
}

void MediaPlayerPrivate::stop()
{
    LOG(Media, "%s url = %s\n", __FUNCTION__, m_url.utf8().data());

#if ENABLE(TIZEN_MEDIA_STREAM)
    if (m_isMediaStream) {
        if (m_mediaStreamTimer > 0) {
            g_source_remove(m_mediaStreamTimer);
            m_mediaStreamTimer = 0;
        }

        m_mediaStreamPlayer->stop();
        m_startedPlaying = false;
        return;
    }
#endif

    videoUpdateStop();
    hideVideoLoadingIcon();
    if (m_rootView) {
        LOG(Media, "%s() evas_object_smart_callback_del()\n", __FUNCTION__);
        if (ewkCallbackPauseOrResumeRoot)
            delEwkCallback(m_rootView, "html5video,pauseresume", callbackPauseOrResume, &ewkCallbackPauseOrResumeRoot, this);
        m_rootView = 0;
    }
    destroyEmbedPlayer();
}

void MediaPlayerPrivate::stopInternal()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (!m_mmPlayerHandle)
        return;

    ecore_timer_add(0.0, timerEmbedStop, this);
}

MediaPlayer::MovieLoadType MediaPlayerPrivate::movieLoadType() const
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (m_readyState < MediaPlayer::HaveMetadata)
        return MediaPlayer::Unknown;

    if (m_isStreaming) {
        LOG(Media, "MediaPlayer::LiveStream\n");
        return MediaPlayer::LiveStream;
    }

    if (m_isLocalFile) {
        LOG(Media, "MediaPlayer::StoredStream\n");
        return MediaPlayer::StoredStream;
    }

    return MediaPlayer::Download;
}

/* for buffering, only http connection */
void MediaPlayerPrivate::showVideoLoadingIcon()
{
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    // do not make loading icon when using pixmap buffer
    return;
#endif // ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)

    if (!isVideo() || !m_player->frameView() || !m_rootView)
        return;

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    setVideoRect();
    if (m_frame.location() == IntPoint(0, 0)) {
        LOG(Media, "%s() m_frame.location() is not set yet.\n", __FUNCTION__);
        return;
    }
#endif

    /* in case of localfile, can not catch the timing to hide progressbar.*/
    if (m_isLocalFile)
        return;

    if (!m_frameBuffer)
        return;

    if (m_isFullscreen) {
        if (!m_bufferingProgressbar) {
            if (!m_bufferingProgressbarBg) {
                m_bufferingProgressbarBg = evas_object_rectangle_add(evas_object_evas_get(m_fullscreenWindow));
                evas_object_smart_member_add(m_bufferingProgressbarBg, m_fullscreenWindow);
                evas_object_color_set(m_bufferingProgressbarBg, 0, 0, 0, 125);
            }
            m_bufferingProgressbar = elm_progressbar_add(m_bufferingProgressbarBg);
            evas_object_smart_member_add(m_bufferingProgressbar, evas_object_smart_parent_get(m_bufferingProgressbarBg));
            elm_object_style_set(m_bufferingProgressbar, "list_process");
            evas_object_size_hint_align_set(m_bufferingProgressbar, EVAS_HINT_FILL, 0.5);
            evas_object_size_hint_weight_set(m_bufferingProgressbar, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
            elm_progressbar_pulse(m_bufferingProgressbar, EINA_TRUE);

            IntRect rect;
            int progressX, progressY;

            // get rect for displaying loading icon at the center of the video
            Evas_Coord width, height;
            evas_object_geometry_get(m_fullscreenWindow, 0, 0, &width, &height);
            LOG(Media, "%s fullscreen %d, %d\n", __FUNCTION__, width, height);
            if (width < cEvasIconSize || height < cEvasIconSize) { // invalid size
                hideVideoLoadingIcon();
                return;
            }
            rect.setX(0);
            rect.setY(0);
            rect.setWidth(width);
            rect.setHeight(height);

            progressX = rect.x() + (rect.width() - cEvasIconSize) / 2;
            progressY = rect.y() + (rect.height() - cEvasIconSize) / 2;

            evas_object_move(m_bufferingProgressbarBg, progressX, progressY);
            evas_object_move(m_bufferingProgressbar, progressX, progressY);

            evas_object_resize(m_bufferingProgressbar, cEvasIconSize, cEvasIconSize);
            evas_object_resize(m_bufferingProgressbarBg, cEvasIconSize, cEvasIconSize);

            evas_object_show(m_bufferingProgressbarBg);
            evas_object_show(m_bufferingProgressbar);
        }
    } else {
        if (!m_embedVideoLoadingTimer) {
            LOG(Media, "%s()\n", __FUNCTION__);
            m_embedVideoLoadingTimer = ecore_timer_add(cVideoLoadingTime, timerUpdateLoadingIcon, this);
        }
    }
}

void MediaPlayerPrivate::hideVideoLoadingIcon()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (m_bufferingProgressbar) {
        evas_object_smart_member_del(m_bufferingProgressbar);
        evas_object_hide(m_bufferingProgressbar);
        evas_object_del(m_bufferingProgressbar);
        m_bufferingProgressbar = 0;
    }
    if (m_bufferingProgressbarBg) {
        evas_object_smart_member_del(m_bufferingProgressbarBg);
        evas_object_hide(m_bufferingProgressbarBg);
        evas_object_del(m_bufferingProgressbarBg);
        m_bufferingProgressbarBg = 0;
    }
    if (m_embedVideoLoadingTimer) {
        ecore_timer_del(m_embedVideoLoadingTimer);
        m_embedVideoLoadingTimer = 0;

        // clear loading icon image
        if (m_frameBuffer && m_backupBuffer) {
            memcpy(m_frameBuffer, m_backupBuffer, m_contentWidth * m_contentHeight * 4);
            free(m_backupBuffer);
            m_backupBuffer = 0;
        }

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
        setNeedsUpdate(true);
#endif

        repaint();
    }
}

void MediaPlayerPrivate::updateLoadingIcon()
{
    if (!m_backupBuffer) {
        m_backupBuffer = static_cast<unsigned char*>(malloc(m_contentWidth * m_contentHeight * 4));
        if (!m_backupBuffer) {
            LOG(Media, "%s() malloc fail!\n", __FUNCTION__);
            return;
        }

        LOG(Media, "%s() set backup buffer\n", __FUNCTION__);
        memcpy(m_backupBuffer, m_frameBuffer, m_contentWidth * m_contentHeight * 4);
    } else
        memcpy(m_frameBuffer, m_backupBuffer, m_contentWidth * m_contentHeight * 4);

    // make surface with video buffer
    cairo_surface_t* videoSurface;
    videoSurface = cairo_image_surface_create_for_data(m_frameBuffer, CAIRO_FORMAT_ARGB32,
                                            m_contentWidth, m_contentHeight, m_contentWidth * 4);
    cairo_t* cairoContext = cairo_create(videoSurface);

    // make loading icon surface
    cairo_surface_t* iconSurface = cairo_image_surface_create_from_png(fullscreenLoadingIcon[(m_loadingIconIndex++) % cNumberOfLoadingIconImages]);

    double iconWidth = cairo_image_surface_get_width(iconSurface);
    double iconHeight = cairo_image_surface_get_height(iconSurface);
    double x = (m_contentWidth - iconWidth) / 2.0;
    double y = (m_contentHeight - iconHeight) / 2.0;

    // make video screen with background and icon surface
    cairo_set_source_surface(cairoContext, iconSurface, x, y);
    cairo_paint(cairoContext);

    cairo_destroy(cairoContext);
    cairo_surface_destroy(iconSurface);
    cairo_surface_destroy(videoSurface);

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    setNeedsUpdate(true);
#endif

    repaint();
}

/* pause / resume by webkit */
void MediaPlayerPrivate::pauseOrResume(bool bPause)
{
    LOG(Media, "%s() pause: %d\n", __FUNCTION__, bPause);

    HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
    if (!mediaElement) {
        LOG(Media, "%s() mediaElement == NULL\n", __FUNCTION__);
        return;
    }
    if (bPause && getStatus() == MediaPlayerStatePlaying) {
        if (!mediaElement->canPlay())
            mediaElement->togglePlayState();
        m_suspended = true;
        if (m_resumeVideoTimer) {
            ecore_timer_del(m_resumeVideoTimer);
            m_resumeVideoTimer = 0;
        }
    } else if (!bPause && m_suspended) {
        setStatus(MediaPlayerStatePlaying);
        m_resumeVideoTimer = ecore_timer_add(cVideoResumeTime, timerResumeVideo, this);
        m_suspended = false;
    }
    repaint();
}

/* setting for MM-Player */
int MediaPlayerPrivate::initializeVideoPlayer()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    char* pErrorName = 0;
    int error = MM_ERROR_NONE;

    if (!m_mmPlayerHandle) {
        LOG(Media, "%s() ERROR! m_mmPlayerHandle == NULL\n", __FUNCTION__);
        return -1;
    }

    if (!m_isLocalFile) {    /* only for streamming */
#if !ENABLE(TIZEN_WEBKIT2) // FIXME: have to be fixed after ACCELERATED_COMPOSITING is enabled
        HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
        if (mediaElement) {
            const KURL url(ParsedURLString, m_url.utf8().data());
            FrameLoaderClient* client = mediaElement->document()->frame()->loader()->client();
            LOG(Media, "%s() UA: %s\n", __FUNCTION__, client->userAgent(url).utf8().data());

            error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName, MM_PLAYER_STREAMING_USER_AGENT,
                    client->userAgent(url).utf8().data(), client->userAgent(url).utf8().length(),
                    static_cast<void*>(0));
            if (error != MM_ERROR_NONE) {
                LOG(Media, "%s mm_player_set_attribute = %d\n", __FUNCTION__, error);
                if (pErrorName) {
                    LOG(Media, "%s return error from mm_player_set_attribute (%s)\n", __FUNCTION__, pErrorName);
                    free(pErrorName);
                    pErrorName = 0;
                }
            }
        }
#endif

#if USE(SOUP)
        SoupSession* session = ResourceHandle::defaultSession();
        SoupCookieJar* cookieJar = SOUP_COOKIE_JAR(soup_session_get_feature(session, SOUP_TYPE_COOKIE_JAR));
        SoupURI* uri = soup_uri_new(m_url.utf8().data());
        char* cookies = soup_cookie_jar_get_cookies(cookieJar, uri, false);
        if (cookies) {
            LOG(Media, "embed player cookies=%s\n", cookies);
            error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName,
                                            "streaming_cookie", cookies, strlen(cookies),
                                            static_cast<void*>(0));
            if (error != MM_ERROR_NONE) {
                LOG(Media, "%s mm_player_set_attribute = %d\n", __FUNCTION__, error);
                if (pErrorName) {
                    LOG(Media, "%s return error from mm_player_set_attribute (%s)\n", __FUNCTION__, pErrorName);
                    free(pErrorName);
                    pErrorName = 0;
                }
            }
        }

#if ENABLE(TIZEN_SET_PROXY)
        SoupURI* proxy = 0;
        char* pureProxyURI = 0;
        g_object_get(session, SOUP_SESSION_PROXY_URI, &proxy, static_cast<void*>(0));
        if (proxy) {
            WTF::String proxyURI = soupURIToKURL(proxy).string();
            if (proxyURI.contains("/"))
                proxyURI.replace("/", "");

            if (!memcmp(proxyURI.utf8().data(), "http:", 5))
                pureProxyURI = const_cast<char*>(proxyURI.utf8().data()) + 5;
            else if (!memcmp(proxyURI.utf8().data(), "https:", 6))
                pureProxyURI = const_cast<char*>(proxyURI.utf8().data()) + 6;
            else
                pureProxyURI = const_cast<char*>(proxyURI.utf8().data());

            LOG(Media, "%s [Proxy : (%s)]\n", __FUNCTION__, pureProxyURI);
            error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName,    /*MM_PLAYER_STREAMING_PROXY_IP*/
                                        "streaming_proxy", pureProxyURI, strlen(pureProxyURI),
                                        static_cast<void*>(0));
            soup_uri_free(proxy);
            if (error != MM_ERROR_NONE) {
                LOG(Media, "%s mm_player_set_attribute = %d\n", __FUNCTION__, error);
                if (pErrorName) {
                    LOG(Media, "%s return error from mm_player_set_attribute (%s)\n", __FUNCTION__, pErrorName);
                    free(pErrorName);
                    pErrorName = 0;
                }
            }
        }
#endif
#endif
    }

    if (m_isLocalFile) {
        LOG(Media, "%s() set local file uri\n", __FUNCTION__);
#if USE(SOUP)
        char* decodedUrl = soup_uri_decode(m_url.utf8().data());
        int decodedUrlLength = strlen(decodedUrl);

        error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName,
                                        MM_PLAYER_CONTENT_URI, decodedUrl, decodedUrlLength,
                                        static_cast<void*>(0));
        g_free(decodedUrl);
#endif // USE(SOUP)
    } else {
        error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName,
                                        MM_PLAYER_CONTENT_URI, m_url.utf8().data(), m_url.length(),
                                        static_cast<void*>(0));
    }
    if (error != MM_ERROR_NONE) {
        LOG(Media, "%s mm_player_set_attribute = %d\n", __FUNCTION__, error);
        if (pErrorName) {
            free(pErrorName);
            pErrorName = 0;
        }
    }

    if (isVideo()) {
        if (m_isFullscreen) { // fullscreen video
            LOG(Media, "%s() fullscreen!\n", __FUNCTION__);

            MMDisplayRotationType angle;
            if (m_rotationAngle > 0)
                angle = MM_DISPLAY_ROTATION_270;
            else
                angle = MM_DISPLAY_ROTATION_NONE;

            error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName,
                                            MM_PLAYER_VIDEO_ROTATION, angle,
                                            "display_overlay", static_cast<void*>(&m_pX11Id), sizeof(Ecore_X_Window),
                                            static_cast<void*>(0));
            if (error != MM_ERROR_NONE) {
                LOG(Media, "%s mm_player_set_attribute = %d\n", __FUNCTION__, error);
                if (pErrorName) {
                    free(pErrorName);
                    pErrorName = 0;
                }
            }
        } else { // embedded video
            error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName,
                                            MM_PLAYER_VIDEO_ROTATION, MM_DISPLAY_ROTATION_NONE,
                                            static_cast<void*>(0));
            if (error != MM_ERROR_NONE) {
                LOG(Media, "%s mm_player_set_attribute = %d\n", __FUNCTION__, error);
                if (pErrorName) {
                    free(pErrorName);
                    pErrorName = 0;
                }
            }
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
            if (m_contentWidth <= 0 || m_contentHeight <= 0)
                createPixmapBuffer(1, 1);
            else
                createPixmapBuffer(m_contentWidth, m_contentHeight);
#else
            mm_player_set_video_stream_callback(m_mmPlayerHandle, callbackEmbedVideoFrame, this);
#endif
        }
    }

    mm_player_set_message_callback(m_mmPlayerHandle, callbackEmbedMediaMessage, this);

    return 0;
}

void MediaPlayerPrivate::setStatus(int status)
{
    if (m_playerStatus == status)
        return;

    LOG(Media, "----- %p: status %d -> %d\n", this, m_playerStatus, status);

    m_playerStatus = status;
}

void MediaPlayerPrivate::destroyEmbedPlayer()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (!getNeedDestroy()) {
        // pause media if it's playing
        HTMLMediaElement* mediaElement = static_cast<HTMLMediaElement*>(m_player->mediaPlayerClient());
        if (mediaElement && !mediaElement->canPlay()) {
            LOG(Media, "%s() pause media.\n", __FUNCTION__);
            mediaElement->togglePlayState();
        }
    }

    if (isVideo()) {
        videoUpdateStop();
        hideVideoLoadingIcon();
    }

    if (m_progressTimer) {
        ecore_timer_del(m_progressTimer);
        m_progressTimer = 0;
    }

    setNeedDestroy(false);

    deleteMediaHandle(this);

    if (m_mmPlayerHandle) {
        LOG(Media, "%s mm_player_destroy url = %s\n", __FUNCTION__, m_url.utf8().data());
        mm_player_stop(m_mmPlayerHandle);
        mm_player_unrealize(m_mmPlayerHandle);
        mm_player_destroy(m_mmPlayerHandle);
        mm_session_finish();
    }
    m_mmPlayerHandle = 0;

    setStatus(MediaPlayerStateDestroyed);
}

void MediaPlayerPrivate::receiveMessageError(MediaPlayer::NetworkState networkState)
{
    LOG(Media, "%s()\n", __FUNCTION__);

    m_errorOccured = true;
    m_networkState = networkState;

    ecore_timer_add(0.0, timerSetMediaError, this);
}

void MediaPlayerPrivate::receiveMessagePaused()
{
    if (m_readyState < MediaPlayer::HaveMetadata) {
        LOG(Media, "%s() get meta data\n", __FUNCTION__);
        ecore_timer_add(cVideoLoadingTime, timerMediaMetaData, this);
        return;
    }
}

void MediaPlayerPrivate::receiveMessageBeginOfStream()
{
    if (m_readyState < MediaPlayer::HaveMetadata) {
        LOG(Media, "%s() get meta data\n", __FUNCTION__);
        ecore_timer_add(cVideoLoadingTime, timerMediaMetaData, this);
        return;
    }

    if (isVideo()) {
        char* pErrorName = 0;
        int error = MM_ERROR_NONE;
        error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName, "display_visible", 1, static_cast<void*>(0));
        if (error != MM_ERROR_NONE) {
            LOG(Media, "%s failed mm_player_set_attribute\n", __FUNCTION__);
            if (pErrorName) {
                free(pErrorName);
                pErrorName = 0;
            }
        }

        setFullscreenVideo();
    }
}

void MediaPlayerPrivate::receiveMessageBuffering(int buffering)
{
    if (getStatus() == MediaPlayerStateInit) {
        LOG(Media, "%s() start buffering...\n", __FUNCTION__);
        setStatus(MediaPlayerStateBuffering);
    }

    if (buffering == 100) {
        LOG(Media, "%s() end buffering...\n", __FUNCTION__);
        if (getStatus() == MediaPlayerStatePlaying) {
            LOG(Media, "%s() buffering during playback\n", __FUNCTION__);
            hideVideoLoadingIcon();
        } else if (getStatus() == MediaPlayerStateBuffering) {
            // PAUSED state is not received
            LOG(Media, "%s() buffering end before PAUSED received.\n", __FUNCTION__);
            setStatus(MediaPlayerStateBufferingDone);
        } else {
            // PAUSED state already received during buffering
            hideVideoLoadingIcon();

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
            if (isVideo())
                setNeedsUpdate(true);
#endif

            // ready state to HaveEnoughData if duration is available
            if (m_readyState < MediaPlayer::HaveEnoughData) {
                m_readyState = MediaPlayer::HaveEnoughData;
                m_player->readyStateChanged();
            }
            repaint();
        }
    } else {
        showVideoLoadingIcon();
        if (getStatus() < MediaPlayerStateReady)
            setStatus(MediaPlayerStateBuffering);
    }
}

void MediaPlayerPrivate::setMediaMetaData()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (m_networkState > MediaPlayer::Loaded) {
        LOG(Media, "%s() media error detected!!\n", __FUNCTION__);
        return;
    }

    // get media duration & hasAudio & hasVideo
    char* pErrorName = 0;
    int isVideoAvailable = 0;
    int isAudioAvailable = 0;
    if (mm_player_get_attribute(m_mmPlayerHandle, &pErrorName,
                        MM_PLAYER_CONTENT_DURATION, &m_contentDuration,
                        "content_audio_found", &isAudioAvailable,
                        "content_video_found", &isVideoAvailable,
                        static_cast<void*>(0)) != MM_ERROR_NONE) {
        LOG(Media, "%s get attribute error[%s]\n", __FUNCTION__, pErrorName);
        if (pErrorName) {
            free(pErrorName);
            pErrorName = 0;
        }
    }
    if (!m_contentDuration)
        m_isStreaming = true;
    m_hasAudio = isAudioAvailable ? true : false;
    m_hasVideo = isVideoAvailable ? true : false;
    LOG(Media, "%s() content duration: %d\n", __FUNCTION__, m_contentDuration);
    LOG(Media, "%s() hasAudio: %d, hasVideo: %d\n", __FUNCTION__, isAudioAvailable, isVideoAvailable);

    // get video content size
    if (isVideo()) {
        int width, height;
        if (mm_player_get_attribute(m_mmPlayerHandle, &pErrorName,
                            MM_PLAYER_VIDEO_WIDTH, &width,
                            MM_PLAYER_VIDEO_HEIGHT, &height,
                            static_cast<void*>(0)) != MM_ERROR_NONE) {
            LOG(Media, "%s get attribute error[%s]\n", __FUNCTION__, pErrorName);
            if (pErrorName) {
                free(pErrorName);
                pErrorName = 0;
            }
        }

#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
        createPixmapBuffer(width, height);
#endif

        LOG(Media, "%s() content size: %d, %d\n", __FUNCTION__, width, height);
        startResizing(IntSize(width, height));
        ecore_timer_add(0.0, timerResizeVideo, this);

        ecore_timer_add(cVideoResumeTime, timerRepaintVideo, this);
    }

    if (getStatus() == MediaPlayerStateBufferingDone || m_isStreaming || m_isLocalFile)
        // ready state to HaveEnoughData
        updateStates();
    else {
        // ready state to HaveMetadata
        if (m_readyState < MediaPlayer::HaveMetadata) {
            m_readyState = MediaPlayer::HaveMetadata;
            m_player->readyStateChanged();
        }
        if (m_networkState != MediaPlayer::Loaded) {
            m_networkState = MediaPlayer::Loaded;
            m_player->networkStateChanged();
        }
    }

    if (getNeedDestroy()) {
        LOG(Media, "%s() need to process another media handle", __FUNCTION__);
        destroyEmbedPlayer();

        MediaPlayerPrivate* mediaPlayer = 0;
        int countHandle = 0;
        if (isVideo()) {
            // video handle
            countHandle = getNumberOfPendingVideoHandle();
            LOG(Media, "%s() remaining video handle: %d\n", __FUNCTION__, countHandle);
            for (int i = 0; i < countHandle; i++) {
                if (mediaPlayer = getPendingVideoHandle()) {
                    LOG(Media, "%s() process %p\n", __FUNCTION__, mediaPlayer);
                    mediaPlayer->internalPlay();
                }
            }
        } else {
            // audio handle
            countHandle = getNumberOfPendingAudioHandle();
            LOG(Media, "%s() remaining audio handle: %d\n", __FUNCTION__, countHandle);
            for (int i = 0; i < countHandle; i++) {
                if (mediaPlayer = getPendingAudioHandle()) {
                    LOG(Media, "%s() process %p\n", __FUNCTION__, mediaPlayer);
                    mediaPlayer->internalPlay();
                }
            }
        }

        return;
    }

    if (getStatus() != MediaPlayerStatePlaying)
        setStatus(MediaPlayerStateReady);

    if (m_delayingPlay) {
        LOG(Media, "%s() delayingPlay!\n", __FUNCTION__);
        m_delayingPlay = false;
        play();
    }
}

void MediaPlayerPrivate::setMediaError()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    m_player->networkStateChanged();

    destroyEmbedPlayer();
}

void MediaPlayerPrivate::createFullscreenWindow()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    Evas_Object* topWindow = 0;
    topWindow = evas_object_top_get(m_player->frameView()->evas());

    m_fullscreenWindow = elm_win_add(topWindow, "fullscreen-window", ELM_WIN_BASIC);

    // add event rectangle for event
    m_fullscreenEventBox = evas_object_rectangle_add(evas_object_evas_get(m_fullscreenWindow));
    evas_object_move(m_fullscreenEventBox, 0, 0);
    evas_object_color_set(m_fullscreenEventBox, 0, 0, 0, 0);
    evas_object_render_op_set(m_fullscreenEventBox, EVAS_RENDER_COPY);
    evas_object_repeat_events_set(m_fullscreenEventBox, EINA_FALSE);
    evas_object_event_callback_add(m_fullscreenEventBox, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenMouse, this);
    evas_object_show(m_fullscreenEventBox);

    // add control panel
    m_fullscreenControlPanel = evas_object_rectangle_add(evas_object_evas_get(m_fullscreenWindow));
    evas_object_color_set(m_fullscreenControlPanel, 0x7, 0x7, 0x7, 0x7f);

    // back button
    m_fullscreenBackButton = evas_object_image_add(evas_object_evas_get(m_fullscreenControlPanel));
    evas_object_event_callback_add(m_fullscreenBackButton, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenBack, this);
    evas_object_resize(m_fullscreenBackButton, cFullscreenButtonSize, cFullscreenButtonSize);
    evas_object_image_fill_set(m_fullscreenBackButton, 0, 0, cFullscreenButtonSize, cFullscreenButtonSize);

    // play/pause button
    m_fullscreenPlayPauseButton = evas_object_image_add(evas_object_evas_get(m_fullscreenControlPanel));
    evas_object_event_callback_add(m_fullscreenPlayPauseButton, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenPlayPause, this);
    evas_object_resize(m_fullscreenPlayPauseButton, cFullscreenButtonSize, cFullscreenButtonSize);
    evas_object_image_fill_set(m_fullscreenPlayPauseButton, 0, 0, cFullscreenButtonSize, cFullscreenButtonSize);

    // progress bg
    m_fullscreenProgressBg = evas_object_rectangle_add(evas_object_evas_get(m_fullscreenControlPanel));
    evas_object_color_set(m_fullscreenProgressBg, 0x1f, 0x1f, 0x1f, 0x7f);
    evas_object_event_callback_add(m_fullscreenProgressBg, EVAS_CALLBACK_MOUSE_DOWN, callbackEventFullscreenSeekStart, this);
    evas_object_event_callback_add(m_fullscreenProgressBg, EVAS_CALLBACK_MOUSE_MOVE, callbackEventFullscreenSeekMove, this);
    evas_object_event_callback_add(m_fullscreenProgressBg, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenSeekEnd, this);

    // progress buffered
    m_fullscreenProgressBuffered = evas_object_rectangle_add(evas_object_evas_get(m_fullscreenControlPanel));
    evas_object_color_set(m_fullscreenProgressBuffered, 0x3f, 0x3f, 0x3f, 0x7f);
    evas_object_resize(m_fullscreenProgressBuffered, 0, 0);
    evas_object_event_callback_add(m_fullscreenProgressBuffered, EVAS_CALLBACK_MOUSE_DOWN, callbackEventFullscreenSeekStart, this);
    evas_object_event_callback_add(m_fullscreenProgressBuffered, EVAS_CALLBACK_MOUSE_MOVE, callbackEventFullscreenSeekMove, this);
    evas_object_event_callback_add(m_fullscreenProgressBuffered, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenSeekEnd, this);

    // progress pointer
    m_fullscreenProgressPtr = evas_object_rectangle_add(evas_object_evas_get(m_fullscreenControlPanel));
    evas_object_color_set(m_fullscreenProgressPtr, 0xff, 0xff, 0xff, 0x7f);
    evas_object_resize(m_fullscreenProgressPtr, cFullscreenProgressPtrWidth, cFullscreenControlPanelHeight / 2);

    // current time
    m_fullscreenCurrentTime = evas_object_text_add(evas_object_evas_get(m_fullscreenControlPanel));
    evas_object_text_style_set(m_fullscreenCurrentTime, EVAS_TEXT_STYLE_PLAIN);
    evas_object_color_set(m_fullscreenCurrentTime, 0xff, 0xff, 0xff, 0xff);
    evas_object_text_font_set(m_fullscreenCurrentTime, fullscreenFontName, cFullscreenFontSize);
    evas_object_text_text_set(m_fullscreenCurrentTime, "00:00:00");

    // duration
    m_fullscreenDuration = evas_object_text_add(evas_object_evas_get(m_fullscreenControlPanel));
    evas_object_text_style_set(m_fullscreenDuration, EVAS_TEXT_STYLE_PLAIN);
    evas_object_color_set(m_fullscreenDuration, 0xff, 0xff, 0xff, 0xff);
    evas_object_text_font_set(m_fullscreenDuration, fullscreenFontName, cFullscreenFontSize);
    setFullscreenDuration(m_contentDuration);

    // fullscreen window
    elm_win_indicator_mode_set(m_fullscreenWindow, ELM_WIN_INDICATOR_HIDE);
    elm_win_borderless_set(m_fullscreenWindow, EINA_TRUE);
    elm_win_alpha_set(m_fullscreenWindow, EINA_FALSE);
    elm_win_autodel_set(m_fullscreenWindow, EINA_FALSE);
    m_pX11Id = elm_win_xwindow_get(m_fullscreenWindow);
    evas_object_hide(m_fullscreenWindow);
}

void MediaPlayerPrivate::destroyFullscreenWindow()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (m_fullscreenWindow) {
        evas_object_del(m_fullscreenProgressPtr);
        m_fullscreenProgressPtr = 0;
        evas_object_event_callback_del(m_fullscreenProgressBuffered, EVAS_CALLBACK_MOUSE_DOWN, callbackEventFullscreenSeekStart);
        evas_object_event_callback_del(m_fullscreenProgressBuffered, EVAS_CALLBACK_MOUSE_MOVE, callbackEventFullscreenSeekMove);
        evas_object_event_callback_del(m_fullscreenProgressBuffered, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenSeekEnd);
        evas_object_del(m_fullscreenProgressBuffered);
        m_fullscreenProgressBuffered = 0;
        evas_object_event_callback_del(m_fullscreenProgressBg, EVAS_CALLBACK_MOUSE_DOWN, callbackEventFullscreenSeekStart);
        evas_object_event_callback_del(m_fullscreenProgressBg, EVAS_CALLBACK_MOUSE_MOVE, callbackEventFullscreenSeekMove);
        evas_object_event_callback_del(m_fullscreenProgressBg, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenSeekEnd);
        evas_object_del(m_fullscreenProgressBg);
        m_fullscreenProgressBg = 0;
        evas_object_del(m_fullscreenDuration);
        m_fullscreenDuration = 0;
        evas_object_del(m_fullscreenCurrentTime);
        m_fullscreenCurrentTime = 0;
        evas_object_event_callback_del(m_fullscreenPlayPauseButton, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenPlayPause);
        evas_object_del(m_fullscreenPlayPauseButton);
        m_fullscreenPlayPauseButton = 0;
        evas_object_del(m_fullscreenControlPanel);
        m_fullscreenControlPanel = 0;
        evas_object_event_callback_del(m_fullscreenBackButton, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenBack);
        evas_object_del(m_fullscreenBackButton);
        m_fullscreenBackButton = 0;
        evas_object_event_callback_del(m_fullscreenEventBox, EVAS_CALLBACK_MOUSE_UP, callbackEventFullscreenMouse);
        evas_object_del(m_fullscreenEventBox);
        m_fullscreenEventBox = 0;
        evas_object_del(m_fullscreenWindow);
        m_fullscreenWindow = 0;
    }
}

void MediaPlayerPrivate::setFullscreenVideo()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    int w, h;

    if (!m_isFullscreen)
        return;

    ecore_x_window_size_get(ecore_x_window_root_first_get(), &w, &h);
    LOG(Media, "%s() screen size: %d, %d\n", __FUNCTION__, w, h);

    int error = MM_ERROR_NONE;
    char* pErrorName = 0;
    int width, height;
    int angle;

    error = mm_player_get_attribute(m_mmPlayerHandle, &pErrorName,
                                    "display_width", &width,
                                    "display_height", &height,
                                    static_cast<void*>(0));
    if (error == MM_ERROR_NONE) {
        LOG(Media, "%s() video size: %d, %d\n", __FUNCTION__, width, height);
        if (height > width) {
            angle = MM_DISPLAY_ROTATION_NONE;
            elm_win_rotation_set(m_fullscreenWindow, 0);
            evas_object_resize(m_fullscreenWindow, w, h);
            evas_object_resize(m_fullscreenEventBox, w, h);
        } else {
            angle = MM_DISPLAY_ROTATION_270;
            elm_win_rotation_set(m_fullscreenWindow, 270);
            evas_object_resize(m_fullscreenWindow, h, w);
            evas_object_resize(m_fullscreenEventBox, h, w);
        }
    } else {
        LOG(Media, "%s mm_player_get_attribute = %d\n", __FUNCTION__, error);
        if (pErrorName) {
            LOG(Media, "%s return error from mm_player_set_attribute (%s)\n", __FUNCTION__, pErrorName);
            free(pErrorName);
            pErrorName = 0;
        }

        // set fullscreen window landscape as default
        angle = MM_DISPLAY_ROTATION_270;
        elm_win_rotation_set(m_fullscreenWindow, 270);
        evas_object_resize(m_fullscreenWindow, h, w);
        evas_object_resize(m_fullscreenEventBox, h, w);
    }

    error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName,
                                    MM_PLAYER_VIDEO_ROTATION, angle,
                                    static_cast<void*>(0));
    if (error != MM_ERROR_NONE) {
        LOG(Media, "%s mm_player_set_attribute = %d\n", __FUNCTION__, error);
        if (pErrorName) {
            free(pErrorName);
            pErrorName = 0;
        }
    }

    showFullscreenControlPanel();
}

void MediaPlayerPrivate::showFullscreenControlPanel()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    int w, h;
    int posX, posY;
    int panelWidth, panelY;

    if (!isVideo() || !m_isFullscreen)
        return;

    ecore_x_window_size_get(ecore_x_window_root_first_get(), &w, &h);
    LOG(Media, "%s() screen size: %d, %d\n", __FUNCTION__, w, h);

    // control panel
    m_rotationAngle = elm_win_rotation_get(m_fullscreenWindow);
    if (m_rotationAngle > 0) {
        panelWidth = h;
        panelY = w - cFullscreenControlPanelHeight;
    } else {
        panelWidth = w;
        panelY = h - cFullscreenControlPanelHeight;
    }
    evas_object_move(m_fullscreenControlPanel, 0, panelY);
    evas_object_resize(m_fullscreenControlPanel, panelWidth, cFullscreenControlPanelHeight);

    // back button
    posX = (cFullscreenControlPanelHeight - cFullscreenButtonSize) / 2;
    posY = panelY + (cFullscreenControlPanelHeight - cFullscreenButtonSize) / 2;
    evas_object_image_file_set(m_fullscreenBackButton, fullscreenControlBackButton, 0);
    evas_object_move(m_fullscreenBackButton, posX, posY);
    evas_object_show(m_fullscreenBackButton);

    // play/pause button
    posX = posX + cFullscreenControlPanelHeight;
    if (getStatus() == MediaPlayerStatePlaying)
        evas_object_image_file_set(m_fullscreenPlayPauseButton, fullscreenControlPauseButton, 0);
    else
        evas_object_image_file_set(m_fullscreenPlayPauseButton, fullscreenControlPlayButton, 0);
    evas_object_move(m_fullscreenPlayPauseButton, posX, posY);
    evas_object_show(m_fullscreenPlayPauseButton);

    // progress bg
    posX = cFullscreenControlPanelHeight * 2;
    posY = panelY + (cFullscreenControlPanelHeight / 4);
    evas_object_move(m_fullscreenProgressBg, posX, posY);
    evas_object_resize(m_fullscreenProgressBg, panelWidth - posX - (cFullscreenControlPanelHeight / 2),
                                                                    cFullscreenControlPanelHeight / 2);
    evas_object_show(m_fullscreenProgressBg);

    // progress buffered
    evas_object_move(m_fullscreenProgressBuffered, posX, posY);
    evas_object_show(m_fullscreenProgressBuffered);

    // progress pointer
    int ptrY;
    evas_object_geometry_get(m_fullscreenProgressPtr, 0, &ptrY, 0, 0);
    if (ptrY != posY)
        evas_object_move(m_fullscreenProgressPtr, posX, posY);
    evas_object_show(m_fullscreenProgressPtr);

    // current time
    posX = cFullscreenControlPanelHeight * 2 + cFullscreenTimePadding;
    posY = panelY + (cFullscreenControlPanelHeight / 4 * 3) + cFullscreenTimePadding;
    evas_object_move(m_fullscreenCurrentTime, posX, posY);
    evas_object_resize(m_fullscreenCurrentTime, cFullscreenTimeWidth, cFullscreenControlPanelHeight / 4);
    evas_object_show(m_fullscreenCurrentTime);

    // duration
    posX = panelWidth - cFullscreenTimeWidth - (cFullscreenControlPanelHeight / 2) + cFullscreenTimePadding;
    evas_object_move(m_fullscreenDuration, posX, posY);
    evas_object_resize(m_fullscreenDuration, cFullscreenTimeWidth, cFullscreenControlPanelHeight / 4);
    evas_object_show(m_fullscreenDuration);

    evas_object_show(m_fullscreenControlPanel);
}

void MediaPlayerPrivate::hideFullscreenControlPanel()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    evas_object_hide(m_fullscreenProgressPtr);
    evas_object_hide(m_fullscreenProgressBuffered);
    evas_object_hide(m_fullscreenProgressBg);
    evas_object_hide(m_fullscreenDuration);
    evas_object_hide(m_fullscreenCurrentTime);
    evas_object_hide(m_fullscreenBackButton);
    evas_object_hide(m_fullscreenPlayPauseButton);
    evas_object_hide(m_fullscreenControlPanel);
}

void MediaPlayerPrivate::toggleFullscreenControlPanel()
{
    LOG(Media, "%s()\n", __FUNCTION__);

    if (evas_object_visible_get(m_fullscreenControlPanel))
        hideFullscreenControlPanel();
    else
        showFullscreenControlPanel();
}

void MediaPlayerPrivate::setFullscreenCurrentTime(float val) const
{
    if (m_seeking)
        return;

    if (m_fullscreenCurrentTime) {
        // update current time
        char ts[9] = ""; // "00:00:00"
        sprintf(ts, playerTimeFormat, MM_PLAY_TIME_ARGS(static_cast<int>(val / 1000)));
        evas_object_text_text_set(m_fullscreenCurrentTime, ts);
    }

    if (m_fullscreenProgressBg && m_fullscreenProgressPtr) {
        // move progress pointer
        Evas_Coord panelWidth;
        int ptrX, ptrY;
        evas_object_geometry_get(m_fullscreenProgressBg, 0, 0, &panelWidth, 0);
        evas_object_geometry_get(m_fullscreenProgressPtr, 0, &ptrY, 0, 0);
        if (m_contentDuration > 0) {
            ptrX = cFullscreenControlPanelHeight * 2 + static_cast<int>(panelWidth * val / m_contentDuration);
            evas_object_move(m_fullscreenProgressPtr, ptrX, ptrY);
        }
    }
}

void MediaPlayerPrivate::setFullscreenDuration(float val) const
{
    if (m_fullscreenDuration) {
        char ts[9] = ""; // "00:00:00"
        sprintf(ts, playerTimeFormat, MM_PLAY_TIME_ARGS(static_cast<int>(val / 1000)));
        evas_object_text_text_set(m_fullscreenDuration, ts);
    }
}

void MediaPlayerPrivate::setFullscreenBuffered(int stopPos) const
{
    if (m_fullscreenProgressBuffered && m_fullscreenProgressBg) {
        Evas_Coord panelWidth, panelHeight;
        int progressWidth;
        evas_object_geometry_get(m_fullscreenProgressBg, 0, 0, &panelWidth, &panelHeight);
        progressWidth = panelWidth * stopPos / 100;
        evas_object_resize(m_fullscreenProgressBuffered, progressWidth, panelHeight);
    }
}

void MediaPlayerPrivate::setFullscreenSeekStart(int posX)
{
    m_seeking = true;
    setFullscreenSeeking(posX);
}

void MediaPlayerPrivate::setFullscreenSeeking(int posX)
{
    if (!m_mmPlayerHandle || !m_contentDuration || !m_seeking)
        return;

    if (m_fullscreenProgressPtr && m_fullscreenProgressBg && m_fullscreenCurrentTime) {
        // move progress pointer
        Evas_Coord panelX, panelWidth;
        int ptrX, ptrY;
        evas_object_geometry_get(m_fullscreenProgressBg, &panelX, 0, &panelWidth, 0);
        evas_object_geometry_get(m_fullscreenProgressPtr, 0, &ptrY, 0, 0);
        if (posX < panelX)
            ptrX = panelX;
        else if (posX > panelX + panelWidth)
            ptrX = panelX + panelWidth;
        else
            ptrX = posX;
        evas_object_move(m_fullscreenProgressPtr, ptrX, ptrY);

        // update current time
        float curTime = m_contentDuration * (ptrX - panelX) / panelWidth;
        char ts[9] = ""; // "00:00:00"
        m_contentSeekPosition = static_cast<int>(curTime / 1000);
        sprintf(ts, playerTimeFormat, MM_PLAY_TIME_ARGS(m_contentSeekPosition));
        evas_object_text_text_set(m_fullscreenCurrentTime, ts);
    }
}

void MediaPlayerPrivate::setFullscreenSeekEnd()
{
    if (!m_mmPlayerHandle || !m_contentDuration)
        return;

    LOG(Media, "%s() m_contentSeekPosition: %d\n", __FUNCTION__, m_contentSeekPosition);
    seek(m_contentSeekPosition);
    m_seeking = false;
}

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if ENABLE(TIZEN_WEBKIT2)
void MediaPlayerPrivate::updateFrameBuffer(unsigned char* targetBuffer, unsigned char* sourceBuffer, int streamSize)
{
    if (!m_contentWidth || !m_contentHeight) {
        LOG(Media, "%s is zero \n", __FUNCTION__);
        return;
    }

    if (!targetBuffer) {
        LOG(Media, "%s no frame buffer \n", __func__);
        return;
    }

    if (!m_sharedPixmap.get()) {
        LOG(Media, "%s no pixmap created \n", __FUNCTION__);
        return;
    }

    m_sharedPixmap->lockSurface();
    /* Get address for write video buffer */
    m_sharedPixmap->querySurface((int *)(&targetBuffer));

    memcpy((unsigned char*)targetBuffer, sourceBuffer, streamSize); // RGBA frame

    m_sharedPixmap->unlockSurface();
}

void MediaPlayerPrivate::setPlatformLayer(void* Layer)
{
    m_platformLayer = static_cast<GraphicsLayer*>(Layer);
}

#endif
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
void MediaPlayerPrivate::createPixmapBuffer(int width, int height, bool forceMode)
{
    if (m_contentWidth != width || m_contentHeight != height || forceMode) {
        Display* display = static_cast<Display*>(ecore_x_display_get());

        if (m_pixmap)
            XFreePixmap(display, m_pixmap);
        m_pixmap = XCreatePixmap(display, m_nativeWindow, width, height, XDefaultDepth(display, DefaultScreen(display)));

        if (m_videoBufferClient)
            m_videoBufferClient->createBufferWithPixmap(m_pixmap);

        if (m_damageForVideoBuffer)
            ecore_x_damage_free(m_damageForVideoBuffer);
        if (m_damageEventHandler)
            ecore_event_handler_del(m_damageEventHandler);
        m_damageForVideoBuffer = ecore_x_damage_new(m_pixmap, ECORE_X_DAMAGE_REPORT_RAW_RECTANGLES);
        m_damageEventHandler = ecore_event_handler_add(ECORE_X_EVENT_DAMAGE_NOTIFY, callbackEmbedVideoPixmapUpdate, this);

        XSync(display, false);
    }

    char* pErrorName = 0;
    int error = MM_ERROR_NONE;
    error = mm_player_set_attribute(m_mmPlayerHandle, &pErrorName,
                  "display_overlay", &m_pixmap, sizeof(m_pixmap),
                  NULL);

    if (error != MM_ERROR_NONE) {
        if (pErrorName) {
            free(pErrorName);
            pErrorName = 0;
        }
        return;
    }
}

void MediaPlayerPrivate::setVideoBufferClient(VideoBufferClient* client)
{
    m_videoBufferClient = client;
    if (m_pixmap)
        createPixmapBuffer(m_contentWidth, m_contentHeight, true);
}
#endif
#endif

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if USE(TIZEN_TEXTURE_MAPPER)
int MediaPlayerPrivate::pixmapID()
{
#if ENABLE(TIZEN_WEBKIT2)
    return (m_sharedPixmap.get() ? m_sharedPixmap->id() : 0);
#else
    return 0;
#endif
}
#endif
#endif
}

#endif // ENABLE(VIDEO) && ENABLE(TIZEN_MM_PLAYER)
