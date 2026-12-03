#include "GLG3D/Sky.h"

namespace G3D {

SkyRef Sky::fromFile(
	class RenderDevice* renderDevice, const std::string& directory, const std::string& filename,
	bool drawCelestialBodies, double quality, int scaleDownFactor
)
{
	(void) renderDevice;
	(void) filename;
	(void) drawCelestialBodies;
	(void) quality;
	(void) scaleDownFactor;

	SkyRef sky = new Sky();
	sky->directory = directory;
	return sky;
}

SkyRef Sky::fromFile(
	class RenderDevice* renderDevice, const std::string& directory, const std::string* filename,
	bool drawCelestialBodies, double quality, int scaleDownFactor
)
{
	return fromFile(renderDevice, directory, std::string(), drawCelestialBodies, quality, scaleDownFactor);
}

} // namespace G3D
