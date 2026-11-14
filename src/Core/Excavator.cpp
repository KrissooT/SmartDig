#include "Excavator.h"
#include <cmath>

Excavator::Excavator(const ExcavatorGeometry& geometry)
	:m_geometry(geometry)
{

}

Point2D Excavator::calculateBucketTip(const ExcavatorAngles& angles) const {

	const float boomAngle = angles.boomAngle;
	const float armAngle = angles.boomAngle + angles.armAngle;
	const float bucketAngle = angles.boomAngle + angles.armAngle + angles.bucketAngle;

	Point2D tip;

	tip.x = m_geometry.boomLength * std::cos(boomAngle)
		+ m_geometry.armLength * std::cos(armAngle)
		+ m_geometry.bucketLength * std::cos(bucketAngle);

	tip.y = m_geometry.pivotHeight
		+ m_geometry.boomLength * std::sin(boomAngle)
		+ m_geometry.armLength * std::sin(armAngle)
		+ m_geometry.bucketLength * std::sin(bucketAngle);

	return tip;

}

void Excavator::setAngles(const ExcavatorAngles& angles) {
	m_angles = angles;
}

const ExcavatorAngles& Excavator::getAngles() const
{
	return m_angles;
}