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
#include "UserMediaClientEfl.h"

#if ENABLE(TIZEN_MEDIA_STREAM)

#include "MediaStreamSource.h"

using namespace WebCore;

namespace WebCore {

UserMediaClientEfl::UserMediaClientEfl()
{
}

UserMediaClientEfl::~UserMediaClientEfl()
{
}

void UserMediaClientEfl::pageDestroyed()
{
    return;
}

void UserMediaClientEfl::requestUserMedia(WTF::PassRefPtr<UserMediaRequest> request, const MediaStreamSourceVector& sources)
{
    MediaStreamSourceVector responseSources(sources);
    if (request.get()->audio())
        responseSources.append(MediaStreamSource::create("0", MediaStreamSource::TypeAudio, "Internal microphone"));

    if (request.get()->video()) {
        RefPtr<MediaStreamSource> source;
        if (request.get()->cameraPreferenceEnvironment())
            source = MediaStreamSource::create("1", MediaStreamSource::TypeVideo, "Primary camera");
        else
            source = MediaStreamSource::create("2", MediaStreamSource::TypeVideo, "Self camera");

        responseSources.append(source);
    }

    request.get()->succeed(responseSources);

    return;
}

void UserMediaClientEfl::cancelUserMediaRequest(UserMediaRequest* request)
{
    return;
}

} // namespace WebCore

#endif // ENABLE(TIZEN_MEDIA_STREAM)
