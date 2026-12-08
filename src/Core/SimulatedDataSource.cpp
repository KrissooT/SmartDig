#include "SimulatedDataSource.h"

#include <chrono>

SimulatedDataSource::SimulatedDataSource()
    : simulator_(data_.angles)
{
    data_.sensorStatus.boomValid = true;
    data_.sensorStatus.armValid = true;
    data_.sensorStatus.bucketValid = true;

    data_.connectionValid = true;
    data_.lastReceivedTime = std::chrono::steady_clock::now();
}

void SimulatedDataSource::setMovement(
    float armDirection,
    float bucketDirection)
{
    armDirection_ = armDirection;
    bucketDirection_ = bucketDirection;
}

void SimulatedDataSource::rotateBoom(float deltaY) {
    simulator_.rotateBoom(deltaY);
}

void SimulatedDataSource::update(float dt)
{
    simulator_.update(dt, armDirection_, bucketDirection_);

    data_.lastReceivedTime = std::chrono::steady_clock::now();
}

const ExcavatorSensorData& SimulatedDataSource::getData() const
{
    return data_;
}
