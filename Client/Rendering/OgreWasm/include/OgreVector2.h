#ifndef OGRE_VECTOR2_H
#define OGRE_VECTOR2_H

#include "OgrePrerequisites.h"

namespace Ogre {

class Vector2
{
public:
	Real x, y;

	inline Vector2() : x(0.0f), y(0.0f) {}
	inline Vector2(Real fX, Real fY) : x(fX), y(fY) {}
	inline explicit Vector2(Real scaler) : x(scaler), y(scaler) {}
	inline explicit Vector2(const Real afCoordinate[2]) : x(afCoordinate[0]), y(afCoordinate[1]) {}
	inline explicit Vector2(int afCoordinate[2]) : x((Real) afCoordinate[0]), y((Real) afCoordinate[1]) {}

	inline Real operator[](const size_t i) const { return *(&x + i); }
	inline Real& operator[](const size_t i) { return *(&x + i); }

	inline bool operator==(const Vector2& rkVector) const { return (x == rkVector.x && y == rkVector.y); }
	inline bool operator!=(const Vector2& rkVector) const { return (x != rkVector.x || y != rkVector.y); }

	inline Vector2& operator=(const Real fScalar) { x = fScalar; y = fScalar; return *this; }
	inline Vector2& operator=(const Vector2& rkVector) { x = rkVector.x; y = rkVector.y; return *this; }

	inline Vector2 operator+(const Vector2& rkVector) const { return Vector2(x + rkVector.x, y + rkVector.y); }
	inline Vector2 operator-(const Vector2& rkVector) const { return Vector2(x - rkVector.x, y - rkVector.y); }
	inline Vector2 operator*(const Real fScalar) const { return Vector2(x * fScalar, y * fScalar); }
	inline Vector2 operator*(const Vector2& rhs) const { return Vector2(x * rhs.x, y * rhs.y); }
	inline Vector2 operator/(const Real fScalar) const
	{
		Real fInv = 1.0f / fScalar;
		return Vector2(x * fInv, y * fInv);
	}
	inline Vector2 operator/(const Vector2& rhs) const { return Vector2(x / rhs.x, y / rhs.y); }
	inline const Vector2& operator+() const { return *this; }
	inline Vector2 operator-() const { return Vector2(-x, -y); }

	inline friend Vector2 operator*(const Real fScalar, const Vector2& rkVector)
	{
		return Vector2(fScalar * rkVector.x, fScalar * rkVector.y);
	}

	inline Vector2& operator+=(const Vector2& rkVector) { x += rkVector.x; y += rkVector.y; return *this; }
	inline Vector2& operator-=(const Vector2& rkVector) { x -= rkVector.x; y -= rkVector.y; return *this; }
	inline Vector2& operator*=(const Real fScalar) { x *= fScalar; y *= fScalar; return *this; }
	inline Vector2& operator/=(const Real fScalar)
	{
		Real fInv = 1.0f / fScalar;
		x *= fInv; y *= fInv;
		return *this;
	}

	inline Real length() const { return sqrt(x * x + y * y); }
	inline Real squaredLength() const { return x * x + y * y; }
	inline Real distance(const Vector2& rhs) const { return (*this - rhs).length(); }
	inline Real squaredDistance(const Vector2& rhs) const { return (*this - rhs).squaredLength(); }
	inline Real dotProduct(const Vector2& vec) const { return x * vec.x + y * vec.y; }
	inline Real normalise()
	{
		Real fLength = sqrt(x * x + y * y);
		if (fLength > 1e-08f) {
			Real fInvLength = 1.0f / fLength;
			x *= fInvLength; y *= fInvLength;
		}
		return fLength;
	}
	inline Vector2 normalisedCopy(void) const
	{
		Vector2 ret = *this;
		ret.normalise();
		return ret;
	}
	inline Vector2 perpendicular(void) const { return Vector2(-y, x); }
	inline Vector2 midPoint(const Vector2& vec) const { return Vector2((x + vec.x) * 0.5f, (y + vec.y) * 0.5f); }
	inline Vector2 makeFloor(const Vector2& cmp)
	{
		if (cmp.x < x) x = cmp.x;
		if (cmp.y < y) y = cmp.y;
		return *this;
	}
	inline Vector2 makeCeil(const Vector2& cmp)
	{
		if (cmp.x > x) x = cmp.x;
		if (cmp.y > y) y = cmp.y;
		return *this;
	}

	static const Vector2 ZERO;
	static const Vector2 UNIT_X;
	static const Vector2 UNIT_Y;
	static const Vector2 NEGATIVE_UNIT_X;
	static const Vector2 NEGATIVE_UNIT_Y;
	static const Vector2 UNIT_SCALE;
};

} // namespace Ogre

#endif
