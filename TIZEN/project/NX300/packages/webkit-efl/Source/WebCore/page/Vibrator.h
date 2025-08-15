/*
    Copyright (C) 2012 Samsung Electronics

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/

#ifndef Vibrator_h
#define Vibrator_h

#include "Timer.h"
#include <wtf/Vector.h>

namespace WebCore {

typedef Vector<long> VibrationPattern;

class VibratorClient;

class Vibrator {
public:
    Vibrator(VibratorClient*);
    ~Vibrator();

    void vibrate(const VibrationPattern&);
    void cancelVibration();

    // FIXME : Add suspendVibration() and resumeVibration() to the page visibility feature, when the document.hidden attribute is changed.
    void suspendVibration();
    void resumeVibration();
    void timerStartFired(Timer<Vibrator>*);
    void timerStopFired(Timer<Vibrator>*);

private:
    VibratorClient* m_vibratorClient;
    Timer<Vibrator> m_timerStart;
    Timer<Vibrator> m_timerStop;
    bool m_isVibrating;
    VibrationPattern m_pattern;
};

} // namespace WebCore

#endif // Vibrator_h

