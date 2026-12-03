#ifndef OGRE_RENDERQUEUELISTENER_H
#define OGRE_RENDERQUEUELISTENER_H

#include "OgrePrerequisites.h"
#include "OgreRenderQueue.h"

namespace Ogre {

class RenderQueueListener
{
public:
	virtual ~RenderQueueListener() {}

	virtual void renderQueueStarted(uint8 queueGroupId, const String& invocation, bool& skipThisInvocation)
	{
		(void) queueGroupId;
		(void) invocation;
		(void) skipThisInvocation;
	}

	virtual void renderQueueEnded(uint8 queueGroupId, const String& invocation, bool& repeatThisInvocation)
	{
		(void) queueGroupId;
		(void) invocation;
		(void) repeatThisInvocation;
	}
};

} // namespace Ogre

#endif
