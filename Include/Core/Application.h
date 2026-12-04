#ifndef APPLICATION_H
#define APPLICATION_H

#include <SFML/Graphics.hpp>

#include "Excavator.h"
#include "ExcavatorRenderer.h"
#include "SmartDigUI.h"
#include "DepthInputState.h"

class Application {

	private:

		bool isDraggingBoom_ = false;
		sf::Vector2i lastMousePosition_{};

	private:

		sf::RenderWindow window_;

		ExcavatorGeometry geometry_;
		Excavator excavator_;
		ExcavatorAngles angles_;
		ExcavatorRenderer renderer_;
		SmartDigUI ui_;
		DepthInputState increaseDepthInput_;
		DepthInputState decreaseDepthInput_;

		float targetDepth_ = 800.0f; //testing

	public:

		Application();

		bool IsRunning()const;

		void ProcessEvents();
		void Update(float dt);
		void Render();

};

#endif // !APPLICATION_H
