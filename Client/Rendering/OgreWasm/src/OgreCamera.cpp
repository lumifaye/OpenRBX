#include "OgreCamera.h"

namespace Ogre {

void Camera::updateMatrices(void)
{
	if (!mMatricesDirty) {
		return;
	}

	Matrix3 rotation;
	mDerivedOrientation.ToRotationMatrix(rotation);

	Matrix4 view = Matrix4::IDENTITY;
	for (int row = 0; row < 3; row++) {
		for (int col = 0; col < 3; col++) {
			view.m[row][col] = rotation.m[col][row];
		}
	}
	view.m[0][3] = -(view.m[0][0] * mDerivedPosition.x + view.m[0][1] * mDerivedPosition.y + view.m[0][2] * mDerivedPosition.z);
	view.m[1][3] = -(view.m[1][0] * mDerivedPosition.x + view.m[1][1] * mDerivedPosition.y + view.m[1][2] * mDerivedPosition.z);
	view.m[2][3] = -(view.m[2][0] * mDerivedPosition.x + view.m[2][1] * mDerivedPosition.y + view.m[2][2] * mDerivedPosition.z);
	mViewMatrix = view;

	const Real nearDist = mNearDist;
	const Real farDist = mFarDist > 0.0f ? mFarDist : 100000.0f;
	const Real f = 1.0f / Math::Tan(mFOVy.valueRadians() * 0.5f);

	Matrix4 projection;
	projection.m[0][0] = f / mAspect;
	projection.m[1][1] = f;
	projection.m[2][2] = (farDist + nearDist) / (nearDist - farDist);
	projection.m[2][3] = (2.0f * farDist * nearDist) / (nearDist - farDist);
	projection.m[3][2] = -1.0f;
	projection.m[3][3] = 0.0f;
	mProjectionMatrix = projection;

	mMatricesDirty = false;
}

} // namespace Ogre
