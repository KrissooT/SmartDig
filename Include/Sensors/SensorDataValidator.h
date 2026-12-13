#ifndef SENSOR_DATA_VALIDATOR_H
#define SENSOR_DATA_VALIDATOR_H

#include "SensorState.h"
#include "SensorError.h"
#include "SystemStatus.h"
#include "IExcavatorDataSource.h"

#include <chrono>
#include <array>
#include <vector>

class SensorDataValidator {

	private:

		std::array<SensorState, 3> sensorStates_;

		std::chrono::steady_clock::time_point lastProcessedDataTime_{};
		bool hasProcessedData_{ false };

		std::vector<SensorError> activeErrors_;

		SystemStatus systemStatus_{SystemStatus::WaitingForData};

		bool validateSensorValue(SensorType type, float value);

		SensorState& getSensorState(SensorType type);

		void processSingleSensor(
			SensorType type,
			float value,
			std::chrono::steady_clock::time_point receivedTime
		);

		void updateSystemStatus();

	public:

		SensorDataValidator();

		void processSensorData(const ExcavatorSensorData& data);
		void checkStaleSensors();

		SystemStatus getSystemStatus() const;

};

#endif // !SENSOR_DATA_VALIDATOR_H
