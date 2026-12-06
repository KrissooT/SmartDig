#ifndef CAMERA_CONTROLLER_H
#define CAMERA_CONTROLLER_H

#include <SFML/Graphics.hpp>

class CameraController {

	private:
		sf::View m_view;

		sf::Vector2u m_windowSize;

		sf::Vector2f m_initialCenter;

	public:
		explicit CameraController(sf::Vector2u windowSize);

		void update(float targetWorldY, float dt);

		void onResize(sf::Vector2u newSize);

		const sf::View& getView() const;
};

#endif // !CAMERA_CONTROLLER_H
