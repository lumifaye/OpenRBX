#ifndef OGRE_SPHERE_H
#define OGRE_SPHERE_H

#include "OgrePrerequisites.h"
#include "OgreVector3.h"

namespace Ogre {

class Sphere
{
public:
	Sphere() {}
	Sphere(const Vector3& center, Real radius) : mCenter(center), mRadius(radius) {}

	const Vector3& getCenter(void) const { return mCenter; }
	void setCenter(const Vector3& center) { mCenter = center; }
	Real getRadius(void) const { return mRadius; }
	void setRadius(Real radius) { mRadius = radius; }

	Vector3 mCenter;
	Real mRadius = 0.0f;
};

} // namespace Ogre

#endif
