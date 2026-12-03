#ifndef OGRE_PLANE_H
#define OGRE_PLANE_H

#include "OgrePrerequisites.h"
#include "OgreVector3.h"

namespace Ogre {

class Plane
{
public:
	enum Side
	{
		NO_SIDE,
		POSITIVE_SIDE,
		NEGATIVE_SIDE,
		BOTH_SIDE
	};

	Plane()
	{
		normal = Vector3::ZERO;
		d = 0.0f;
	}

	Plane(const Vector3& rkNormal, Real fConstant)
	{
		normal = rkNormal;
		d = -fConstant;
	}

	Plane(Real a, Real b, Real c, Real _d) : normal(a, b, c), d(_d) {}
	Plane(const Vector3& rkNormal, const Vector3& rkPoint) { redefine(rkNormal, rkPoint); }
	Plane(const Vector3& p0, const Vector3& p1, const Vector3& p2) { redefine(p0, p1, p2); }

	void redefine(const Vector3& rkNormal, const Vector3& rkPoint)
	{
		normal = rkNormal;
		d = -rkNormal.dotProduct(rkPoint);
	}

	void redefine(const Vector3& p0, const Vector3& p1, const Vector3& p2)
	{
		normal = (p1 - p0).crossProduct(p2 - p0);
		normal.normalise();
		d = -normal.dotProduct(p0);
	}

	Real getDistance(const Vector3& rkPoint) const { return normal.dotProduct(rkPoint) + d; }

	Side getSide(const Vector3& rkPoint) const
	{
		Real fDistance = getDistance(rkPoint);
		if (fDistance < 0.0) return NEGATIVE_SIDE;
		if (fDistance > 0.0) return POSITIVE_SIDE;
		return NO_SIDE;
	}

	Side getSide(const Vector3& centre, const Vector3& halfSize) const
	{
		Real fDistance = normal.dotProduct(centre) + d;
		Real fmaxAbs = normal.dotProduct(halfSize.clone().abs());
		Real maxDistance = fDistance + fmaxAbs;
		Real minDistance = fDistance - fmaxAbs;
		if (maxDistance < 0.0f) return NEGATIVE_SIDE;
		if (minDistance > 0.0f) return POSITIVE_SIDE;
		return BOTH_SIDE;
	}

	Vector3 normal;
	Real d;
};

} // namespace Ogre

#endif
