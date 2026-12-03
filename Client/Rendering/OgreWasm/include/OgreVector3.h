#ifndef OGRE_VECTOR3_H
#define OGRE_VECTOR3_H

#include "OgrePrerequisites.h"
#include "OgreVector2.h"

namespace Ogre {

class Vector3
{
public:
	Real x, y, z;

	inline Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
	inline Vector3(Real fX, Real fY, Real fZ) : x(fX), y(fY), z(fZ) {}
	inline explicit Vector3(Real afCoordinate[3]) : x(afCoordinate[0]), y(afCoordinate[1]), z(afCoordinate[2]) {}
	inline explicit Vector3(int afCoordinate[3])
		: x((Real) afCoordinate[0]), y((Real) afCoordinate[1]), z((Real) afCoordinate[2])
	{
	}
	inline explicit Vector3(const Real* const afCoordinate)
		: x(afCoordinate[0]), y(afCoordinate[1]), z(afCoordinate[2])
	{
	}
	inline explicit Vector3(Real scaler) : x(scaler), y(scaler), z(scaler) {}

	inline Real operator[](const size_t i) const { return *(&x + i); }
	inline Real& operator[](const size_t i) { return *(&x + i); }

	inline bool operator==(const Vector3& rkVector) const
	{
		return (x == rkVector.x && y == rkVector.y && z == rkVector.z);
	}

	inline bool operator!=(const Vector3& rkVector) const
	{
		return (x != rkVector.x || y != rkVector.y || z != rkVector.z);
	}

	inline Vector3& operator=(const Real fScalar) { x = fScalar; y = fScalar; z = fScalar; return *this; }
	inline Vector3& operator=(const Vector3& rkVector) { x = rkVector.x; y = rkVector.y; z = rkVector.z; return *this; }

	inline Vector3 operator+(const Vector3& rkVector) const { return Vector3(x + rkVector.x, y + rkVector.y, z + rkVector.z); }
	inline Vector3 operator-(const Vector3& rkVector) const { return Vector3(x - rkVector.x, y - rkVector.y, z - rkVector.z); }
	inline Vector3 operator*(const Real fScalar) const { return Vector3(x * fScalar, y * fScalar, z * fScalar); }
	inline Vector3 operator*(const Vector3& rhs) const { return Vector3(x * rhs.x, y * rhs.y, z * rhs.z); }
	inline Vector3 operator/(const Real fScalar) const
	{
		Real fInv = 1.0f / fScalar;
		return Vector3(x * fInv, y * fInv, z * fInv);
	}
	inline Vector3 operator/(const Vector3& rhs) const { return Vector3(x / rhs.x, y / rhs.y, z / rhs.z); }
	inline const Vector3& operator+() const { return *this; }
	inline Vector3 operator-() const { return Vector3(-x, -y, -z); }

	inline friend Vector3 operator*(const Real fScalar, const Vector3& rkVector)
	{
		return Vector3(fScalar * rkVector.x, fScalar * rkVector.y, fScalar * rkVector.z);
	}

	inline Vector3& operator+=(const Vector3& rkVector) { x += rkVector.x; y += rkVector.y; z += rkVector.z; return *this; }
	inline Vector3& operator-=(const Vector3& rkVector) { x -= rkVector.x; y -= rkVector.y; z -= rkVector.z; return *this; }
	inline Vector3& operator*=(const Real fScalar) { x *= fScalar; y *= fScalar; z *= fScalar; return *this; }
	inline Vector3& operator/=(const Real fScalar)
	{
		Real fInv = 1.0f / fScalar;
		x *= fInv; y *= fInv; z *= fInv;
		return *this;
	}

	inline Real length() const { return sqrt(x * x + y * y + z * z); }
	inline Real squaredLength() const { return x * x + y * y + z * z; }
	inline Real distance(const Vector3& rhs) const { return (*this - rhs).length(); }
	inline Real squaredDistance(const Vector3& rhs) const { return (*this - rhs).squaredLength(); }
	inline Real dotProduct(const Vector3& vec) const { return x * vec.x + y * vec.y + z * vec.z; }
	inline Real absDotProduct(const Vector3& vec) const { return fabs(x * vec.x) + fabs(y * vec.y) + fabs(z * vec.z); }
	inline Real normalise()
	{
		Real fLength = sqrt(x * x + y * y + z * z);
		if (fLength > 1e-08f) {
			Real fInvLength = 1.0f / fLength;
			x *= fInvLength; y *= fInvLength; z *= fInvLength;
		}
		return fLength;
	}
	inline Vector3 normalisedCopy(void) const
	{
		Vector3 ret = *this;
		ret.normalise();
		return ret;
	}
	inline bool isZeroLength(void) const
	{
		Real sqlen = (x * x) + (y * y) + (z * z);
		return (sqlen < (1e-06f * 1e-06f));
	}
	inline Vector3 reflect(const Vector3& normal) const { return Vector3(*this - (2 * this->dotProduct(normal) * normal)); }
	inline Vector3 crossProduct(const Vector3& rkVector) const
	{
		return Vector3(y * rkVector.z - z * rkVector.y, z * rkVector.x - x * rkVector.z, x * rkVector.y - y * rkVector.x);
	}
	inline Vector3 midPoint(const Vector3& vec) const { return Vector3((x + vec.x) * 0.5f, (y + vec.y) * 0.5f, (z + vec.z) * 0.5f); }
	inline bool operator<(const Vector3& rhs) const
	{
		if (x != rhs.x) return x < rhs.x;
		if (y != rhs.y) return y < rhs.y;
		return z < rhs.z;
	}
	inline Vector3 perpendicular(void) const
	{
		static const Real fSquareZero = 1e-06f * 1e-06f;
		Vector3 perp = this->crossProduct(Vector3::UNIT_X);
		if (perp.squaredLength() < fSquareZero) {
			perp = this->crossProduct(Vector3::UNIT_Y);
		}
		perp.normalise();
		return perp;
	}
	inline Vector3 abs(void) const { return Vector3(fabs(x), fabs(y), fabs(z)); }
	inline Vector3 clone(void) const { return Vector3(x, y, z); }
	inline Real getMaxComponent() const { return std::max(std::max(x, y), z); }
	inline Real getMinComponent() const { return std::min(std::min(x, y), z); }

	inline Vector3 makeFloor(const Vector3& cmp)
	{
		if (cmp.x < x) x = cmp.x;
		if (cmp.y < y) y = cmp.y;
		if (cmp.z < z) z = cmp.z;
		return *this;
	}

	inline Vector3 makeCeil(const Vector3& cmp)
	{
		if (cmp.x > x) x = cmp.x;
		if (cmp.y > y) y = cmp.y;
		if (cmp.z > z) z = cmp.z;
		return *this;
	}

	static const Vector3 ZERO;
	static const Vector3 UNIT_X;
	static const Vector3 UNIT_Y;
	static const Vector3 UNIT_Z;
	static const Vector3 NEGATIVE_UNIT_X;
	static const Vector3 NEGATIVE_UNIT_Y;
	static const Vector3 NEGATIVE_UNIT_Z;
	static const Vector3 UNIT_SCALE;
};

} // namespace Ogre

#endif
