#ifndef GLG3D_SKY_H
#define GLG3D_SKY_H

// wasm-sized Sky: the render library passes one around and the rbx sky takes
// its lighting parameters, so the facade only carries a reference wrapper.

#include "G3D/ReferenceCount.h"
#include "GLG3D/LightingParameters.h"

#include <string>

namespace G3D {

typedef ReferenceCountedPointer<class Sky> SkyRef;

class Sky : public ReferenceCountedObject
{
public:
	/** the folder the sky cube map came from */
	std::string directory;

	/** how many stars to scatter; the web device draws none of them */
	int numStars = 0;

	static SkyRef create() { return new Sky(); }

	/** the sky the client asks for is a cube map, a job for the appdraw sky,
	    so the facade carries the folder and the request only */
	static SkyRef fromFile(
		class RenderDevice* renderDevice, const std::string& directory,
		const std::string& filename = "plainsky/null_plainsky512_*.jpg", bool drawCelestialBodies = true,
		double quality = 1.0, int scaleDownFactor = 1
	);

	static SkyRef fromFile(
		class RenderDevice* renderDevice, const std::string& directory, const std::string* filename,
		bool drawCelestialBodies = true, double quality = 1.0, int scaleDownFactor = 1
	);

	void setNumStars(int stars) { numStars = stars; }
};

} // namespace G3D

#endif
