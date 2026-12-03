#ifndef APPDRAW_RBXSKY_H
#define APPDRAW_RBXSKY_H

#include <GLG3D/LightingParameters.h>
#include <OgreMaterial.h>
#include <OgrePrerequisites.h>
#include <OgreString.h>
#include <OgreTexture.h>
#include <OgreVector3.h>
#include <vector>

namespace Ogre {

class Camera;
class RenderQueue;
class SceneManager;
class VisualEngine;

/** the 2007 sky: the box itself is drawn from the material script the view
    builds, what stays here is the sun, moon and star positions */
class RbxSky
{
public:
	RbxSky(SceneManager* sceneManager, const String& folder, bool celestialBodies);
	virtual ~RbxSky();

	void updateMoon(VisualEngine* engine, const G3D::LightingParameters& parameters);
	void updateSun(VisualEngine* engine, const G3D::LightingParameters& parameters);
	void update(VisualEngine* engine, const G3D::LightingParameters& parameters);
	void updateRenderQueue(Camera* cam, RenderQueue* queue, uint8 queueGroupId);

private:
	SceneManager* m_sceneManager = nullptr;
	String m_folder;
	TexturePtr m_sunTexture;
	TexturePtr m_moonTexture;
	TexturePtr m_unk0x1c;
	TexturePtr m_sunRaysTexture;
	MaterialPtr m_sunMaterial;
	MaterialPtr m_sunRaysMaterial;
	MaterialPtr m_moonMaterial;
	MaterialPtr m_starsMaterial;
	bool m_sunRaysVisible = false;
	bool m_starsVisible = false;
	std::vector<Vector3> m_starPositions;
	std::vector<Real> m_starBrightness;
	bool m_celestialBodies = false;
	Vector3 m_sunPosition;
	Vector3 m_moonPosition;
};

} // namespace Ogre

#endif
