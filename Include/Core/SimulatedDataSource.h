#ifndef SIMULATED_DATA_SOURCE_H
#define SIMULATED_DATA_SOURCE_H

#include "IExcavatorDataSource.h"
#include "ExcavatorSimulator.h"

class SimulatedDataSource : public IExcavatorDataSource {

private:
    ExcavatorSensorData data_;
    ExcavatorSimulator simulator_;

    float armDirection_ = 0.0f;
    float bucketDirection_ = 0.0f;

public:
    SimulatedDataSource();

    void setMovement(float armDirection, float bucketDirection);

    void rotateBoom(float deltaY);

    void update(float dt) override;

    const ExcavatorSensorData& getData() const override;

};

#endif //!SIMULATED_DATA_SOURCE_H