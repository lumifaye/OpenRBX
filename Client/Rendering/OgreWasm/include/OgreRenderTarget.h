#ifndef OGRE_RENDERTARGET_H
#define OGRE_RENDERTARGET_H

#include "OgrePrerequisites.h"

namespace Ogre {

class RenderTargetListener;
class Camera;

class RenderTarget
{
public:
	RenderTarget() {}
	virtual ~RenderTarget() {}

	virtual unsigned int getWidth(void) const { return mWidth; }
	virtual unsigned int getHeight(void) const { return mHeight; }
	void getMetrics(unsigned int& width, unsigned int& height, unsigned int& colourDepth) const
	{
		width = getWidth();
		height = getHeight();
		colourDepth = 32;
	}
	const String& getName(void) const { return mName; }

	void addListener(RenderTargetListener* listener) { (void) listener; }
	void removeListener(RenderTargetListener* listener) { (void) listener; }

	virtual void _notifyCameraRemoved(const Camera* camera) { (void) camera; }

protected:
	unsigned int mWidth = 640;
	unsigned int mHeight = 480;
	String mName;
};

} // namespace Ogre

#endif
