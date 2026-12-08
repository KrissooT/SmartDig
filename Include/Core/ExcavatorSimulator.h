#ifndef EXCAVATOR_SIMULATOR_H
#define EXCAVATOR_SIMULATOR_H

#include "Excavator.h"

class ExcavatorSimulator {

	private:

		ExcavatorAngles& angles_;

	public:

		ExcavatorSimulator(ExcavatorAngles& angles);

		void rotateBoom(float deltaY);

		void update(float dt, float armDirection, float bucketDirection);
};

#endif // !EXCAVATOR_SIMULATOR_H
