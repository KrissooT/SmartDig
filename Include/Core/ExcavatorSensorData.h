#ifndef EXCAVATOR_SENSOR_DATA_H
#define EXCAVATOR_SENSOR_DATA_H

#include "Excavator.h"

#include <chrono>

struct SensorStatus {
    bool boomValid = false;
    bool armValid = false;
    bool bucketValid = false;
};

struct ExcavatorSensorData {

    ExcavatorAngles angles{};
    SensorStatus sensorStatus{};

    bool connectionValid = false;

    std::chrono::steady_clock::time_point lastReceivedTime{};
};

#endif // !EXCAVATOR_SENSOR_DATA_H
