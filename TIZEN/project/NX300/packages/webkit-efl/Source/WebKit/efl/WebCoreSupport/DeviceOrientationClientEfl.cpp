/*
 * Copyright (C) 2011 Samsung Electronics
 *
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE COMPUTER, INC. ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL APPLE COMPUTER, INC. OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 * OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"

#if ENABLE(DEVICE_ORIENTATION)
#include "DeviceOrientationClientEfl.h"

#include "NotImplemented.h"

#if ENABLE(TIZEN_DEVICE_ORIENTATION)
#include "DeviceOrientationController.h"
#include "SensorEventProvider.h"
#include "SensorItem.h"
#include "SensorManager.h"
#endif

namespace WebCore {

DeviceOrientationClientEfl::DeviceOrientationClientEfl()
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    : m_sensorItem(0)
#endif
{
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
#endif
}

DeviceOrientationClientEfl::~DeviceOrientationClientEfl()
{
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    if (m_sensorItem) {
        if (m_sensorItem->updating()) {
            stopUpdating();
        }
        delete m_sensorItem;
    }
#endif
}

void DeviceOrientationClientEfl::deviceOrientationControllerDestroyed()
{
    delete this;
}

void DeviceOrientationClientEfl::setController(DeviceOrientationController* controller)
{
    m_controller = controller;

#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    SensorEventProvider* provider = SensorManager::instance()->createOrGetSensorEventProvider(ACCELEROMETER_EVENT_ORIENTATION_DATA_REPORT_ON_TIME, true);
    m_sensorItem = new SensorItem(provider, onOrientationChanged, this);
#endif
}

void DeviceOrientationClientEfl::startUpdating()
{
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    m_sensorItem->startUpdating();
#endif

    notImplemented();
}

void DeviceOrientationClientEfl::stopUpdating()
{
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    m_sensorItem->stopUpdating();
#endif

    notImplemented();
}

DeviceOrientation* DeviceOrientationClientEfl::lastOrientation() const
{
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    return m_orientation.get();
#endif

    notImplemented();
    return 0;
}

#if ENABLE(TIZEN_DEVICE_ORIENTATION)
void DeviceOrientationClientEfl::didChangeDeviceOrientation(float alpha, float beta, float gamma)
{
    if (!m_controller)
        return;

    m_orientation = DeviceOrientation::create(true, alpha, true, beta, true, gamma);
    m_controller->didChangeDeviceOrientation(m_orientation.get());
}

void DeviceOrientationClientEfl::onOrientationChanged(unsigned int, sensor_event_data_t* event, void* data)
{
    sensor_data_t* sensorData = static_cast<sensor_data_t*>(event->event_data);
    if (!sensorData)
        return;

    DeviceOrientationClientEfl* self = static_cast<DeviceOrientationClientEfl*>(data);
    self->didChangeDeviceOrientation(sensorData->values[0], -1 * sensorData->values[1], -1 * sensorData->values[2]);
}
#endif

}
#endif
