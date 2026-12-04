
#include <SFML/GpuPreference.hpp>
SFML_DEFINE_DISCRETE_GPU_PREFERENCE
#include <iostream>
#include <algorithm>
#include "Application.h"
#include "ApplicationConfig.h"

Application::Application()
    : window_(sf::VideoMode(gConfig.windowSize), gConfig.windowTitle),
    geometry_{
        2085.0f,
        1100.0f,
        885.0f,
        875.0f
    },

    excavator_(geometry_),

    angles_{
        0.523599f,
        -0.349066f,
        -0.174533f
    },
    renderer_(excavator_)
{
    window_.setFramerateLimit(60);

    excavator_.setAngles(angles_);

    renderer_.updateGroundLine(window_.getSize());

    ui_.setTargetDepth(targetDepth_);
}

bool Application::IsRunning() const {
    return window_.isOpen();
}

void Application::ProcessEvents() {

    while (const std::optional event = window_.pollEvent()) {

        if (event->is<sf::Event::Closed>()) {
            window_.close();
        }

        if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            renderer_.updateGroundLine(resized->size);
        }

        if (const auto* mousePressed =
            event->getIf<sf::Event::MouseButtonPressed>()) {

            if (mousePressed->button == sf::Mouse::Button::Left) {
                isDraggingBoom_ = true;
                lastMousePosition_ = mousePressed->position;
            }
        }

        if (const auto* mouseReleased =
            event->getIf<sf::Event::MouseButtonReleased>()) {

            if (mouseReleased->button == sf::Mouse::Button::Left) {
                isDraggingBoom_ = false;
            }
        }

        if (const auto* mouseMoved =
            event->getIf<sf::Event::MouseMoved>()) {

            if (isDraggingBoom_) {

                const int deltaY =
                    mouseMoved->position.y - lastMousePosition_.y;

                constexpr float sensitivity = 0.005f;

                angles_.boomAngle -= deltaY * sensitivity;

                excavator_.setAngles(angles_);

                lastMousePosition_ = mouseMoved->position;
            }
        }

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {

            if (key->code == sf::Keyboard::Key::Up &&
                !increaseDepthInput_.isPressed) {

                increaseDepthInput_.isPressed = true;
                increaseDepthInput_.repeatTimer = 0.0f;

                targetDepth_ += 10.0f;
            }

            if (key->code == sf::Keyboard::Key::Down &&
                !decreaseDepthInput_.isPressed) {

                decreaseDepthInput_.isPressed = true;
                decreaseDepthInput_.repeatTimer = 0.0f;

                targetDepth_ = std::max(0.0f, targetDepth_ - 10.0f);
            }
        }

        if (const auto* keyRelease = event->getIf<sf::Event::KeyReleased>()) {

            if (keyRelease->code == sf::Keyboard::Key::Up) {
                increaseDepthInput_ = {};
            }

            if (keyRelease->code == sf::Keyboard::Key::Down) {
                decreaseDepthInput_ = {};
            }
        }
    }
}

void Application::Update(float dt) {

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
    excavator_.setAngles(angles_);

    const float currentDepth = excavator_.calculateDepth();

    const float deviation = currentDepth - targetDepth_;

    ui_.updateDepth(currentDepth);
    ui_.updateDeviation(deviation);

    if (increaseDepthInput_.isPressed) {
        increaseDepthInput_.holdDuration += dt;

        increaseDepthInput_.currentStep = std::min(
            1 + static_cast<int>(increaseDepthInput_.holdDuration / 3.0f),
            10
        );

        increaseDepthInput_.repeatTimer += dt;

        constexpr float repeatInterval = 0.2f;

        if (increaseDepthInput_.repeatTimer >= repeatInterval) {
            targetDepth_ += increaseDepthInput_.currentStep * 10.0f;
            increaseDepthInput_.repeatTimer -= repeatInterval;
        }

    }

    if (decreaseDepthInput_.isPressed) {
        decreaseDepthInput_.holdDuration += dt;

        decreaseDepthInput_.currentStep = std::min(
            1 + static_cast<int>(decreaseDepthInput_.holdDuration / 3.0f),
            10
        );

        decreaseDepthInput_.repeatTimer += dt;

        constexpr float repeatInterval = 0.2f;

        if (decreaseDepthInput_.repeatTimer >= repeatInterval) {
            targetDepth_ = std::max(
                0.0f,
                targetDepth_ - decreaseDepthInput_.currentStep * 10.0f);
            decreaseDepthInput_.repeatTimer -= repeatInterval;
        }

    }

    ui_.setTargetDepth(targetDepth_);

}

void Application::Render() {

    window_.clear();

    renderer_.draw(window_);

    ui_.draw(window_);

    window_.display();
}
