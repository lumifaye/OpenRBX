#include "appdraw/RbxSky.h"

#include "appdraw/VisualEngine.h"

#include <G3D/Vector3.h>

namespace Ogre {

// the sun and moon are billboards in the desktop build, wasm keeps their
// positions so the lighting and the page's hud agree on where they are
RbxSky::RbxSky(SceneManager* sceneManager, const String& folder, bool celestialBodies)
	: m_sceneManager(sceneManager), m_folder(folder), m_celestialBodies(celestialBodies)
{
}

RbxSky::~RbxSky() = default;

void RbxSky::updateMoon(VisualEngine* engine, const G3D::LightingParameters& parameters)
{
	(void) engine;
	m_moonPosition = Vector3(
		(float) parameters.moonPosition.x, (float) parameters.moonPosition.y, (float) parameters.moonPosition.z
	);
}

void RbxSky::updateSun(VisualEngine* engine, const G3D::LightingParameters& parameters)
{
	(void) engine;
	m_sunPosition = Vector3(
		(float) parameters.sunPosition.x, (float) parameters.sunPosition.y, (float) parameters.sunPosition.z
	);
}

void RbxSky::update(VisualEngine* engine, const G3D::LightingParameters& parameters)
{
	updateSun(engine, parameters);
	updateMoon(engine, parameters);
}

void RbxSky::updateRenderQueue(Camera* cam, RenderQueue* queue, uint8 queueGroupId)
{
	(void) cam;
	(void) queue;
	(void) queueGroupId;
}

} // namespace Ogre
