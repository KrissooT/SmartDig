#ifndef I_EXCAVATOR_DATA_SOURCE_H
#define I_EXCAVATOR_DATA_SOURCE_H

#include "ExcavatorSensorData.h"

class IExcavatorDataSource {
public:
    virtual ~IExcavatorDataSource() = default;

    virtual void update(float dt) = 0;

    virtual const ExcavatorSensorData& getData() const = 0;
};

#endif // !I_EXCAVATOR_DATA_SOURCE_H
