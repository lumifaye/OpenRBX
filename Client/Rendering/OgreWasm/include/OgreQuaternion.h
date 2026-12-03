#ifndef OGRE_QUATERNION_H
#define OGRE_QUATERNION_H

#include "OgrePrerequisites.h"
#include "OgreVector3.h"

namespace Ogre {

class Matrix3;
class Matrix4;

/** rotation as w, x, y, z, the order the client passes when it builds one
    with (1, 0, 0, 0) for identity */
class Quaternion
{
public:
	Real w, x, y, z;

	inline Quaternion() : w(1.0f), x(0.0f), y(0.0f), z(0.0f) {}
	inline Quaternion(Real fW, Real fX, Real fY, Real fZ) : w(fW), x(fX), y(fY), z(fZ) {}
	inline Quaternion(const Quaternion& rkQ) : w(rkQ.w), x(rkQ.x), y(rkQ.y), z(rkQ.z) {}
	inline explicit Quaternion(const Real afCoordinate[4])
		: w(afCoordinate[0]), x(afCoordinate[1]), y(afCoordinate[2]), z(afCoordinate[3])
	{
	}

	Real operator[](const size_t i) const { return *(&w + i); }
	Real& operator[](const size_t i) { return *(&w + i); }

	inline void FromRotationMatrix(const Matrix3& kRot);
	inline void ToRotationMatrix(Matrix3& kRot) const;
	inline Quaternion& operator=(const Quaternion& rkQ) { w = rkQ.w; x = rkQ.x; y = rkQ.y; z = rkQ.z; return *this; }

	inline bool operator==(const Quaternion& rhs) const
	{
		return (rhs.x == x) && (rhs.y == y) && (rhs.z == z) && (rhs.w == w);
	}
	inline bool operator!=(const Quaternion& rhs) const
	{
		return (rhs.x != x) || (rhs.y != y) || (rhs.z != z) || (rhs.w != w);
	}

	inline Quaternion operator+(const Quaternion& rkQ) const { return Quaternion(w + rkQ.w, x + rkQ.x, y + rkQ.y, z + rkQ.z); }
	inline Quaternion operator-(const Quaternion& rkQ) const { return Quaternion(w - rkQ.w, x - rkQ.x, y - rkQ.y, z - rkQ.z); }
	inline Quaternion operator*(const Quaternion& rkQ) const
	{
		return Quaternion(
			w * rkQ.w - x * rkQ.x - y * rkQ.y - z * rkQ.z,
			w * rkQ.x + x * rkQ.w + y * rkQ.z - z * rkQ.y,
			w * rkQ.y + y * rkQ.w + z * rkQ.x - x * rkQ.z,
			w * rkQ.z + z * rkQ.w + x * rkQ.y - y * rkQ.x
		);
	}
	inline Quaternion operator*(Real fScalar) const { return Quaternion(fScalar * w, fScalar * x, fScalar * y, fScalar * z); }
	inline friend Quaternion operator*(Real fScalar, const Quaternion& rkQ)
	{
		return Quaternion(fScalar * rkQ.w, fScalar * rkQ.x, fScalar * rkQ.y, fScalar * rkQ.z);
	}
	inline Quaternion operator-() const { return Quaternion(-w, -x, -y, -z); }
	inline Quaternion& operator=(Real fScalar) { w = fScalar; x = fScalar; y = fScalar; z = fScalar; return *this; }
	inline Quaternion& operator+=(const Quaternion& rkQ) { w += rkQ.w; x += rkQ.x; y += rkQ.y; z += rkQ.z; return *this; }
	inline Quaternion& operator-=(const Quaternion& rkQ) { w -= rkQ.w; x -= rkQ.x; y -= rkQ.y; z -= rkQ.z; return *this; }
	inline Quaternion& operator*=(Real fScalar) { w *= fScalar; x *= fScalar; y *= fScalar; z *= fScalar; return *this; }

	inline Real Dot(const Quaternion& rkQ) const { return w * rkQ.w + x * rkQ.x + y * rkQ.y + z * rkQ.z; }
	inline Real Norm() const { return w * w + x * x + y * y + z * z; }
	inline Real normalise(void)
	{
		Real fNorm = w * w + x * x + y * y + z * z;
		if (fNorm > 0.0f) {
			Real fInvNorm = 1.0f / sqrt(fNorm);
			w *= fInvNorm; x *= fInvNorm; y *= fInvNorm; z *= fInvNorm;
		}
		return fNorm;
	}
	inline Quaternion Inverse() const
	{
		Real fNorm = w * w + x * x + y * y + z * z;
		if (fNorm > 0.0f) {
			Real fInvNorm = 1.0f / fNorm;
			return Quaternion(w * fInvNorm, -x * fInvNorm, -y * fInvNorm, -z * fInvNorm);
		}
		return ZERO;
	}
	inline bool isZeroLength(void) const { return (w * w + x * x + y * y + z * z) < 1e-12f; }

