#include "GLG3D/LightingParameters.h"

#include <cmath>

namespace G3D {

void LightingParameters::setTime(double seconds)
{
	// a plain sun arc: the client only reads the direction and colour back out
	// of the parameters, so an east/west sweep is enough to light the scene
	double angle = seconds / 86400.0 * 6.28318530717958647692;

	lightDirection = Vector3((float) std::cos(angle), (float) std::sin(angle), 0.0f);
	trueSunPosition = sunPosition = lightDirection;
	trueMoonPosition = moonPosition = -lightDirection;

	source = lightDirection.y >= 0.0f ? SUN : MOON;
}

} // namespace G3D
