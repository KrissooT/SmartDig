
#include <SFML/GpuPreference.hpp>
SFML_DEFINE_DISCRETE_GPU_PREFERENCE
#include <iostream>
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
    }
}

void Application::Update(float dt) {

    constexpr float rotationSpeed = 1.0f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) {
        angles_.boomAngle -= rotationSpeed * dt;
        excavator_.setAngles(angles_);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        angles_.boomAngle += rotationSpeed * dt;
        excavator_.setAngles(angles_);
    }

    std::cout << window_.getSize().x << "    " << window_.getSize().y << std::endl;

}

void Application::Render() {

    window_.clear();

    renderer_.draw(window_);

    window_.display();
}
