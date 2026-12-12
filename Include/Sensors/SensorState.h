#ifndef SENSOR_STATE_H
#define SENSOR_STATE_H

#include "SensorTypes.h"

#include <chrono>

struct SensorState {

	SensorType type_;
	SensorDataStatus status_{ SensorDataStatus::WaitingForData };

	int consecutiveInvalidCount_{ 0 };
	int consecutiveValidCount_{ 0 };

	float lastValidValue_{ 0.0f };
	bool hasValidReading_{ false };
	bool hasReceivedMessage_{ false };

	std::chrono::steady_clock::time_point lastReceivedTime_{};
	std::chrono::steady_clock::time_point lastValidTime_{};

	explicit SensorState(SensorType type)
		: type_(type)
	{
	}
};

#endif // !SENSOR_STATE_H
