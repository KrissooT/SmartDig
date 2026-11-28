#include "ExcavatorRenderer.h"

ExcavatorRenderer::ExcavatorRenderer(const Excavator& excavator) 
	:m_excavator(excavator)
{
	 //m_excavator.calculatePoints(excavator.getAngles());
}

sf::Vector2f ExcavatorRenderer::toScreenPosition(const Point2D& point)const {

	sf::Vector2f screen;

	screen.x = m_origin.x + point.x * m_scale;
	screen.y = m_origin.y - point.y * m_scale;


	return screen;

}

void ExcavatorRenderer::draw(sf::RenderWindow& window) {

	ExcavatorPoints points = m_excavator.calculatePoints(m_excavator.getAngles());

	sf::VertexArray Lines(sf::PrimitiveType::Lines, 2);

	Lines[0].position = toScreenPosition(points.boomPivot);
	Lines[1].position = toScreenPosition(points.armJoint);

	Lines[0].color = sf::Color::Blue;
	Lines[1].color = sf::Color::Blue;

	window.draw(Lines);
}