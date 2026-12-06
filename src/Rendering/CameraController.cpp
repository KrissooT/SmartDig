#include "CameraController.h"

CameraController::CameraController(sf::Vector2u windowSize) 
	: m_windowSize(windowSize)
{

	m_view.setSize({
		static_cast<float>(windowSize.x),
		static_cast<float>(windowSize.y)
		});

	m_view.setCenter({
	static_cast<float>(windowSize.x) / 2.0f,
	static_cast<float>(windowSize.y) / 2.0f
		});

    m_initialCenter = m_view.getCenter();
}

void CameraController::update(float targetWorldY, float dt) {

    sf::Vector2f center = m_view.getCenter();

    const float targetScreenY = targetWorldY - center.y + m_windowSize.y / 2.0f;

    const float upperLimit = m_windowSize.y * 0.15f;
    const float lowerLimit = m_windowSize.y * 0.85f;

    constexpr float speed = 3.0f;

    float difference = 0.0f;

    if (targetScreenY > lowerLimit) {
        difference = targetScreenY - lowerLimit;
    }
    else if (targetScreenY < upperLimit) {
        difference = targetScreenY - upperLimit;
    }
    else {
        difference = m_initialCenter.y - center.y;
    }

    center.y += difference * speed * dt;

    m_view.setCenter(center);
}

void CameraController::onResize(sf::Vector2u newSize) {

    m_windowSize = newSize;

    m_view.setSize({
        static_cast<float>(newSize.x),
        static_cast<float>(newSize.y)
        });
    
    m_view.setCenter({
        static_cast<float>(newSize.x) / 2.0f,
        static_cast<float>(newSize.y) / 2.0f
        });

    m_initialCenter = m_view.getCenter();
}

const sf::View& CameraController::getView() const {
	return m_view;
}