/*
 * Copyright (C) 2011 Samsung Electronics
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
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 *
 */
#ifndef DeviceMotionClientEfl_h
#define DeviceMotionClientEfl_h

#include "DeviceMotionClient.h"
#include "DeviceMotionData.h"

#if ENABLE(TIZEN_DEVICE_ORIENTATION)
#include "RefPtr.h"
#include <sensor.h>
#endif

namespace WebCore {

class SensorEventProvider;
class SensorItem;

class DeviceMotionClientEfl : public DeviceMotionClient {
public:
    DeviceMotionClientEfl();
    virtual ~DeviceMotionClientEfl();

    virtual void setController(DeviceMotionController*);
    virtual void startUpdating();
    virtual void stopUpdating();
    virtual DeviceMotionData* currentDeviceMotion() const;
    virtual void deviceMotionControllerDestroyed();

private:
    DeviceMotionController* m_controller;

#if ENABLE(TIZEN_DEVICE_ORIENTATION)
    void didChangeDeviceMotion(float x, float y, float z);
    static void onMotionChanged(unsigned int, sensor_event_data_t*, void*);

    SensorEventProvider* m_gyroscopeProvider;
    SensorItem* m_sensorItem;

    RefPtr<DeviceMotionData> m_motionData;
#endif
};

} // namespece WebCore

#endif // DeviceMotionClientEfl_h
