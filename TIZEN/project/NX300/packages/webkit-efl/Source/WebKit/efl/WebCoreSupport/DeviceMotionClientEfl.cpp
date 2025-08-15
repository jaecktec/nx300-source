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
#include "DeviceMotionClientEfl.h"
#include "NotImplemented.h"

#if ENABLE(TIZEN_DEVICE_ORIENTATION)
#include "DeviceMotionController.h"
#include "SensorEventProvider.h"
#include "SensorItem.h"
#include "SensorManager.h"
#endif

namespace WebCore {

DeviceMotionClientEfl::DeviceMotionClientEfl()
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    : m_sensorItem(0)
#endif
{
}

DeviceMotionClientEfl::~DeviceMotionClientEfl()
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

void DeviceMotionClientEfl::deviceMotionControllerDestroyed()
{
    delete this;
}

void DeviceMotionClientEfl::setController(DeviceMotionController* controller)
{
    m_controller = controller;

#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    if (!m_sensorItem) {
        SensorEventProvider* provider = SensorManager::instance()->createOrGetSensorEventProvider(ACCELEROMETER_EVENT_RAW_DATA_REPORT_ON_TIME, true);
        m_sensorItem = new SensorItem(provider, onMotionChanged, this);

        m_gyroscopeProvider = SensorManager::instance()->createOrGetSensorEventProvider(GYRO_BASE_DATA_SET, false);
    }
#endif
}

void DeviceMotionClientEfl::startUpdating()
{
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    if (m_sensorItem)
        m_sensorItem->startUpdating();
#endif

    notImplemented();
}

void DeviceMotionClientEfl::stopUpdating()
{
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    if (m_sensorItem)
        m_sensorItem->stopUpdating();
#endif

    notImplemented();
}

DeviceMotionData* DeviceMotionClientEfl::currentDeviceMotion() const
{
#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    return m_motionData.get();
#endif

    notImplemented();
    return 0;
}

#if ENABLE(TIZEN_DEVICE_ORIENTATION)
void DeviceMotionClientEfl::didChangeDeviceMotion(float x, float y, float z)
{
    if (!m_controller)
        return;

    RefPtr<DeviceMotionData::Acceleration> accelerationIncludingGravity = DeviceMotionData::Acceleration::create(true, x, true, y, true, z);

    sensor_data_t gyroscopeData;
    bool rotationRateAvailable = false;
    float rotationRateAlpha = 0;
    float rotationRateBeta = 0;
    float rotationRateGamma = 0;

    if (m_gyroscopeProvider->getCurrentValue(&gyroscopeData)) {
        rotationRateAvailable = true;
        rotationRateAlpha = gyroscopeData.values[0];
        rotationRateBeta = gyroscopeData.values[1] * -1;
        rotationRateGamma = gyroscopeData.values[2] * -1;
    }

    RefPtr<DeviceMotionData::RotationRate> rotationRate = DeviceMotionData::RotationRate::create(
            /* alpha available */ rotationRateAvailable, rotationRateAlpha,
            /* beta available */ rotationRateAvailable, rotationRateBeta,
            /* gamma available */ rotationRateAvailable, rotationRateGamma);

    m_motionData = DeviceMotionData::create(
            accelerationIncludingGravity, /* FIXME: Needs to provide acceleration without gravity */
            accelerationIncludingGravity,
            rotationRate,
            true,
            SensorEventProvider::interval());
    m_controller->didChangeDeviceMotion(m_motionData.get());
}

void DeviceMotionClientEfl::onMotionChanged(unsigned int, sensor_event_data_t* event, void* data)
{
    sensor_data_t* sensorData = static_cast<sensor_data_t*>(event->event_data);
    if (!sensorData)
        return;

    DeviceMotionClientEfl* self = static_cast<DeviceMotionClientEfl*>(data);
    self->didChangeDeviceMotion(sensorData->values[0], -1 * sensorData->values[1], -1 * sensorData->values[2]);
}
#endif

}
#endif
