#include "ExcavatorSimulator.h"

ExcavatorSimulator::ExcavatorSimulator(ExcavatorAngles& angles)
	: angles_(angles)
{

}

void ExcavatorSimulator::update(float dt) {

    constexpr float rotationSpeed = 1.0f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        angles_.armAngle -= rotationSpeed * dt;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        angles_.armAngle += rotationSpeed * dt;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E)) {
        angles_.bucketAngle -= rotationSpeed * dt;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        angles_.bucketAngle += rotationSpeed * dt;
    }

}