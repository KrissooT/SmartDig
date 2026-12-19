#ifndef APPLICATION_H
#define APPLICATION_H

#include <SFML/Graphics.hpp>

#include "Excavator.h"
#include "ExcavatorRenderer.h"
#include "SmartDigUI.h"
#include "TargetDepthController.h"
#include "InputController.h"
#include "CameraController.h"
#include "SimulatedDataSource.h"
#include "SensorDataValidator.h"
#include "SensorValidationConfig.h"

class Application {

	private:

		sf::RenderWindow window_;

		ExcavatorGeometry geometry_;
		Excavator excavator_;
		SimulatedDataSource dataSource_;
		SensorValidationConfig sensorValidationConfig_;
		SensorDataValidator sensorValidator_;
		ExcavatorRenderer renderer_;
		SmartDigUI ui_;
		TargetDepthController depthController_{ 800.0f };
		InputController inputController_;
		CameraController camera_;

	public:

		Application();

		bool IsRunning()const;

		void ProcessEvents();
		void Update(float dt);
		void Render();

};

#endif // !APPLICATION_H
