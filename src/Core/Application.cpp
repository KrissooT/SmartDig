#include <SFML/GpuPreference.hpp>
SFML_DEFINE_DISCRETE_GPU_PREFERENCE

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
    renderer_(excavator_),

    camera_(window_.getSize())

{
    window_.setFramerateLimit(60);

    excavator_.setAngles(angles_);

    renderer_.updateGroundLine(window_.getSize());

    renderer_.updateTargetLine(window_.getSize(), depthController_.getTargetDepth());

    ui_.setTargetDepth(depthController_.getTargetDepth());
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
            renderer_.updateTargetLine(resized->size, depthController_.getTargetDepth());
            camera_.onResize(resized->size);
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
            if (key->code == sf::Keyboard::Key::Up) {
                depthController_.pressIncrease();
            }

            if (key->code == sf::Keyboard::Key::Down) {
                depthController_.pressDecrease();
            }
        }

        if (const auto* keyRelease = event->getIf<sf::Event::KeyReleased>()) {
            if (keyRelease->code == sf::Keyboard::Key::Up) {
                depthController_.releaseIncrease();
            }

            if (keyRelease->code == sf::Keyboard::Key::Down) {
                depthController_.releaseDecrease();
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

    depthController_.update(dt);

    const float currentDepth = excavator_.calculateDepth();
    const float targetDepth = depthController_.getTargetDepth();
    const float deviation = currentDepth - targetDepth;

    ui_.updateDepth(currentDepth);
    ui_.updateDeviation(deviation);
    ui_.setTargetDepth(targetDepth);

    renderer_.updateTargetLine(window_.getSize(), targetDepth);

    camera_.update(renderer_.getTargetLineY(), dt);
}

void Application::Render() {

    window_.clear();

    window_.setView(camera_.getView());
    renderer_.draw(window_);

    window_.setView(window_.getDefaultView());
    ui_.draw(window_);

    window_.display();
}
