#ifndef OGRE_MOVABLEOBJECTFACTORY_H
#define OGRE_MOVABLEOBJECTFACTORY_H

#include "OgrePrerequisites.h"

namespace Ogre {

class MovableObject;
class SceneManager;

/** the registry hook the 2007 client uses to publish its rbx entity type */
class MovableObjectFactory
{
protected:
	unsigned long mTypeFlag = 0xFFFFFFFF;

	virtual MovableObject* createInstanceImpl(const String& name, const NameValuePairList* params = nullptr) = 0;

public:
	MovableObjectFactory() {}
	virtual ~MovableObjectFactory() {}

	virtual const String& getType(void) const = 0;

	virtual MovableObject* createInstance(const String& name, SceneManager* manager,
		const NameValuePairList* params = nullptr);

	virtual void destroyInstance(MovableObject* obj) = 0;

	virtual bool requestTypeFlags(void) const { return false; }
	virtual void _notifyTypeFlags(unsigned long flag) { mTypeFlag = flag; }
	unsigned long getTypeFlags(void) const { return mTypeFlag; }
};

} // namespace Ogre

#endif
