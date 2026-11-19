#include "Excavator.h"
#include <cmath>

Excavator::Excavator(const ExcavatorGeometry& geometry)
	:m_geometry(geometry)
{

}

ExcavatorPoints Excavator::calculatePoints(const ExcavatorAngles& angles) const {

	const float boomAngle = angles.boomAngle;
	const float armAngle = angles.boomAngle + angles.armAngle;
	const float bucketAngle = angles.boomAngle + angles.armAngle + angles.bucketAngle;

	//Point2D tip;

	//tip.x = m_geometry.boomLength * std::cos(boomAngle)
	//	+ m_geometry.armLength * std::cos(armAngle)
	//	+ m_geometry.bucketLength * std::cos(bucketAngle);

	//tip.y = m_geometry.pivotHeight
	//	+ m_geometry.boomLength * std::sin(boomAngle)
	//	+ m_geometry.armLength * std::sin(armAngle)
	//	+ m_geometry.bucketLength * std::sin(bucketAngle);

	ExcavatorPoints points;

	points.boomPivot = { 0.0f, m_geometry.pivotHeight };
	
	points.armJoint.x = points.boomPivot.x + m_geometry.boomLength * std::cos(boomAngle);
	points.armJoint.y = points.boomPivot.y + m_geometry.boomLength * std::sin(boomAngle);
	
	points.bucketPivot.x = points.armJoint.x + m_geometry.armLength * std::cos(armAngle);
	points.bucketPivot.y = points.armJoint.y + m_geometry.armLength * std::sin(armAngle);

	points.bucketTip.x = points.bucketPivot.x + m_geometry.bucketLength * std::cos(bucketAngle);
	points.bucketTip.y = points.bucketPivot.y + m_geometry.bucketLength * std::sin(bucketAngle);

	return points;

}

void Excavator::setAngles(const ExcavatorAngles& angles) {
	m_angles = angles;
}

const ExcavatorAngles& Excavator::getAngles() const
{
	return m_angles;
}