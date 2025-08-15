/*
 * Copyright (C) 2012 Samsung Electronics
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "config.h"
#include "SensorManager.h"

#include "SensorEventProvider.h"

namespace WebCore {

SensorManager* SensorManager::instance()
{
    static SensorManager instance;
    return &instance;
}

SensorManager::SensorManager()
    : m_accelerometerHandle(-1)
    , m_gyroscopeHandle(-1)
{
}

SensorManager::~SensorManager()
{
    if (m_accelerometerHandle >= 0) {
        sf_stop(m_accelerometerHandle);
        sf_disconnect(m_accelerometerHandle);
    }

    if (m_gyroscopeHandle >= 0) {
        sf_stop(m_gyroscopeHandle);
        sf_disconnect(m_gyroscopeHandle);
    }

    for (size_t i = 0;i < m_eventProviders.size(); ++i) {
        delete m_eventProviders[i];
    }
}

SensorEventProvider* SensorManager::createOrGetSensorEventProvider(unsigned int eventType, bool isAsync)
{
    for (size_t i = 0;i < m_eventProviders.size(); ++i) {
        if (m_eventProviders[i]->eventType() == eventType && m_eventProviders[i]->isAsync() == isAsync)
            return m_eventProviders[i];
    }

    int handle = requestHandleForEvent(eventType);
    SensorEventProvider* eventProvider = new SensorEventProvider(handle, eventType, isAsync);
    m_eventProviders.append(eventProvider);
    return eventProvider;
}

int SensorManager::requestHandleForEvent(unsigned int eventType)
{
    bool accelerometerRequired = false;

    switch (eventType) {
    case ACCELEROMETER_EVENT_ROTATION_CHECK:
    case ACCELEROMETER_EVENT_RAW_DATA_REPORT_ON_TIME:
    case ACCELEROMETER_EVENT_ORIENTATION_DATA_REPORT_ON_TIME:
        accelerometerRequired = true;
        break;
    }

    if (accelerometerRequired) {
        if (m_accelerometerHandle < 0) {
            m_accelerometerHandle = sf_connect(ACCELEROMETER_SENSOR);
            sf_start(m_accelerometerHandle, 0);
        }
        return m_accelerometerHandle;
    } else {
        if (m_gyroscopeHandle < 0) {
            m_gyroscopeHandle = sf_connect(GYROSCOPE_SENSOR);
            sf_start(m_gyroscopeHandle, 0);
        }
        return m_gyroscopeHandle;
    }

}

}
