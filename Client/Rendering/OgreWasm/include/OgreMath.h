#ifndef OGRE_MATH_H
#define OGRE_MATH_H

#include "OgrePrerequisites.h"
#include "OgrePlane.h"
#include "OgreVector3.h"

namespace Ogre {

class Math
{
public:
	static const Real POS_INFINITY;
	static const Real NEG_INFINITY;
	static const Real PI;
	static const Real TWO_PI;
	static const Real HALF_PI;
	static const Real fDeg2Rad;
	static const Real fRad2Deg;

	static inline Real Abs(Real fValue) { return fabs(fValue); }
	static inline Real Sign(Real fValue) { return fValue > 0.0f ? 1.0f : (fValue < 0.0f ? -1.0f : 0.0f); }
	static inline Real Sqr(Real fValue) { return fValue * fValue; }
	static inline Real Sqrt(Real fValue) { return sqrt(fValue); }
	static inline Real Sin(Real fValue) { return sin(fValue); }
	static inline Real Cos(Real fValue) { return cos(fValue); }
	static inline Real Tan(Real fValue) { return tan(fValue); }
	static inline Real ASin(Real fValue) { return asin(fValue); }
	static inline Real ACos(Real fValue) { return acos(fValue); }
	static inline Real ATan(Real fValue) { return atan(fValue); }
	static inline Real ATan2(Real fY, Real fX) { return atan2(fY, fX); }
	static inline Real Ceil(Real fValue) { return ceil(fValue); }
	static inline Real Floor(Real fValue) { return floor(fValue); }
	static inline Real Exp(Real fValue) { return exp(fValue); }
	static inline Real Log(Real fValue) { return log(fValue); }
	static inline Real Pow(Real fBase, Real fExponent) { return pow(fBase, fExponent); }
	static inline Real UnitRandom() { return rand() / (Real) RAND_MAX; }
	static inline Real RangeRandom(Real fLow, Real fHigh) { return (fHigh - fLow) * UnitRandom() + fLow; }
	static inline Real DegreesToRadians(Real degrees) { return degrees * fDeg2Rad; }
	static inline Real RadiansToDegrees(Real radians) { return radians * fRad2Deg; }
};

/** intersects a ray against the six clipping planes of a camera */
struct PlaneBoundedVolume
{
	PlaneList planes;
	Plane::Side outside;

	PlaneBoundedVolume() : outside(Plane::POSITIVE_SIDE) {}
};

typedef std::vector<PlaneBoundedVolume> PlaneBoundedVolumeList;

} // namespace Ogre

#endif
