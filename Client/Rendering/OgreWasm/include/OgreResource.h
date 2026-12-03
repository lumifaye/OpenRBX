#ifndef OGRE_RESOURCE_H
#define OGRE_RESOURCE_H

#include "OgrePrerequisites.h"

namespace Ogre {

class Resource
{
public:
	Resource(const String& name, const String& group) : mName(name) { (void) group; }
	virtual ~Resource() = default;

	const String& getName(void) const { return mName; }
	unsigned int getHandle(void) const { return (unsigned int) (size_t) this; }
	virtual void load(bool backgroundThread = false) { (void) backgroundThread; }
	virtual void unload(void) {}

protected:
	String mName;
};

} // namespace Ogre

#endif
