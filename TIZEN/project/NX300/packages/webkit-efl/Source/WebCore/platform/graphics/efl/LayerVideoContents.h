/*
    Copyright (C) 2011 Samsung Electronics

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/

#ifndef LayerVideoContents_h
#define LayerVideoContents_h

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)

#include "LayerContents.h"

namespace WebCore {

class MediaPlayerPrivate;
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
class VideoBufferManager;
#endif

class LayerVideoContents : public LayerContents {
public:
    static PassRefPtr<LayerContents> create(EflLayer* owner);

    virtual ~LayerVideoContents();

    virtual EflLayer::ContentsType type() const { return EflLayer::VideoContentsType; }

    virtual void drawContents(const FloatRect& contentRect, const FloatRect& dirtyRect, float zoomFactor);
    virtual void updateTexture(LayerTextureManager*);

    void setVideo(MediaPlayerPrivate*);

protected:
    LayerVideoContents(EflLayer* owner);

    MediaPlayerPrivate* m_mediaPlayer;

    IntRect m_updateRect;

    bool m_needToUpdateTexture;
    bool m_useSubImageUpdate;
#if ENABLE(TIZEN_HTML5_VIDEO_PIXMAP_BUFFER)
    RefPtr<VideoBufferManager> m_videoBufferManager;
#endif
};

} // namespace WebCore

#endif

#endif // LayerVideoContents_h
