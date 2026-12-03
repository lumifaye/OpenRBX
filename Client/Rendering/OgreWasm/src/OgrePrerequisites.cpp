#include "OgrePrerequisites.h"

namespace Ogre {

const String ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME = "General";
const String ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME = "Internal";
const String ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME = "Autodetect";

ResourceGroupManager& ResourceGroupManager::getSingleton(void)
{
	static ResourceGroupManager manager;
	return manager;
}

ResourceGroupManager* ResourceGroupManager::getSingletonPtr(void)
{
	return &getSingleton();
}

} // namespace Ogre
