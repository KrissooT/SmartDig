#ifndef EXCAVATOR_H
#define EXCAVATOR_H

struct ExcavatorGeometry {

	float boomLength;
	float armLength;
	float bucketLength;
	float pivotHeight;

};

struct ExcavatorAngles {

	float boomAngle;
	float armAngle;
	float bucketAngle;

};

struct Point2D {

	float x;
	float y;

};

class Excavator {

	public:
		
		explicit Excavator(const ExcavatorGeometry& geometry);

		Point2D calculateBucketTip(const ExcavatorAngles& angle) const;

		
	private:

		ExcavatorGeometry m_geometry;

};

#endif // !EXCAVATOR_H
	