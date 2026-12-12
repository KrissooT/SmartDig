#ifndef SENSOR_ERROR_H
#define SENSOR_ERROR_H

#include "SensorTypes.h"

struct SensorError {

    SensorType sensorType_;
    SensorDataStatus status_;

};

#endif // !SENSOR_ERROR_H