#ifndef OGRE_VECTOR4_H
#define OGRE_VECTOR4_H

#include "OgrePrerequisites.h"

namespace Ogre {

class Vector4
{
public:
	Real x, y, z, w;

	inline Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
	inline Vector4(Real fX, Real fY, Real fZ, Real fW) : x(fX), y(fY), z(fZ), w(fW) {}
	inline explicit Vector4(Real scaler) : x(scaler), y(scaler), z(scaler), w(scaler) {}
	inline explicit Vector4(const Real afCoordinate[4])
		: x(afCoordinate[0]), y(afCoordinate[1]), z(afCoordinate[2]), w(afCoordinate[3])
	{
	}

	inline Real operator[](const size_t i) const { return *(&x + i); }
	inline Real& operator[](const size_t i) { return *(&x + i); }

	inline bool operator==(const Vector4& rkVector) const
	{
		return (x == rkVector.x && y == rkVector.y && z == rkVector.z && w == rkVector.w);
	}
	inline bool operator!=(const Vector4& rkVector) const
	{
		return (x != rkVector.x || y != rkVector.y || z != rkVector.z || w != rkVector.w);
	}

	inline Vector4& operator=(const Real fScalar) { x = fScalar; y = fScalar; z = fScalar; w = fScalar; return *this; }

	inline Vector4 operator+(const Vector4& rkVector) const
	{
		return Vector4(x + rkVector.x, y + rkVector.y, z + rkVector.z, w + rkVector.w);
	}
	inline Vector4 operator-(const Vector4& rkVector) const
	{
		return Vector4(x - rkVector.x, y - rkVector.y, z - rkVector.z, w - rkVector.w);
	}
	inline Vector4 operator*(const Real fScalar) const { return Vector4(x * fScalar, y * fScalar, z * fScalar, w * fScalar); }
	inline Vector4 operator*(const Vector4& rhs) const
	{
		return Vector4(rhs.x * x, rhs.y * y, rhs.z * z, rhs.w * w);
	}
	inline Vector4 operator/(const Real fScalar) const
	{
		Real fInv = 1.0f / fScalar;
		return Vector4(x * fInv, y * fInv, z * fInv, w * fInv);
	}
	inline friend Vector4 operator*(const Real fScalar, const Vector4& rkVector)
	{
		return Vector4(fScalar * rkVector.x, fScalar * rkVector.y, fScalar * rkVector.z, fScalar * rkVector.w);
	}

	inline Vector4& operator+=(const Vector4& rkVector)
	{
		x += rkVector.x; y += rkVector.y; z += rkVector.z; w += rkVector.w;
		return *this;
	}
	inline Vector4& operator-=(const Vector4& rkVector)
	{
		x -= rkVector.x; y -= rkVector.y; z -= rkVector.z; w -= rkVector.w;
		return *this;
	}
	inline Vector4& operator*=(const Real fScalar) { x *= fScalar; y *= fScalar; z *= fScalar; w *= fScalar; return *this; }

	inline Real dotProduct(const Vector4& vec) const { return x * vec.x + y * vec.y + z * vec.z + w * vec.w; }
	inline Real length() const { return sqrt(x * x + y * y + z * z + w * w); }
	inline Real squaredLength() const { return x * x + y * y + z * z + w * w; }
	inline Real normalise()
	{
		Real fLength = sqrt(x * x + y * y + z * z + w * w);
		if (fLength > 1e-08f) {
			Real fInvLength = 1.0f / fLength;
			x *= fInvLength; y *= fInvLength; z *= fInvLength; w *= fInvLength;
		}
		return fLength;
	}
	inline bool isZeroLength(void) const { return (x * x + y * y + z * z + w * w) < 1e-12f; }
	inline Vector4 makeFloor(const Vector4& cmp)
	{
		if (cmp.x < x) x = cmp.x;
		if (cmp.y < y) y = cmp.y;
		if (cmp.z < z) z = cmp.z;
		if (cmp.w < w) w = cmp.w;
		return *this;
	}
	inline Vector4 makeCeil(const Vector4& cmp)
	{
		if (cmp.x > x) x = cmp.x;
		if (cmp.y > y) y = cmp.y;
		if (cmp.z > z) z = cmp.z;
		if (cmp.w > w) w = cmp.w;
		return *this;
	}

	static const Vector4 ZERO;
};

} // namespace Ogre

#endif
