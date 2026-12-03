#ifndef APPDRAW_RBXSCENEMANAGER_H
#define APPDRAW_RBXSCENEMANAGER_H

#include "appdraw/RbxSky.h"

#include <OgreSceneManager.h>
#include <OgreSceneManagerEnumerator.h>

namespace RBX::ViewNew {
class View;
} // namespace RBX::ViewNew

namespace Ogre {

/** the scene manager the 2007 client registers with the root. the desktop one
    also runs its own render queue and shadow volumes, the wasm copy keeps the
    parts the render library talks to and lets RenderScene walk the graph */
class RbxSceneManager : public SceneManager
{
public:
	RbxSceneManager(const String& name);
	~RbxSceneManager() override;

	const String& getTypeName() const override;

	void clearScene() override;

	void setViewport(Viewport* vp) override;

	Light* createLight(const String& name) override;
	Light* getLight(const String& name) const override;
	bool hasLight(const String& name) override;
	void destroyLight(const String& name) override;
	void destroyLight(Light* light) override;
	void destroyAllLights() override;
	void _notifyLightsDirty() override;

	SceneNode* getRootSceneNode() const override;

	void setSkyBox(bool enable, const String& materialName, Real distance, bool drawFirst,
		const Quaternion& orientation, const String& groupName) override;
	bool isSkyBoxEnabled() const override { return mSkyBoxEnabled; }

	RenderQueue* getRenderQueue() override;
	void addRenderQueueListener(RenderQueueListener* newListener) override;

	/** the sky needs the folder the view loaded its cube faces from */
	String m_skyFolder;
	/** built on the first setSkyBox(true, ...) call */
	RbxSky* m_sky = nullptr;
};

class RbxSceneManagerFactory : public SceneManagerFactory
{
protected:
	void initMetaData() const override;

public:
	RbxSceneManagerFactory() {}
	~RbxSceneManagerFactory() override = default;

	static const String FACTORY_TYPE_NAME;

	SceneManager* createInstance(const String& instanceName) override;
	void destroyInstance(SceneManager* instance) override;
};

} // namespace Ogre

#endif