	inline Vector3 xAxis(void) const
	{
		Real fTx = 2.0f * x;
		Real fTy = 2.0f * y;
		Real fTz = 2.0f * z;
		Real fTwy = fTy * w;
		Real fTwz = fTz * w;
		Real fTxy = fTy * x;
		Real fTxz = fTz * x;
		Real fTyy = fTy * y;
		Real fTzz = fTz * z;
		return Vector3(1.0f - (fTyy + fTzz), fTxy + fTwz, fTxz - fTwy);
	}

	inline Vector3 yAxis(void) const
	{
		Real fTx = 2.0f * x;
		Real fTy = 2.0f * y;
		Real fTz = 2.0f * z;
		Real fTwx = fTx * w;
		Real fTwz = fTz * w;
		Real fTxx = fTx * x;
		Real fTxy = fTy * x;
		Real fTyz = fTz * y;
		Real fTzz = fTz * z;
		return Vector3(fTxy - fTwz, 1.0f - (fTxx + fTzz), fTyz + fTwx);
	}

	inline Vector3 zAxis(void) const
	{
		Real fTx = 2.0f * x;
		Real fTy = 2.0f * y;
		Real fTz = 2.0f * z;
		Real fTwx = fTx * w;
		Real fTwy = fTy * w;
		Real fTxx = fTx * x;
		Real fTxz = fTz * x;
		Real fTyy = fTy * y;
		Real fTyz = fTz * y;
		return Vector3(fTxz + fTwy, fTyz - fTwx, 1.0f - (fTxx + fTyy));
	}

	static const Quaternion ZERO;
	static const Quaternion IDENTITY;
};

} // namespace Ogre

#include "OgreMatrix3.h"

namespace Ogre {

inline void Quaternion::FromRotationMatrix(const Matrix3& kRot)
{
	Real fTrace = kRot[0][0] + kRot[1][1] + kRot[2][2];
	Real fRoot;

	if (fTrace > 0.0f) {
		fRoot = sqrt(fTrace + 1.0f);
		w = 0.5f * fRoot;
		fRoot = 0.5f / fRoot;
		x = (kRot[2][1] - kRot[1][2]) * fRoot;
		y = (kRot[0][2] - kRot[2][0]) * fRoot;
		z = (kRot[1][0] - kRot[0][1]) * fRoot;
	}
	else {
		static size_t s_iNext[3] = { 1, 2, 0 };
		size_t i = 0;
		if (kRot[1][1] > kRot[0][0]) {
			i = 1;
		}
		if (kRot[2][2] > kRot[i][i]) {
			i = 2;
		}
		size_t j = s_iNext[i];
		size_t k = s_iNext[j];

		fRoot = sqrt(kRot[i][i] - kRot[j][j] - kRot[k][k] + 1.0f);
		Real* apkQuat[3] = { &x, &y, &z };
		*apkQuat[i] = 0.5f * fRoot;
		fRoot = 0.5f / fRoot;
		w = (kRot[k][j] - kRot[j][k]) * fRoot;
		*apkQuat[j] = (kRot[j][i] + kRot[i][j]) * fRoot;
		*apkQuat[k] = (kRot[k][i] + kRot[i][k]) * fRoot;
	}
}

inline void Quaternion::ToRotationMatrix(Matrix3& kRot) const
{
	Real fTx = x + x;
	Real fTy = y + y;
	Real fTz = z + z;
	Real fTwx = fTx * w;
	Real fTwy = fTy * w;
	Real fTwz = fTz * w;
	Real fTxx = fTx * x;
	Real fTxy = fTy * x;
	Real fTxz = fTz * x;
	Real fTyy = fTy * y;
	Real fTyz = fTz * y;
	Real fTzz = fTz * z;

	kRot[0][0] = 1.0f - (fTyy + fTzz);
	kRot[0][1] = fTxy - fTwz;
	kRot[0][2] = fTxz + fTwy;
	kRot[1][0] = fTxy + fTwz;
	kRot[1][1] = 1.0f - (fTxx + fTzz);
	kRot[1][2] = fTyz - fTwx;
	kRot[2][0] = fTxz - fTwy;
	kRot[2][1] = fTyz + fTwx;
	kRot[2][2] = 1.0f - (fTxx + fTyy);
}

} // namespace Ogre

#endif
