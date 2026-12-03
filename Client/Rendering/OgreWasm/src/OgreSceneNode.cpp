#include "OgreSceneNode.h"
#include "OgreMovableObject.h"

namespace Ogre {

void SceneNode::attachObject(MovableObject* obj)
{
	mObjects[obj->getName()] = obj;
	mObjectOrder.push_back(obj);
	obj->mParentNode = this;
}

} // namespace Ogre
