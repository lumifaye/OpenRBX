#ifndef GLG3D_LIGHTINGPARAMETERS_H
#define GLG3D_LIGHTINGPARAMETERS_H

// wasm-sized lighting model: the render library only reads a sun direction and
// colour out of LightingParameters, and syncs ambient halves and local lights
// through Lighting, so the classes keep that surface and nothing more.

#include "G3D/Array.h"
#include "G3D/Color3.h"
#include "G3D/GLight.h"
#include "G3D/ReferenceCount.h"
#include "G3D/Vector3.h"
#include "G3D/Vector4.h"

namespace G3D {

class LightingParameters
{
public:
	Color3 lightColor;
	Color3 ambient;
	Vector3 lightDirection;

	enum
	{
		SUN,
		MOON
	} source;

	/** Using physically correct parameters. */
	bool physicallyCorrect;

	/** the vector to the sun and the moon, true and drawn */
	Vector3 trueSunPosition;
	Vector3 sunPosition;
	Vector3 trueMoonPosition;
	Vector3 moonPosition;
	double moonPhase;

	float geoLatitude;

	LightingParameters()
		: lightColor(Color3::white()), ambient(Color3::white()), lightDirection(0.0f, 1.0f, 0.0f), source(SUN),
		  physicallyCorrect(true), trueSunPosition(0.0f, 1.0f, 0.0f), sunPosition(0.0f, 1.0f, 0.0f),
		  trueMoonPosition(0.0f, -1.0f, 0.0f), moonPosition(0.0f, -1.0f, 0.0f), moonPhase(0.5), geoLatitude(0.0f)
	{
	}

	/** moves the sun and the moon to a time of day, in seconds */
	void setTime(double seconds);
};

class Lighting : public ReferenceCountedObject
{
private:
	Lighting() : emissiveScale(Color3::white()), ambientTop(Color3::white()), ambientBottom(Color3::white()) {}

public:
	Color3 emissiveScale;

	/** Light reflected from the sky */
	Color3 ambientTop;

	/** Light reflected from the ground */
	Color3 ambientBottom;

	/** Local illumination sources that do not cast shadows. */
	Array<GLight> lightArray;

	/** Local illumination sources that cast shadows. */
	Array<GLight> shadowedLightArray;

	/** Creates a (dark) environment. */
	static ReferenceCountedPointer<Lighting> create() { return new Lighting(); }
};

typedef ReferenceCountedPointer<Lighting> LightingRef;

} // namespace G3D

#endif
