#ifndef OGRE_FRAMELISTENER_H
#define OGRE_FRAMELISTENER_H

#include "OgrePrerequisites.h"

namespace Ogre {

class FrameEvent
{
public:
	Real timeSinceLastEvent = 0.0f;
	Real timeSinceLastFrame = 0.0f;
};

class FrameListener
{
public:
	virtual ~FrameListener() {}

	virtual bool frameStarted(const FrameEvent& evt)
	{
		(void) evt;
		return true;
	}

	virtual bool frameEnded(const FrameEvent& evt)
	{
		(void) evt;
		return true;
	}
};

} // namespace Ogre

#endif
