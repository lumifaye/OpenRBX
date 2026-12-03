#ifndef OGRE_AXISALIGNEDBOX_H
#define OGRE_AXISALIGNEDBOX_H

#include "OgrePrerequisites.h"
#include "OgreVector3.h"

namespace Ogre {

class AxisAlignedBox
{
public:
	enum Extent
	{
		EXTENT_NULL,
		EXTENT_FINITE,
		EXTENT_INFINITE
	};

	AxisAlignedBox()
	{
		mMinimum = Vector3(1.0f, 1.0f, 1.0f);
		mMaximum = Vector3(-1.0f, -1.0f, -1.0f);
		mExtent = EXTENT_NULL;
	}

	AxisAlignedBox(Extent e)
	{
		mMinimum = Vector3(1.0f, 1.0f, 1.0f);
		mMaximum = Vector3(-1.0f, -1.0f, -1.0f);
		mExtent = e;
	}

	AxisAlignedBox(Extent e, const Vector3& min, const Vector3& max) : mMinimum(min), mMaximum(max), mExtent(e) {}

	AxisAlignedBox(const Vector3& min, const Vector3& max) : mMinimum(min), mMaximum(max), mExtent(EXTENT_FINITE) {}

	AxisAlignedBox(Real mx, Real my, Real mz, Real Mx, Real My, Real Mz)
		: mMinimum(mx, my, mz), mMaximum(Mx, My, Mz), mExtent(EXTENT_FINITE)
	{
	}

	const Vector3& getMinimum(void) const { return mMinimum; }
	Vector3& getMinimum(void) { return mMinimum; }
	const Vector3& getMaximum(void) const { return mMaximum; }
	Vector3& getMaximum(void) { return mMaximum; }

	void setMinimum(const Vector3& vec) { mExtent = EXTENT_FINITE; mMinimum = vec; }
	void setMinimum(Real x, Real y, Real z) { mExtent = EXTENT_FINITE; mMinimum.x = x; mMinimum.y = y; mMinimum.z = z; }
	void setMaximum(const Vector3& vec) { mExtent = EXTENT_FINITE; mMaximum = vec; }
	void setMaximum(Real x, Real y, Real z) { mExtent = EXTENT_FINITE; mMaximum.x = x; mMaximum.y = y; mMaximum.z = z; }
	void setExtents(const Vector3& min, const Vector3& max)
	{
		assert((min.x <= max.x && min.y <= max.y && min.z <= max.z) && "The minimum corner must be less than the maximum corner.");
		mExtent = EXTENT_FINITE;
		mMinimum = min;
		mMaximum = max;
	}
	void setExtents(Real mx, Real my, Real mz, Real Mx, Real My, Real Mz)
	{
		assert((mx <= Mx && my <= My && mz <= Mz) && "The minimum corner must be less than the maximum corner.");
		mExtent = EXTENT_FINITE;
		mMinimum.x = mx; mMinimum.y = my; mMinimum.z = mz;
		mMaximum.x = Mx; mMaximum.y = My; mMaximum.z = Mz;
	}

	Vector3 getCenter(void) const { return (mMaximum + mMinimum) / 2.0f; }
	Vector3 getSize(void) const { return mMaximum - mMinimum; }
	Vector3 getHalfSize(void) const { return (mMaximum - mMinimum) / 2.0f; }
	bool contains(const Vector3& v) const
	{
		return mMinimum.x <= v.x && v.x <= mMaximum.x && mMinimum.y <= v.y && v.y <= mMaximum.y && mMinimum.z <= v.z &&
			v.z <= mMaximum.z;
	}
	bool intersects(const AxisAlignedBox& b2) const
	{
		if (mExtent != EXTENT_FINITE || b2.mExtent != EXTENT_FINITE) {
			return false;
		}
		return (mMinimum.x <= b2.mMaximum.x && mMaximum.x >= b2.mMinimum.x &&
			mMinimum.y <= b2.mMaximum.y && mMaximum.y >= b2.mMinimum.y &&
			mMinimum.z <= b2.mMaximum.z && mMaximum.z >= b2.mMinimum.z);
	}

	AxisAlignedBox merge(const AxisAlignedBox& rhs) const
	{
		if ((mExtent == EXTENT_NULL) || (rhs.mExtent == EXTENT_NULL)) {
			return *this;
		}
		AxisAlignedBox ret(*this);
		ret.mMinimum.makeFloor(rhs.mMinimum);
		ret.mMaximum.makeCeil(rhs.mMaximum);
		return ret;
	}

	void merge(const Vector3& point)
	{
		if (mExtent == EXTENT_NULL) {
			mExtent = EXTENT_FINITE;
			mMinimum = point;
			mMaximum = point;
			return;
		}
		mMinimum.makeFloor(point);
		mMaximum.makeCeil(point);
	}

	Real volume(void) const
	{
		switch (mExtent) {
		case EXTENT_NULL:
			return 0.0f;
		case EXTENT_FINITE: {
			Vector3 diff = mMaximum - mMinimum;
			return diff.x * diff.y * diff.z;
		}
		case EXTENT_INFINITE:
			return std::numeric_limits<Real>::infinity();
		}
		return 0.0f;
	}

	void setNull(void)
	{
		mExtent = EXTENT_NULL;
		mMinimum = Vector3(1.0f, 1.0f, 1.0f);
		mMaximum = Vector3(-1.0f, -1.0f, -1.0f);
	}

	void setInfinite(void) { mExtent = EXTENT_INFINITE; }
	bool isNull(void) const { return mExtent == EXTENT_NULL; }
	bool isFinite(void) const { return mExtent == EXTENT_FINITE; }
	bool isInfinite(void) const { return mExtent == EXTENT_INFINITE; }

	const Vector3* getAllCorners(void) const
	{
		mCorners[0] = mMinimum;
		mCorners[1] = Vector3(mMinimum.x, mMaximum.y, mMaximum.z);
		mCorners[2] = Vector3(mMaximum.x, mMinimum.y, mMaximum.z);
		mCorners[3] = Vector3(mMaximum.x, mMaximum.y, mMinimum.z);
		mCorners[4] = mMaximum;
		mCorners[5] = Vector3(mMaximum.x, mMinimum.y, mMinimum.z);
		mCorners[6] = Vector3(mMinimum.x, mMaximum.y, mMinimum.z);
		mCorners[7] = Vector3(mMinimum.x, mMinimum.y, mMaximum.z);
		return mCorners;
	}

	Vector3 mMinimum;
	Vector3 mMaximum;
	Extent mExtent;

private:
	mutable Vector3 mCorners[8];
};

} // namespace Ogre

#endif
