/*
    Copyright (C) 2012 Samsung Electronics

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


#include "config.h"
#include "VibratorClientEfl.h"

#if ENABLE(TIZEN_VIBRATION)

#include "ewk_private.h"
#include <wtf/Vector.h>

namespace WebCore {

VibratorClientEfl::VibratorClientEfl(Evas_Object* ewkView)
    : m_view(ewkView)
{
    ASSERT(m_view);
}

void VibratorClientEfl::vibrate(const long& time)
{
    evas_object_smart_callback_call(m_view, "vibrator,vibrate", (void*)&time);
}

void VibratorClientEfl::cancelVibration()
{
    evas_object_smart_callback_call(m_view, "vibrator,cancel", 0);
}

void VibratorClientEfl::vibratorDestroyed()
{
    delete this;
}

}
#endif
