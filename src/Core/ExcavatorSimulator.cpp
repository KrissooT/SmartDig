#include "ExcavatorSimulator.h"

ExcavatorSimulator::ExcavatorSimulator(ExcavatorAngles& angles)
	: angles_(angles)
{

}

void ExcavatorSimulator::rotateBoom(float deltaY) {

    constexpr float sensitivity = 0.005f;

    angles_.boomAngle -= deltaY * sensitivity;

}

void ExcavatorSimulator::update(float dt, float armDirection, float bucketDirection) {

    constexpr float rotationSpeed = 1.0f;

    if (armDirection < 0) {
        angles_.armAngle -= rotationSpeed * dt;
    }

    if (armDirection > 0) {
        angles_.armAngle += rotationSpeed * dt;
    }

    if (bucketDirection < 0) {
        angles_.bucketAngle -= rotationSpeed * dt;
    }

    if (bucketDirection > 0) {
        angles_.bucketAngle += rotationSpeed * dt;
    }

}