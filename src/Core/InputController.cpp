#include "InputController.h"


InputController::InputController(
	TargetDepthController& targetDepthController,
	ExcavatorSimulator& excavatorSimulator
)
	: targetDepthController_(targetDepthController),
	  excavatorSimulator_(excavatorSimulator)
{

}

void InputController::handleKeyPressed(const sf::Event::KeyPressed& event) {

	//Target Depth Line
	if (event.code == sf::Keyboard::Key::Up) {
		targetDepthController_.pressIncrease();
	}

	if (event.code == sf::Keyboard::Key::Down) {
		targetDepthController_.pressDecrease();
	}

	//Arm
	if (event.code == sf::Keyboard::Key::W) {
		isArmMovingNegative_ = true;
	}

	if (event.code == sf::Keyboard::Key::S) {
		isArmMovingPositive_ = true;
	}

	//Bucket
	if (event.code == sf::Keyboard::Key::E) {
		isBucketMovingNegative_ = true;
	}

	if (event.code == sf::Keyboard::Key::D) {
		isBucketMovingPositive_ = true;
	}

}

void InputController::handleKeyReleased(const sf::Event::KeyReleased& event) {

	//Target Depth Line
	if (event.code == sf::Keyboard::Key::Up) {
		targetDepthController_.releaseIncrease();
	}

	if (event.code == sf::Keyboard::Key::Down) {
		targetDepthController_.releaseDecrease();
	}

	//Arm
	if (event.code == sf::Keyboard::Key::W) {
		isArmMovingNegative_ = false;
	}

	if (event.code == sf::Keyboard::Key::S) {
		isArmMovingPositive_ = false;
	}

	//Bucket
	if (event.code == sf::Keyboard::Key::E) {
		isBucketMovingNegative_ = false;
	}

	if (event.code == sf::Keyboard::Key::D) {
		isBucketMovingPositive_ = false;
	}
}

void InputController::handleMouseButtonPressed(const sf::Event::MouseButtonPressed& event) {

	if (event.button == sf::Mouse::Button::Left) {
		isDraggingBoom_ = true;
		lastMousePosition_ = event.position;
	}

}

void InputController::handleMouseButtonReleased(const sf::Event::MouseButtonReleased& event) {

	if (event.button == sf::Mouse::Button::Left) {
		isDraggingBoom_ = false;
	}

}

void InputController::handleMouseMoved(const sf::Event::MouseMoved& event) {

	if (isDraggingBoom_) {

		const int deltaY =
			event.position.y - lastMousePosition_.y;

		excavatorSimulator_.rotateBoom(static_cast<float>(deltaY));

		lastMousePosition_ = event.position;
	}

}

void InputController::update(float dt) {

	float armDirection = 0.0f;
	float bucketDirection = 0.0f;

	//Arm
	if (isArmMovingNegative_ && !isArmMovingPositive_) {
		armDirection = -1.0f;
	}
	else if (isArmMovingPositive_ && !isArmMovingNegative_) {
		armDirection = 1.0f;
	}

	//Bucket
	if (isBucketMovingNegative_ && !isBucketMovingPositive_) {
		bucketDirection = -1.0f;
	}
	else if (isBucketMovingPositive_ && !isBucketMovingNegative_) {
		bucketDirection = 1.0f;
	}

	excavatorSimulator_.update(dt, armDirection, bucketDirection);
}