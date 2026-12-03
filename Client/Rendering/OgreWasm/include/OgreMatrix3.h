#ifndef OGRE_MATRIX3_H
#define OGRE_MATRIX3_H

#include "OgrePrerequisites.h"
#include "OgreVector3.h"

namespace Ogre {

/** row-major 3x3, the layout the client's g3d matrices reinterpret to */
class Matrix3
{
public:
	Real m[3][3];

	inline Matrix3() { memset(m, 0, sizeof(m)); }
	using Real2D = Real[3][3];
	inline explicit Matrix3(const Real2D& arr) { memcpy(m, arr, sizeof(m)); }
	inline Matrix3(const Matrix3& rkMatrix) { memcpy(m, rkMatrix.m, sizeof(m)); }

	Real* operator[](size_t row)
	{
		assert(row < 3);
		return m[row];
	}

	const Real* operator[](size_t row) const
	{
		assert(row < 3);
		return m[row];
	}

	Matrix3& operator=(const Matrix3& rkMatrix)
	{
		memcpy(m, rkMatrix.m, sizeof(m));
		return *this;
	}

	bool operator==(const Matrix3& rkMatrix) const { return memcmp(m, rkMatrix.m, sizeof(m)) == 0; }
	bool operator!=(const Matrix3& rkMatrix) const { return !operator==(rkMatrix); }

	Matrix3 operator+(const Matrix3& rkMatrix) const
	{
		Matrix3 sum;
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				sum.m[i][j] = m[i][j] + rkMatrix.m[i][j];
			}
		}
		return sum;
	}

	Matrix3 operator-(const Matrix3& rkMatrix) const
	{
		Matrix3 diff;
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				diff.m[i][j] = m[i][j] - rkMatrix.m[i][j];
			}
		}
		return diff;
	}

	Matrix3 operator*(const Matrix3& rkMatrix) const
	{
		Matrix3 product;
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				product.m[i][j] = m[i][0] * rkMatrix.m[0][j] + m[i][1] * rkMatrix.m[1][j] + m[i][2] * rkMatrix.m[2][j];
			}
		}
		return product;
	}

	Matrix3 operator-() const
	{
		Matrix3 neg;
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				neg.m[i][j] = -m[i][j];
			}
		}
		return neg;
	}

	Vector3 operator*(const Vector3& rkVector) const
	{
		return Vector3(
			m[0][0] * rkVector.x + m[0][1] * rkVector.y + m[0][2] * rkVector.z,
			m[1][0] * rkVector.x + m[1][1] * rkVector.y + m[1][2] * rkVector.z,
			m[2][0] * rkVector.x + m[2][1] * rkVector.y + m[2][2] * rkVector.z
		);
	}

	inline friend Vector3 operator*(const Vector3& rkVector, const Matrix3& mat)
	{
		return Vector3(
			rkVector.x * mat.m[0][0] + rkVector.y * mat.m[1][0] + rkVector.z * mat.m[2][0],
			rkVector.x * mat.m[0][1] + rkVector.y * mat.m[1][1] + rkVector.z * mat.m[2][1],
			rkVector.x * mat.m[0][2] + rkVector.y * mat.m[1][2] + rkVector.z * mat.m[2][2]
		);
	}

	Matrix3 transpose(void) const
	{
		Matrix3 t;
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				t.m[i][j] = m[j][i];
			}
		}
		return t;
	}

	Vector3 getColumn(size_t iCol) const { return Vector3(m[0][iCol], m[1][iCol], m[2][iCol]); }
	void setColumn(size_t iCol, const Vector3& vec)
	{
		m[0][iCol] = vec.x;
		m[1][iCol] = vec.y;
		m[2][iCol] = vec.z;
	}

	Matrix3 inverse(void) const;

	static const Matrix3 ZERO;
	static const Matrix3 IDENTITY;
};

} // namespace Ogre

#endif
