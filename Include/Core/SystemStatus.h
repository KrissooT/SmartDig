#ifndef SYSTEM_STATUS_H
#define SYSTEM_STATUS_H

enum class SystemStatus
{
    WaitingForData,
    Valid,
    SensorFault,
    StaleData,
    InvalidData
};

#endif // !SYSTEM_STATUS_H
