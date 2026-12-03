#ifndef OGRE_MATRIX4_H
#define OGRE_MATRIX4_H

#include "OgrePrerequisites.h"
#include "OgreVector3.h"
#include "OgreVector4.h"
#include "OgreMatrix3.h"

namespace Ogre {

class Quaternion;

/** row-major 4x4, transformed as row vectors * matrix */
class Matrix4
{
public:
	Real m[4][4];

	Matrix4() { memset(m, 0, sizeof(m)); }
	Matrix4(
		Real m00, Real m01, Real m02, Real m03,
		Real m10, Real m11, Real m12, Real m13,
		Real m20, Real m21, Real m22, Real m23,
		Real m30, Real m31, Real m32, Real m33
	)
	{
		m[0][0] = m00; m[0][1] = m01; m[0][2] = m02; m[0][3] = m03;
		m[1][0] = m10; m[1][1] = m11; m[1][2] = m12; m[1][3] = m13;
		m[2][0] = m20; m[2][1] = m21; m[2][2] = m22; m[2][3] = m23;
		m[3][0] = m30; m[3][1] = m31; m[3][2] = m32; m[3][3] = m33;
	}
	inline explicit Matrix4(const Real arr[4][4]) { memcpy(m, arr, 16 * sizeof(Real)); }
	Matrix4(const Matrix3& m3) { operator=(m3); }
	Matrix4(const Quaternion& rot) { operator=(rot); }

	Real* operator[](size_t irow) { return m[irow]; }
	const Real* operator[](size_t irow) const { return m[irow]; }

	Matrix4& operator=(const Matrix3& mat3)
	{
		m[0][0] = mat3.m[0][0]; m[0][1] = mat3.m[0][1]; m[0][2] = mat3.m[0][2]; m[0][3] = 0.0f;
		m[1][0] = mat3.m[1][0]; m[1][1] = mat3.m[1][1]; m[1][2] = mat3.m[1][2]; m[1][3] = 0.0f;
		m[2][0] = mat3.m[2][0]; m[2][1] = mat3.m[2][1]; m[2][2] = mat3.m[2][2]; m[2][3] = 0.0f;
		m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
		return *this;
	}

	Matrix4& operator=(const Quaternion& rot);

	Matrix4 concatenate(const Matrix4& m2) const
	{
		Matrix4 r;
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 4; j++) {
				r.m[i][j] = m[i][0] * m2.m[0][j] + m[i][1] * m2.m[1][j] + m[i][2] * m2.m[2][j] + m[i][3] * m2.m[3][j];
			}
		}
		return r;
	}

	Matrix4 operator*(const Matrix4& m2) const { return concatenate(m2); }

	Vector3 operator*(const Vector3& rkVector) const
	{
		Real fInvW = 1.0f / (m[3][0] * rkVector.x + m[3][1] * rkVector.y + m[3][2] * rkVector.z + m[3][3]);
		return Vector3(
			(m[0][0] * rkVector.x + m[0][1] * rkVector.y + m[0][2] * rkVector.z + m[0][3]) * fInvW,
			(m[1][0] * rkVector.x + m[1][1] * rkVector.y + m[1][2] * rkVector.z + m[1][3]) * fInvW,
			(m[2][0] * rkVector.x + m[2][1] * rkVector.y + m[2][2] * rkVector.z + m[2][3]) * fInvW
		);
	}

	Vector4 operator*(const Vector4& rkVector) const
	{
		return Vector4(
			m[0][0] * rkVector.x + m[0][1] * rkVector.y + m[0][2] * rkVector.z + m[0][3] * rkVector.w,
			m[1][0] * rkVector.x + m[1][1] * rkVector.y + m[1][2] * rkVector.z + m[1][3] * rkVector.w,
			m[2][0] * rkVector.x + m[2][1] * rkVector.y + m[2][2] * rkVector.z + m[2][3] * rkVector.w,
			m[3][0] * rkVector.x + m[3][1] * rkVector.y + m[3][2] * rkVector.z + m[3][3] * rkVector.w
		);
	}

	Vector3 transformAffine(const Vector3& v) const
	{
		return Vector3(
			m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3],
			m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3],
			m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3]
		);
	}

	Vector4 transformAffine(const Vector4& v) const
	{
		return Vector4(
			m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3],
			m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3],
			m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3],
			v.w
		);
	}

	Matrix4 transpose(void) const
	{
		Matrix4 r;
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 4; j++) {
				r.m[i][j] = m[j][i];
			}
		}
		return r;
	}

	Matrix3 extract3x3Matrix(void) const
	{
		Matrix3 r;
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				r.m[i][j] = m[i][j];
			}
		}
		return r;
	}

	Real determinant(void) const;
	Matrix4 inverse(void) const;
	Matrix4 inverseAffine(void) const;
	Quaternion extractQuaternion(void) const;
	Vector3 getTrans() const { return Vector3(m[0][3], m[1][3], m[2][3]); }
	void setTrans(const Vector3& v)
	{
		m[0][3] = v.x;
		m[1][3] = v.y;
		m[2][3] = v.z;
	}

	Vector3 getColumn(size_t iCol) const { return Vector3(m[0][iCol], m[1][iCol], m[2][iCol]); }
	void setColumn(size_t iCol, const Vector3& vec)
	{
		m[0][iCol] = vec.x;
		m[1][iCol] = vec.y;
		m[2][iCol] = vec.z;
	}

	void makeTransform(const Vector3& position, const Vector3& scale, const Quaternion& orientation);

	void decomposition(Vector3& position, Vector3& scale, Quaternion& orientation) const;

	static const Matrix4 ZERO;
	static const Matrix4 IDENTITY;
};

} // namespace Ogre

#endif
