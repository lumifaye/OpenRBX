#ifndef OGRE_LIGHT_H
#define OGRE_LIGHT_H

#include "OgreColourValue.h"
#include "OgreMovableObject.h"
#include "OgrePlane.h"
#include "OgrePrerequisites.h"
#include "OgreVector3.h"
#include "OgreVector4.h"

namespace Ogre {

class Camera;

typedef std::vector<PlaneBoundedVolume> PlaneBoundedVolumeList;

class Light : public MovableObject
{
public:
	enum LightTypes
	{
		LT_POINT = 0,
		LT_DIRECTIONAL,
		LT_SPOTLIGHT
	};

	Light() {}
	explicit Light(const String& name) { mName = name; }

	void setType(LightTypes type) { mType = type; }
	LightTypes getType(void) const { return mType; }

	void setPosition(Real x, Real y, Real z) { mPosition = Vector3(x, y, z); }
	void setPosition(const Vector3& position) { mPosition = position; }
	const Vector3& getPosition(void) const { return mPosition; }

	void setDirection(Real x, Real y, Real z) { mDirection = Vector3(x, y, z); }
	void setDirection(const Vector3& direction) { mDirection = direction; }
	const Vector3& getDirection(void) const { return mDirection; }

	void setDiffuseColour(Real red, Real green, Real blue) { mDiffuse = ColourValue(red, green, blue); }
	void setDiffuseColour(const ColourValue& colour) { mDiffuse = colour; }
	const ColourValue& getDiffuseColour(void) const { return mDiffuse; }

	void setSpecularColour(Real red, Real green, Real blue) { mSpecular = ColourValue(red, green, blue); }
	void setSpecularColour(const ColourValue& colour) { mSpecular = colour; }
	const ColourValue& getSpecularColour(void) const { return mSpecular; }

	void setAttenuation(Real range, Real constant, Real linear, Real quadratic)
	{
		mRange = range;
		mAttenuationConstant = constant;
		mAttenuationLinear = linear;
		mAttenuationQuadratic = quadratic;
	}
	Real getAttenuationRange(void) const { return mRange; }
	Real getAttenuationConstant(void) const { return mAttenuationConstant; }
	Real getAttenuationLinear(void) const { return mAttenuationLinear; }
	Real getAttenuationQuadric(void) const { return mAttenuationQuadratic; }

	void setSpotlightRange(const class Radian& innerAngle, const class Radian& outerAngle, Real falloff = 1.0f)
	{
		(void) innerAngle;
		(void) outerAngle;
		(void) falloff;
	}

	Real getPowerScale(void) const { return mPowerScale; }
	void setPowerScale(Real power) { mPowerScale = power; }

	void setCastShadows(bool enabled) { mCastShadows = enabled; }

	const Vector3& getDerivedPosition(void) const { return mPosition; }
	const Vector3& getDerivedDirection(void) const { return mDirection; }
	Vector4 getAs4DVector(void) const
	{
		return Vector4(mPosition.x, mPosition.y, mPosition.z, mType == LT_DIRECTIONAL ? 0.0f : 1.0f);
	}

	const PlaneBoundedVolumeList& _getFrustumClipVolumes(const Camera* cam) const
	{
		(void) cam;
		static PlaneBoundedVolumeList empty;
		return empty;
	}

private:
	LightTypes mType = LT_POINT;
	Vector3 mPosition = Vector3::ZERO;
	Vector3 mDirection = Vector3::NEGATIVE_UNIT_Z;
	ColourValue mDiffuse = ColourValue(1, 1, 1);
	ColourValue mSpecular = ColourValue(0, 0, 0);
	Real mRange = 100000.0f;
	Real mAttenuationConstant = 1.0f;
	Real mAttenuationLinear = 0.0f;
	Real mAttenuationQuadratic = 0.0f;
	Real mPowerScale = 1.0f;
};

typedef std::vector<Light*> LightList;

} // namespace Ogre

#endif
