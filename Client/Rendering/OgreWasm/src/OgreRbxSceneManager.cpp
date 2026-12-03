#include "appdraw/RbxSceneManager.h"

#include "appdraw/VisualEngine.h"

#include <OgreMaterialManager.h>
#include <OgreViewport.h>

namespace Ogre {

const String RbxSceneManagerFactory::FACTORY_TYPE_NAME = "RbxSceneManager";

RbxSceneManager::RbxSceneManager(const String& name)
{
	mName = name;
	mTypeName = FACTORY_TYPE_NAME;
}

RbxSceneManager::~RbxSceneManager()
{
	delete m_sky;
}

const String& RbxSceneManager::getTypeName() const
{
	return FACTORY_TYPE_NAME;
}

void RbxSceneManager::clearScene()
{
	SceneManager::clearScene();
}

void RbxSceneManager::setViewport(Viewport* vp)
{
	mViewport = vp;
}

Light* RbxSceneManager::createLight(const String& name)
{
	return SceneManager::createLight(name);
}

Light* RbxSceneManager::getLight(const String& name) const
{
	return SceneManager::getLight(name);
}

bool RbxSceneManager::hasLight(const String& name)
{
	return SceneManager::hasLight(name);
}

void RbxSceneManager::destroyLight(const String& name)
{
	SceneManager::destroyLight(name);
}

void RbxSceneManager::destroyLight(Light* light)
{
	SceneManager::destroyLight(light);
}

void RbxSceneManager::destroyAllLights()
{
	SceneManager::destroyAllLights();
}

void RbxSceneManager::_notifyLightsDirty()
{
}

SceneNode* RbxSceneManager::getRootSceneNode() const
{
	return mRootSceneNode;
}

void RbxSceneManager::setSkyBox(bool enable, const String& materialName, Real distance, bool drawFirst,
	const Quaternion& orientation, const String& groupName)
{
	SceneManager::setSkyBox(enable, materialName, distance, drawFirst, orientation, groupName);

	if (!enable) {
		return;
	}

	MaterialPtr material = MaterialManager::getSingleton().getByName(materialName);
	if (material.isNull()) {
		return;
	}

	// the desktop build reads the six faces out of the script's cubic texture
	// units, wasm keeps the folder the view wrote them to and loads from there
	if (m_sky == nullptr) {
		m_sky = new RbxSky(this, m_skyFolder, true);
	}
}

RenderQueue* RbxSceneManager::getRenderQueue()
{
	return &mRenderQueue;
}

void RbxSceneManager::addRenderQueueListener(RenderQueueListener* newListener)
{
	SceneManager::addRenderQueueListener(newListener);
}

void RbxSceneManagerFactory::initMetaData() const
{
}

SceneManager* RbxSceneManagerFactory::createInstance(const String& instanceName)
{
	return new RbxSceneManager(instanceName);
}

void RbxSceneManagerFactory::destroyInstance(SceneManager* instance)
{
	delete instance;
}

} // namespace Ogre
