#include "ExcavatorRenderer.h"

ExcavatorRenderer::ExcavatorRenderer(const Excavator& excavator) 
	:m_excavator(excavator),
	 m_groundLine(sf::PrimitiveType::Lines, 2)
{
	for (sf::CircleShape& shape : m_joints) {
		shape.setRadius(5.f);
		shape.setFillColor(sf::Color::Red);
		shape.setOrigin(shape.getGlobalBounds().getCenter());
	}

	m_groundLine[0].color = sf::Color::Green;
	m_groundLine[1].color = sf::Color::Green;

}

sf::Vector2f ExcavatorRenderer::toScreenPosition(const Point2D& point)const {

	sf::Vector2f screen;

	screen.x = m_origin.x + point.x * m_scale;
	screen.y = m_origin.y - point.y * m_scale;


	return screen;

}

void ExcavatorRenderer::updateGroundLine(sf::Vector2u windowSize) {

	m_groundLine[0].position = { 0.0f, m_origin.y };
	m_groundLine[1].position = {
		static_cast<float>(windowSize.x),
		m_origin.y
	};
}

void ExcavatorRenderer::draw(sf::RenderWindow& window) {

	const ExcavatorPoints points = m_excavator.calculatePoints(m_excavator.getAngles());

	sf::VertexArray lines(sf::PrimitiveType::Lines, 6);

	lines[0].position = toScreenPosition(points.boomPivot);
	lines[1].position = toScreenPosition(points.armJoint);
	lines[2].position = toScreenPosition(points.armJoint);
	lines[3].position = toScreenPosition(points.bucketPivot);
	lines[4].position = toScreenPosition(points.bucketPivot);
	lines[5].position = toScreenPosition(points.bucketTip);

	//for (sf::Vertex& vertex : lines) {
	//	vertex.color = sf::Color::Blue;
	//}

	for (std::size_t i = 0; i < lines.getVertexCount(); i += 2) {

		sf::Color color;

		switch (i) {
		case 0:
			color = sf::Color::Blue;
			break;

		case 2:
			color = sf::Color::Yellow;
			break;

		case 4:
			color = sf::Color::Red;
			break;
		}

		lines[i].color = color;
		lines[i + 1].color = color;
	}

	m_joints[0].setPosition(toScreenPosition(points.boomPivot));
	m_joints[1].setPosition(toScreenPosition(points.armJoint));
	m_joints[2].setPosition(toScreenPosition(points.bucketPivot));
	m_joints[3].setPosition(toScreenPosition(points.bucketTip));

	window.draw(m_groundLine);
	window.draw(lines);

	for (const sf::CircleShape& joint : m_joints) {
		window.draw(joint);
	}
}