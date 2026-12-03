#ifndef OGRE_RENDERWINDOW_H
#define OGRE_RENDERWINDOW_H

#include "OgrePrerequisites.h"
#include "OgreRenderTarget.h"

namespace Ogre {

class RenderWindow : public RenderTarget
{
public:
	RenderWindow() {}
	~RenderWindow() override {}

	void create(const String& name, unsigned int width, unsigned int height, bool fullScreen, int colourDepth = 32)
	{
		mName = name;
		mWidth = width;
		mHeight = height;
		(void) fullScreen;
		(void) colourDepth;
	}

	void setActive(bool state) { (void) state; }
	bool isActive(void) const { return true; }
	void setAutoUpdated(bool autoUpdate) { (void) autoUpdate; }
	void swapBuffers(void) {}
	void update(void) { (void) 0; }
	void windowMovedOrResized(void) {}

	void reposition(int left, int top) { (void) left; (void) top; }
	void resize(unsigned int width, unsigned int height)
	{
		mWidth = width;
		mHeight = height;
	}

	bool isFullScreen(void) const { return false; }
	bool requiresTextureFlipping(void) const { return false; }
	int getColourDepth(void) const { return 32; }
};

} // namespace Ogre

#endif
