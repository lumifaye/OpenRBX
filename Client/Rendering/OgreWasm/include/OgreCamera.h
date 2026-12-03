#ifndef OGRE_CAMERA_H
#define OGRE_CAMERA_H

#include "OgreAngle.h"
#include "OgreAxisAlignedBox.h"
#include "OgreMath.h"
#include "OgreMatrix4.h"
#include "OgrePlane.h"
#include "OgrePrerequisites.h"
#include "OgreQuaternion.h"
#include "OgreRay.h"
#include "OgreSphere.h"
#include "OgreVector3.h"

namespace Ogre {

class SceneManager;

class Frustum
{
public:
	enum ProjectionType
	{
		PT_ORTHOGRAPHIC,
		PT_PERSPECTIVE
	};

	virtual ~Frustum() {}

	const Vector3& getDerivedPosition(void) const { return mDerivedPosition; }
	const Quaternion& getDerivedOrientation(void) const { return mDerivedOrientation; }
	const Vector3& getDerivedDirection(void) const { return mDerivedDirection; }

	Real getNearClipDistance(void) const { return mNearDist; }
	Real getFarClipDistance(void) const { return mFarDist; }
	ProjectionType getProjectionType(void) const { return mProjType; }
	const Radian& getFOVy(void) const { return mFOVy; }
	Real getAspectRatio(void) const { return mAspect; }
	Real getFocalLength(void) const { return 1.0f / Math::Tan(mFOVy.valueRadians() * 0.5f); }

	const Matrix4& getProjectionMatrix(void) const { return mProjectionMatrix; }
	const Matrix4& getProjectionMatrixRS(void) const { return mProjectionMatrix; }
	const Matrix4& getViewMatrix(bool ownFrustumOnly = false) const
	{
		(void) ownFrustumOnly;
		return mViewMatrix;
	}
	const Matrix4& getViewMatrix(void) const { return mViewMatrix; }

	bool isVisible(const Sphere& sphere) const
	{
		Vector3 toCenter = sphere.getCenter() - mDerivedPosition;
		Real along = toCenter.dotProduct(mDerivedDirection);
		if (along + sphere.getRadius() < mNearDist) {
			return false;
		}
		if (mFarDist > 0.0f && along - sphere.getRadius() > mFarDist) {
			return false;
		}
		return true;
	}

	bool isVisible(const Vector3& vert) const
	{
		Real distance = (vert - mDerivedPosition).dotProduct(mDerivedDirection);
		return distance > mNearDist;
	}

	bool isVisible(const AxisAlignedBox& bound, const void* clipPlane = nullptr) const
	{
		(void) clipPlane;
		return isVisible(Sphere(bound.getCenter(), bound.getHalfSize().length()));
	}

	bool isVisible(const class PlaneBoundedVolume& volume) const
	{
		(void) volume;
		return true;
	}

	bool isWindowSet(void) const { return false; }
	const std::vector<Plane>& getWindowPlanes(void) const
	{
		static std::vector<Plane> empty;
		return empty;
	}

	const Vector3* getWorldSpaceCorners(void) const
	{
		static Vector3 corners[8];
		const Real nearHalfHeight = mNearDist * Math::Tan(mFOVy.valueRadians() * 0.5f);
		const Real nearHalfWidth = nearHalfHeight * mAspect;
		const Real farHalfHeight = (mFarDist > 0.0f ? mFarDist : 100000.0f) * Math::Tan(mFOVy.valueRadians() * 0.5f);
		const Real farHalfWidth = farHalfHeight * mAspect;
		Vector3 nearCenter = mDerivedPosition + mDerivedDirection * mNearDist;
		Vector3 farCenter = mDerivedPosition + mDerivedDirection * (mFarDist > 0.0f ? mFarDist : 100000.0f);
		Vector3 right = mDerivedOrientation.xAxis();
		Vector3 up = mDerivedOrientation.yAxis();
		corners[0] = nearCenter - right * nearHalfWidth - up * nearHalfHeight;
		corners[1] = nearCenter + right * nearHalfWidth - up * nearHalfHeight;
		corners[2] = nearCenter + right * nearHalfWidth + up * nearHalfHeight;
		corners[3] = nearCenter - right * nearHalfWidth + up * nearHalfHeight;
		corners[4] = farCenter - right * farHalfWidth - up * farHalfHeight;
		corners[5] = farCenter + right * farHalfWidth - up * farHalfHeight;
		corners[6] = farCenter + right * farHalfWidth + up * farHalfHeight;
		corners[7] = farCenter - right * farHalfWidth + up * farHalfHeight;
		return corners;
	}

