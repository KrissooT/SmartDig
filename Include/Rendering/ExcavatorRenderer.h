#ifndef EXCAVATOR_RENDERER_H
#define EXCAVATOR_RENDERER_H

#include <SFML/Graphics.hpp>
#include "Excavator.h"

class ExcavatorRenderer {

	public:
		explicit ExcavatorRenderer(const Excavator& excavator);

		void draw(sf::RenderWindow& window);

	private:
		const Excavator& m_excavator;

		float m_scale = 0.15f;
		sf::Vector2f m_origin = { 250.0f, 550.0f };

		sf::Vector2f toScreenPosition(const Point2D& point)const;

};

#endif // !EXCAVATOR_RENDERER_H
