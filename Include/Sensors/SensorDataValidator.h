#ifndef SENSOR_DATA_VALIDATOR_H
#define SENSOR_DATA_VALIDATOR_H

#include "SensorState.h"
#include "SystemStatus.h"
#include "IExcavatorDataSource.h"
#include "SensorValidationConfig.h"

#include <chrono>
#include <array>

class SensorDataValidator {

	private:

		SensorValidationConfig config_;

		std::array<SensorState, 3> sensorStates_;

		std::chrono::steady_clock::time_point lastProcessedDataTime_{};
		bool hasProcessedData_{ false };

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

		explicit SensorDataValidator(const SensorValidationConfig& config);

		void processSensorData(const ExcavatorSensorData& data);
		void checkStaleSensors();

		SystemStatus getSystemStatus() const;

};

#endif // !SENSOR_DATA_VALIDATOR_H