#include "appdraw/RbxSceneManager.h"

#include "appdraw/VisualEngine.h"

#include <OgreMaterialManager.h>
#include <OgreViewport.h>

namespace Ogre {

const String RbxSceneManagerFactory::FACTORY_TYPE_NAME = "RbxSceneManager";

RbxSceneManager::RbxSceneManager(const String& name)
{
	mName = name;
	mTypeName = RbxSceneManagerFactory::FACTORY_TYPE_NAME;
}

RbxSceneManager::~RbxSceneManager()
{
	delete m_sky;
}

const String& RbxSceneManager::getTypeName() const
{
	return RbxSceneManagerFactory::FACTORY_TYPE_NAME;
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
