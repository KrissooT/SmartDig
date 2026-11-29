#ifndef EXCAVATOR_H
#define EXCAVATOR_H

struct ExcavatorGeometry {

	float boomLength;
	float armLength;
	float bucketLength;
	float pivotHeight;

};

struct Point2D {

	float x;
	float y;

};

struct ExcavatorPoints {
	Point2D boomPivot;
	Point2D armJoint;
	Point2D bucketPivot;
	Point2D bucketTip;
};

struct ExcavatorAngles {

	float boomAngle;
	float armAngle;
	float bucketAngle;

};


class Excavator {

	public:
		
		explicit Excavator(const ExcavatorGeometry& geometry);

		void setAngles(const ExcavatorAngles& angles);
		const ExcavatorAngles& getAngles() const;

		ExcavatorPoints calculatePoints(const ExcavatorAngles& angles) const;

		float calculateDepth()const;
		
	private:

		ExcavatorGeometry m_geometry;
		ExcavatorAngles m_angles{};
};

#endif // !EXCAVATOR_H
	