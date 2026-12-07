#ifndef EXCAVATOR_SIMULATOR_H
#define EXCAVATOR_SIMULATOR_H

#include <SFML/Graphics.hpp>

#include "Excavator.h"

class ExcavatorSimulator {

	private:

		ExcavatorAngles& angles_;

	public:

		ExcavatorSimulator(ExcavatorAngles& angles);

		void update(float dt);
};

#endif // !EXCAVATOR_SIMULATOR_H
