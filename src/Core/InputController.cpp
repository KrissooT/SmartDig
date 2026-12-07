#include "InputController.h"


InputController::InputController(TargetDepthController& targetDepthController)
	: targetDepthController_(targetDepthController)
{

}

void InputController::handleKeyPressed(const sf::Event::KeyPressed& event) {

	if (event.code == sf::Keyboard::Key::Up) {
		targetDepthController_.pressIncrease();
	}

	if (event.code == sf::Keyboard::Key::Down) {
		targetDepthController_.pressDecrease();
	}

}

void InputController::handleKeyReleased(const sf::Event::KeyReleased& event) {

	if (event.code == sf::Keyboard::Key::Up) {
		targetDepthController_.releaseIncrease();
	}

	if (event.code == sf::Keyboard::Key::Down) {
		targetDepthController_.releaseDecrease();
	}

}