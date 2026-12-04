#ifndef DEPTH_INPUT_STATE_H
#define DEPTH_INPUT_STATE_H

struct DepthInputState {
	float holdDuration = 0.0f;
	float repeatTimer = 0.0f;
	float currentStep = 1.0f;
	bool isPressed = false;
};

#endif // !DEPTH_INPUT_STATE_H
