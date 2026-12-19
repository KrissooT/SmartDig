#ifndef SENSOR_VALIDATION_CONFIG_H
#define SENSOR_VALIDATION_CONFIG_H

struct SensorAngleLimits {
    float minAngle;
    float maxAngle;
};

struct SensorValidationConfig {

    SensorAngleLimits boomLimits;
    SensorAngleLimits armLimits;
    SensorAngleLimits bucketLimits;

};

#endif // !SENSOR_VALIDATION_CONFIG_H