	bool isReflected(void) const { return false; }
	void setCustomViewMatrix(bool enable, const Matrix4& viewMatrix = Matrix4::IDENTITY)
	{
		(void) enable;
		(void) viewMatrix;
	}
	void setCustomProjectionMatrix(bool enable, const Matrix4& projectionMatrix = Matrix4::IDENTITY)
	{
		(void) enable;
		(void) projectionMatrix;
	}

	Vector3 mDerivedPosition = Vector3::ZERO;
	Quaternion mDerivedOrientation = Quaternion::IDENTITY;
	Vector3 mDerivedDirection = Vector3::NEGATIVE_UNIT_Z;
	Real mNearDist = 5.0f;
	Real mFarDist = 100000.0f;
	ProjectionType mProjType = PT_PERSPECTIVE;
	Radian mFOVy = Radian(1.0f);
	Real mAspect = 1.0f;
	Matrix4 mProjectionMatrix = Matrix4::IDENTITY;
	Matrix4 mViewMatrix = Matrix4::IDENTITY;
};

class Camera : public Frustum
{
public:
	Camera(SceneManager* creator, const String& name) : mCreator(creator), mName(name) {}

	const String& getName(void) const { return mName; }
	SceneManager* getCreator(void) const { return mCreator; }

	void setPosition(Real x, Real y, Real z) { mDerivedPosition = Vector3(x, y, z); markDirty(); }
	void setPosition(const Vector3& position) { mDerivedPosition = position; markDirty(); }
	const Vector3& getPosition(void) const { return mDerivedPosition; }

	void setOrientation(const Quaternion& orientation) { mDerivedOrientation = orientation; markDirty(); }
	const Quaternion& getOrientation(void) const { return mDerivedOrientation; }

	void setDirection(Real x, Real y, Real z) { setDirection(Vector3(x, y, z)); }
	void setDirection(const Vector3& vec)
	{
		mDerivedDirection = vec;
		markDirty();
	}

	void setNearClipDistance(Real nearDist) { mNearDist = nearDist; markDirty(); }
	void setFarClipDistance(Real farDist) { mFarDist = farDist; markDirty(); }
	void setAspectRatio(Real ratio) { mAspect = ratio; markDirty(); }
	void setFOVy(const Radian& fovy) { mFOVy = fovy; markDirty(); }
	void setAutoAspectRatio(bool autoAspect) { (void) autoAspect; }
	void setProjectionType(ProjectionType type) { mProjType = type; markDirty(); }
	void setPolygonMode(int mode) { (void) mode; }
	int getPolygonMode(void) const { return 0; }

	void lookAt(const Vector3& targetPoint) { setDirection(targetPoint - mDerivedPosition); }
	void lookAt(Real x, Real y, Real z) { lookAt(Vector3(x, y, z)); }
	void roll(const class Radian& angle) { (void) angle; }

	void _notifyRenderedFaces(unsigned long count) { (void) count; }
	void _notifyRenderedBatches(unsigned long count) { (void) count; }
	void _autoTrack(void) {}

	/** the page drives this once a frame; it rebuilds the two matrices */
	void updateMatrices(void);

private:
	void markDirty() { mMatricesDirty = true; }

	SceneManager* mCreator = nullptr;
	String mName;
	bool mMatricesDirty = true;
};

} // namespace Ogre

#endif
