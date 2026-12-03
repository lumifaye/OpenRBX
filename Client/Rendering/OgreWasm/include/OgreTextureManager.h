#ifndef OGRE_TEXTUREMANAGER_H
#define OGRE_TEXTUREMANAGER_H

#include "OgreImage.h"
#include "OgrePrerequisites.h"
#include "OgreTexture.h"

namespace Ogre {

/** keeps textures by name and uploads image data to the webgl device */
class TextureManager
{
public:
	TextureManager() {}
	~TextureManager() {}

	static TextureManager& getSingleton(void);
	static TextureManager* getSingletonPtr(void);

	TexturePtr create(const String& name, const String& groupName = "General");
	TexturePtr getByName(const String& name);
	bool resourceExists(const String& name) { return mTextures.find(name) != mTextures.end(); }
	void remove(ResourceHandle handle);
	void remove(const String& name) { mTextures.erase(name); }

	/** the upload path RenderLibNew uses on a fresh image */
	void _loadImage(Texture* texture, const Image& image);

	void setDefaultTextureFiltering(int filter) { (void) filter; }
	void setDefaultMipmapType(int type) { (void) type; }
	void setDefaultAnisotropy(unsigned int maxAniso) { (void) maxAniso; }

private:
	std::map<String, TexturePtr> mTextures;
};

} // namespace Ogre

#endif
