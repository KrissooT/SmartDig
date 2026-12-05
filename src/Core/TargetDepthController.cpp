#include <algorithm>

#include "TargetDepthController.h"

TargetDepthController::TargetDepthController(float initialDepth)
    : targetDepth_(std::max(0.0f, initialDepth))
{

}

void TargetDepthController::processInput(InputState& input, float direction,float dt)
{
    if (!input.isPressed)
        return;

    input.holdDuration += dt;

    input.currentStep = std::min(
        1 + static_cast<int>(input.holdDuration / 3.0f),
        10
    );

    input.repeatTimer += dt;

    constexpr float repeatInterval = 0.2f;

    while (input.repeatTimer >= repeatInterval) {
        targetDepth_ = std::max(
            0.0f,
            targetDepth_ + direction * input.currentStep * 10.0f
        );

        input.repeatTimer -= repeatInterval;
    }

}

void TargetDepthController::pressIncrease() {
    if (!increaseInput_.isPressed) {

        increaseInput_.isPressed = true;
        increaseInput_.repeatTimer = 0.0f;

        targetDepth_ += 10.0f;
    }
}

void TargetDepthController::pressDecrease() {
    if (!decreaseInput_.isPressed) {

        decreaseInput_.isPressed = true;
        decreaseInput_.repeatTimer = 0.0f;

        targetDepth_ = std::max(0.0f, targetDepth_ - 10.0f);
    }
}

void TargetDepthController::releaseIncrease() {
    increaseInput_ = {};
}

void TargetDepthController::releaseDecrease() {
    decreaseInput_ = {};
}

void TargetDepthController::update(float dt) {
    processInput(increaseInput_, 1.0f, dt);
    processInput(decreaseInput_, -1.0f, dt);
}

float TargetDepthController::getTargetDepth() const {
    return targetDepth_;
}