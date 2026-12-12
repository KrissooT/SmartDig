#ifndef SENSOR_TYPES_H
#define SENSOR_TYPES_H

enum class SensorType {

	Boom,
	Arm,
	Bucket

};

enum class SensorDataStatus {

	WaitingForData,
	Valid,
	InvalidValue,
	OutOfRange,
	ImplausibleChange,
	StaleData,
	SensorFault

};

#endif // !SENSOR_TYPES_H
