#ifndef EXCAVATOR_RENDERER_H
#define EXCAVATOR_RENDERER_H

#include <SFML/Graphics.hpp>
#include <array>
#include "Excavator.h"

class ExcavatorRenderer {

	public:
		explicit ExcavatorRenderer(const Excavator& excavator);

		void updateGroundLine(sf::Vector2u windowSize);

		void updateTargetLine(sf::Vector2u windowSize, float depth);
		
		float getTargetLineY() const;
		
		void draw(sf::RenderWindow& window);

	private:
		const Excavator& m_excavator;

		float m_scale = 0.15f;
		sf::Vector2f m_origin = { 250.0f, 350.0f };

		sf::VertexArray m_groundLine;
		sf::VertexArray m_targetLine;

		std::array<sf::CircleShape, 4> m_joints;

		sf::Vector2f toScreenPosition(const Point2D& point)const;

};

#endif // !EXCAVATOR_RENDERER_H
