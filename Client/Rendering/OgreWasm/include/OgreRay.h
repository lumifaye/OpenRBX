#ifndef OGRE_RAY_H
#define OGRE_RAY_H

#include "OgrePrerequisites.h"
#include "OgreVector3.h"
#include "OgrePlane.h"

namespace Ogre {

class Ray
{
public:
	Ray() {}
	Ray(const Vector3& origin, const Vector3& direction) : mOrigin(origin), mDirection(direction) {}

	void setOrigin(const Vector3& origin) { mOrigin = origin; }
	const Vector3& getOrigin(void) const { return mOrigin; }
	void setDirection(const Vector3& direction) { mDirection = direction; }
	const Vector3& getDirection(void) const { return mDirection; }

private:
	Vector3 mOrigin;
	Vector3 mDirection;
};

class Math;

} // namespace Ogre

#endif
