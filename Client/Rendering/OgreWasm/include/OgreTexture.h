#ifndef OGRE_TEXTURE_H
#define OGRE_TEXTURE_H

#include "OgrePrerequisites.h"
#include "OgreResource.h"
#include "OgreSharedPtr.h"

#include <GLG3D/Texture.h>


namespace Ogre {

class Image;

/** a thin handle over a GLG3D texture, so the ogre side of the client and the
    g3d side of the render library end up drawing the same webgl object */
class Texture : public Resource
{
public:
	enum TextureType
	{
		TEX_TYPE_1D = 1,
		TEX_TYPE_2D = 2,
		TEX_TYPE_3D = 3,
		TEX_TYPE_CUBE_MAP = 4
	};

	Texture(const String& name, const String& group) : Resource(name, group) {}
	~Texture() override;

	void load(bool backgroundThread = false) override { (void) backgroundThread; }
	void loadImage(const Image& image);
	void unload(void) override {}

	unsigned int getWidth(void) const { return mWidth; }
	unsigned int getHeight(void) const { return mHeight; }
	unsigned int getDepth(void) const { return 1; }
	TextureType getTextureType(void) const { return TEX_TYPE_2D; }
	bool hasAlpha(void) const { return mHasAlpha; }

	/** the webgl texture object */
	unsigned int getHandle(void) const { return mHandle; }
	unsigned int getGLID(void) const { return mHandle; }
	unsigned int getOpenGLID(void) const { return mHandle; }

	void setHandle(unsigned int handle) { mHandle = handle; }
	void setSize(unsigned int width, unsigned int height)
	{
		mWidth = width;
		mHeight = height;
	}
	void setHasAlpha(bool hasAlpha) { mHasAlpha = hasAlpha; }
	void _setG3DTexture(const G3D::TextureRef& texture) { mG3DTexture = texture; }
	const G3D::TextureRef& _getG3DTexture(void) const { return mG3DTexture; }

	/** keeps one handle per file name for the whole run */
	static Texture* createFromFile(const String& name);

	static const String& resolvePath(const String& name);

private:
	unsigned int mHandle = 0;
	unsigned int mWidth = 0;
	unsigned int mHeight = 0;
	bool mHasAlpha = true;
	G3D::TextureRef mG3DTexture;
};

typedef SharedPtr<Texture> TexturePtr;

} // namespace Ogre

#endif
