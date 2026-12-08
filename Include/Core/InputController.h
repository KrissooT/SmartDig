#ifndef INPUT_CONTROLLER_H
#define INPUT_CONTROLLER_H

#include "TargetDepthController.h"
#include "ExcavatorSimulator.h"

#include <SFML/Graphics.hpp>

class InputController {

	private:

		bool isDraggingBoom_ = false;
		sf::Vector2i lastMousePosition_{};

		bool isArmMovingPositive_ = false;
		bool isArmMovingNegative_ = false;

		bool isBucketMovingPositive_ = false;
		bool isBucketMovingNegative_ = false;

		TargetDepthController& targetDepthController_;
		ExcavatorSimulator& excavatorSimulator_;

	public:

		InputController(
			TargetDepthController& targetDepthController,
			ExcavatorSimulator& excavatorSimulator
		);

		//Keyboard
		void handleKeyPressed(const sf::Event::KeyPressed& event);
		void handleKeyReleased(const sf::Event::KeyReleased& event);

		//Mouse
		void handleMouseButtonPressed(const sf::Event::MouseButtonPressed& event);
		void handleMouseButtonReleased(const sf::Event::MouseButtonReleased& event);
		void handleMouseMoved(const sf::Event::MouseMoved& event);

		void update(float dt);

};

#endif // !INPUT_CONTROLLER_H
