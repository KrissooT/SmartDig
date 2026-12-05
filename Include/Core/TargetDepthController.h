#ifndef TARGET_DEPTH_CONTROLLER_H
#define TARGET_DEPTH_CONTROLLER_H

class TargetDepthController {

    private:
        struct InputState {
            float holdDuration = 0.0f;
            float repeatTimer = 0.0f;
            int currentStep = 1;
            bool isPressed = false;
        };

        InputState increaseInput_;
        InputState decreaseInput_;

        float targetDepth_;

        void processInput(InputState& input, float direction, float dt);

    public:
        explicit TargetDepthController(float initialDepth);

        void pressIncrease();
        void pressDecrease();

        void releaseIncrease();
        void releaseDecrease();

        void update(float dt);

        float getTargetDepth() const;

};

#endif // !TARGET_DEPTH_CONTROLLER_H
