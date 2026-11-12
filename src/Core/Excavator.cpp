#include "Excavator.h"
#include <cmath>

Excavator::Excavator(const ExcavatorGeometry& geometry)
	:m_geometry(geometry)
{

}

Point2D Excavator::calculateBucketTip(const ExcavatorAngles& angle) const {

	const float boomAngle = angle.boomAngle;
	const float armAngle = angle.boomAngle + angle.armAngle;
	const float bucketAngle = angle.boomAngle + angle.armAngle + angle.bucketAngle;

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