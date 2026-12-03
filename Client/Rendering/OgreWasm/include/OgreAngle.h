#ifndef OGRE_ANGLE_H
#define OGRE_ANGLE_H

#include "OgrePrerequisites.h"

namespace Ogre {

/** enough of ogre's angle pair for the client's camera calls */
class Radian
{
public:
	explicit Radian(Real r = 0.0f) : mRad(r) {}
	Radian(const Degree& d);
	Radian& operator=(const Degree& d);
	inline Real valueRadians() const { return mRad; }
	inline Real valueDegrees() const { return mRad * (180.0f / 3.14159265358979323846f); }
	inline Radian operator+(const Radian& r) const { return Radian(mRad + r.mRad); }
	inline Radian operator-(const Radian& r) const { return Radian(mRad - r.mRad); }
	inline Radian operator*(Real f) const { return Radian(mRad * f); }
	inline Radian operator/(Real f) const { return Radian(mRad / f); }

private:
	Real mRad;
};

class Degree
{
public:
	explicit Degree(Real d = 0.0f) : mDeg(d) {}
	Degree(const Radian& r) : mDeg(r.valueRadians() * (180.0f / 3.14159265358979323846f)) {}
	Degree& operator=(const Radian& r)
	{
		mDeg = r.valueRadians() * (180.0f / 3.14159265358979323846f);
		return *this;
	}
	inline Real valueDegrees() const { return mDeg; }
	inline Real valueRadians() const { return mDeg * (3.14159265358979323846f / 180.0f); }

private:
	Real mDeg;
};

inline Radian::Radian(const Degree& d) : mRad(d.valueRadians()) {}

inline Radian& Radian::operator=(const Degree& d)
{
	mRad = d.valueRadians();
	return *this;
}

} // namespace Ogre

#endif
