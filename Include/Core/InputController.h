#ifndef INPUT_CONTROLLER_H
#define INPUT_CONTROLLER_H

#include "TargetDepthController.h"

#include <SFML/Graphics.hpp>

class InputController {

	private:

		TargetDepthController& targetDepthController_;

	public:

		InputController(TargetDepthController& targetDepthController);

		void handleKeyPressed(const sf::Event::KeyPressed& event);
		void handleKeyReleased(const sf::Event::KeyReleased& event);

};

#endif // !INPUT_CONTROLLER_H
