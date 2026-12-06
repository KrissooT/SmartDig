#include "ExcavatorRenderer.h"

ExcavatorRenderer::ExcavatorRenderer(const Excavator& excavator) 
	:m_excavator(excavator),
	 m_groundLine(sf::PrimitiveType::Lines, 2),
	 m_targetLine(sf::PrimitiveType::Lines, 2)
{
	for (sf::CircleShape& shape : m_joints) {
		shape.setRadius(5.f);
		shape.setFillColor(sf::Color::Red);
		shape.setOrigin(shape.getGlobalBounds().getCenter());
	}

	//Ground Line
	m_groundLine[0].color = sf::Color(255, 103, 0);
	m_groundLine[1].color = sf::Color(255, 103, 0);

	//Target Line
	m_targetLine[0].color = sf::Color::Green;
	m_targetLine[1].color = sf::Color::Green;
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

void ExcavatorRenderer::updateTargetLine(sf::Vector2u windowSize, float depth) {

	Point2D targetPoint{ 0.0f, -depth };

	sf::Vector2f screenPosition = toScreenPosition(targetPoint);

	m_targetLine[0].position = { 0.0f, screenPosition.y };

	m_targetLine[1].position = {
		static_cast<float>(windowSize.x),
		screenPosition.y
	};
}

float ExcavatorRenderer::getTargetLineY()const {
	return m_targetLine[0].position.y;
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
	window.draw(m_targetLine);
	window.draw(lines);

	for (const sf::CircleShape& joint : m_joints) {
		window.draw(joint);
	}
}