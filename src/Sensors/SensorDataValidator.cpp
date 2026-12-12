#include "SensorDataValidator.h"

#include <cmath>
#include <cstddef>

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

void SensorDataValidator::processSensorData(const ExcavatorSensorData& data) {

    if (!data.connectionValid) {
        systemStatus_ = SystemStatus::SensorFault;
        return;
    }

    const auto now = std::chrono::steady_clock::now();

    processSingleSensor(SensorType::Boom, data.angles.boomAngle, now);
    processSingleSensor(SensorType::Arm, data.angles.armAngle, now);
    processSingleSensor(SensorType::Bucket, data.angles.bucketAngle, now);

    updateSystemStatus();
}

void SensorDataValidator::processSingleSensor(
    SensorType type,
    float value,
    std::chrono::steady_clock::time_point now
) {
    SensorState& state = getSensorState(type);

    state.lastReceivedTime_ = now;
    state.hasReceivedMessage_ = true;

    const bool isValid = validateSensorValue(type, value);

    if (isValid) {
        state.status_ = SensorDataStatus::Valid;
        state.consecutiveInvalidCount_ = 0;
        state.lastValidValue_ = value;
        state.lastValidTime_ = now;
        state.hasValidReading_ = true;
    }
    else {
        state.consecutiveInvalidCount_++;

        if (state.consecutiveInvalidCount_ >= 5) {
            state.status_ = SensorDataStatus::SensorFault;
        }
        else {
            state.status_ = SensorDataStatus::InvalidValue;
        }
    }
}

void SensorDataValidator::updateSystemStatus() {

    bool hasSensorFault = false;
    bool hasStaleData = false;
    bool waitingForData = false;
    bool hasInvalidData = false;

    for (const SensorState& state : sensorStates_) {

        if (state.status_ == SensorDataStatus::SensorFault) {
            hasSensorFault = true;
        }

        if (state.status_ == SensorDataStatus::StaleData) {
            hasStaleData = true;
        }

        if (!state.hasValidReading_ ||
            state.status_ == SensorDataStatus::WaitingForData) {
            waitingForData = true;
        }

        if (state.status_ == SensorDataStatus::InvalidValue ||
            state.status_ == SensorDataStatus::OutOfRange ||
            state.status_ == SensorDataStatus::ImplausibleChange) {
            hasInvalidData = true;
        }
    }

    if (hasSensorFault) {
        systemStatus_ = SystemStatus::SensorFault;
    }
    else if (hasStaleData) {
        systemStatus_ = SystemStatus::StaleData;
    }
    else if (waitingForData) {
        systemStatus_ = SystemStatus::WaitingForData;
    }
    else if (hasInvalidData) {
        systemStatus_ = SystemStatus::InvalidData;
    }
    else {
        systemStatus_ = SystemStatus::Valid;
    }
}

SystemStatus SensorDataValidator::getSystemStatus() const {
    return systemStatus_;
}

SensorState& SensorDataValidator::getSensorState(SensorType type) {
    return sensorStates_[static_cast<std::size_t>(type)];
}