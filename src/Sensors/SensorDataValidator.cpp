#include "SensorDataValidator.h"

#include <cmath>

SensorDataValidator::SensorDataValidator()
    : sensorStates_{
        SensorState{SensorType::Boom},
        SensorState{SensorType::Arm},
        SensorState{SensorType::Bucket}
    }
{

}

bool SensorDataValidator::validateSensorValue(SensorType type, float value) {

    if (!std::isfinite(value)) {
        return false;
    }

    return true;
}

SystemStatus SensorDataValidator::getSystemStatus() const {
    return systemStatus_;
}