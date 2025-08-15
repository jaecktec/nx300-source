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
#include "Vibrator.h"

#if ENABLE(TIZEN_VIBRATION)

#include "VibratorClient.h"

namespace WebCore {

Vibrator::Vibrator(VibratorClient* vibratorClient)
    : m_vibratorClient(vibratorClient)
    , m_timerStart(this, &Vibrator::timerStartFired)
    , m_timerStop(this, &Vibrator::timerStopFired)
    , m_isVibrating(false)
{
}

Vibrator::~Vibrator()
{
    if (m_vibratorClient)
        m_vibratorClient->vibratorDestroyed();
}

void Vibrator::vibrate(const VibrationPattern& pattern)
{
    int length = pattern.size();

    if (!length) {
        if (m_isVibrating)
            cancelVibration();
        return;
    }

    if (length == 1 && !pattern[0]) {
        if (m_isVibrating)
            cancelVibration();
        return;
    }

    if (!m_isVibrating && !m_timerStart.isActive()) {
        m_pattern = pattern;
        m_timerStart.startOneShot(0);
    }
}

void Vibrator::cancelVibration()
{
    if (m_isVibrating) {
        m_vibratorClient->cancelVibration();
        m_isVibrating = false;
        m_timerStop.stop();
    }
}

void Vibrator::suspendVibration()
{
    if (!m_isVibrating)
        return;

    m_pattern.insert(0, m_timerStop.nextFireInterval());
    m_timerStop.stop();
    cancelVibration();
}

void Vibrator::resumeVibration()
{
    m_timerStart.startOneShot(0);
}

void Vibrator::timerStartFired(Timer<Vibrator>* timer)
{
    ASSERT_UNUSED(timer, timer == &m_timerStart);

    m_timerStart.stop();

    if (m_pattern.size()) {
        m_isVibrating = true;
        m_vibratorClient->vibrate(m_pattern[0]);
        m_timerStop.startOneShot(m_pattern[0] / 1000.0);
        m_pattern.remove(0);
    }
}

void Vibrator::timerStopFired(Timer<Vibrator>* timer)
{
    ASSERT_UNUSED(timer, timer == &m_timerStop);

    m_timerStop.stop();
    m_isVibrating = false;

    if (m_pattern.size()) {
        m_timerStart.startOneShot(m_pattern[0] / 1000.0);
        m_pattern.remove(0);
    }
}

}

#endif

