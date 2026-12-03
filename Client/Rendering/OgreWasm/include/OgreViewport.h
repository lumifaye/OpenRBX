#ifndef OGRE_VIEWPORT_H
#define OGRE_VIEWPORT_H

#include "OgreColourValue.h"
#include "OgreMath.h"
#include "OgrePrerequisites.h"
#include "OgreRenderTarget.h"

namespace Ogre {

class Viewport
{
public:
	Viewport(Camera* camera, RenderTarget* target, Real left, Real top, Real width, Real height, int zOrder = 0)
		: mCamera(camera), mTarget(target), mLeft(left), mTop(top), mWidth(width), mHeight(height), mZOrder(zOrder)
	{
	}

	Camera* getCamera(void) const { return mCamera; }
	RenderTarget* getTarget(void) const { return mTarget; }

	Real getLeft(void) const { return mLeft; }
	Real getTop(void) const { return mTop; }
	Real getWidth(void) const { return mWidth; }
	Real getHeight(void) const { return mHeight; }
	int getZOrder(void) const { return mZOrder; }

	void setDimensions(Real left, Real top, Real width, Real height)
	{
		mLeft = left;
		mTop = top;
		mWidth = width;
		mHeight = height;
	}

	void setBackgroundColour(const ColourValue& colour) { mBackground = colour; }
	const ColourValue& getBackgroundColour(void) const { return mBackground; }

	unsigned int getActualWidth(void) const { return mTarget != nullptr ? (unsigned int) (mTarget->getWidth() * mWidth) : 0; }
	unsigned int getActualHeight(void) const { return mTarget != nullptr ? (unsigned int) (mTarget->getHeight() * mHeight) : 0; }
	int getActualLeft(void) const { return mTarget != nullptr ? (int) (mTarget->getWidth() * mLeft) : 0; }
	int getActualTop(void) const { return mTarget != nullptr ? (int) (mTarget->getHeight() * mTop) : 0; }

	void setClearEveryFrame(bool clear, unsigned int buffers = 0)
	{
		mClearEveryFrame = clear;
		(void) buffers;
	}
	bool getClearEveryFrame(void) const { return mClearEveryFrame; }

	void setAutoUpdated(bool autoUpdate) { (void) autoUpdate; }
	bool isAutoUpdated(void) const { return mAutoUpdated; }

	void setMaterialScheme(const String& schemeName) { (void) schemeName; }

	void update(void) { mUpdated = true; }
	bool isUpdated(void) const { return mUpdated; }
	void clear(unsigned int buffers, const ColourValue& colour = ColourValue::Black, Real depth = 1.0f)
	{
		mBackground = colour;
		(void) buffers;
		(void) depth;
	}

private:
	Camera* mCamera = nullptr;
	RenderTarget* mTarget = nullptr;
	Real mLeft = 0.0f;
	Real mTop = 0.0f;
	Real mWidth = 1.0f;
	Real mHeight = 1.0f;
	int mZOrder = 0;
	ColourValue mBackground = ColourValue::Black;
	bool mClearEveryFrame = true;
	bool mAutoUpdated = true;
	bool mUpdated = false;
};

} // namespace Ogre

#endif
