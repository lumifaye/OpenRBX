#ifndef GLG3D_TONEMAP_H
#define GLG3D_TONEMAP_H

// wasm-sized ToneMap: high dynamic range bloom is out of scope on webgl2, so
// the map stays disabled and the lighting passes through untouched.

#include "GLG3D/LightingParameters.h"

namespace G3D {

class ToneMap
{
public:
	void setEnabled(bool enabled) { mEnabled = enabled; }
	bool enabled() const { return mEnabled; }

	LightingRef prepareLighting(const LightingRef& lighting) const { return lighting; }

	LightingParameters prepareLightingParameters(const LightingParameters& parameters) const { return parameters; }

private:
	bool mEnabled = false;
};

} // namespace G3D

#endif
