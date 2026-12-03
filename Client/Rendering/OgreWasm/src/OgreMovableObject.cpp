#include "OgreMovableObject.h"

#include "OgreSceneManager.h"

namespace Ogre {

MovableObject* MovableObjectFactory::createInstance(const String& name, SceneManager* manager,
	const NameValuePairList* params)
{
	(void) manager;
	return createInstanceImpl(name, params);
}

} // namespace Ogre
