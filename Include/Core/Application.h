#ifndef APPLICATION_H
#define APPLICATION_H

#include <SFML/Graphics.hpp>

#include "Excavator.h"
#include "ExcavatorRenderer.h"
#include "SmartDigUI.h"
#include "TargetDepthController.h"
#include "InputController.h"
#include "CameraController.h"
#include "ExcavatorSimulator.h"

class Application {

	private:

		bool isDraggingBoom_ = false;
		sf::Vector2i lastMousePosition_{};

	private:

		sf::RenderWindow window_;

		ExcavatorGeometry geometry_;
		Excavator excavator_;
		ExcavatorAngles angles_;
		ExcavatorSimulator simulator_;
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
