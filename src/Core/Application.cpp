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

      dataSource_(),

      sensorValidationConfig_{},
      sensorValidator_(sensorValidationConfig_),

      renderer_(excavator_),
      
      inputController_(depthController_, dataSource_),

      camera_(window_.getSize())  

{
    window_.setFramerateLimit(60);

    excavator_.setAngles(dataSource_.getData().angles);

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

        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            inputController_.handleMouseButtonPressed(*mousePressed);
        }

        if (const auto* mouseReleased = event->getIf<sf::Event::MouseButtonReleased>()) {
            inputController_.handleMouseButtonReleased(*mouseReleased);
        }

        if (const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>()) {
            inputController_.handleMouseMoved(*mouseMoved);
        }

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            inputController_.handleKeyPressed(*key);
        }

        if (const auto* keyRelease = event->getIf<sf::Event::KeyReleased>()) {
            inputController_.handleKeyReleased(*keyRelease);
        }
    }
}

void Application::Update(float dt) {

    inputController_.update();

    dataSource_.update(dt);

    const ExcavatorSensorData& sensorData = dataSource_.getData();

    sensorValidator_.processSensorData(sensorData);
    sensorValidator_.checkStaleSensors();

    ui_.setSensorStatus(sensorValidator_.getSystemStatus());

    ui_.setMeasurementsAvailable(
        sensorValidator_.getSystemStatus() == SystemStatus::Valid
    );

    if (sensorValidator_.getSystemStatus() == SystemStatus::Valid) {
        excavator_.setAngles(sensorData.angles);
    }

    depthController_.update(dt);

    const float targetDepth = depthController_.getTargetDepth();

    if (sensorValidator_.getSystemStatus() == SystemStatus::Valid) {
        const float currentDepth = excavator_.calculateDepth();
        const float deviation = currentDepth - targetDepth;

        ui_.updateDepth(currentDepth);
        ui_.updateDeviation(deviation);
    }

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