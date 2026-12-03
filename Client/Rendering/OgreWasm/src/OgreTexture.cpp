#include "OgreTexture.h"

#include <GLG3D/Texture.h>

#include "OgreTextureManager.h"

namespace Ogre {

static std::map<String, Texture*>* sTextureCache = nullptr;

Texture::~Texture()
{
	if (mHandle != 0) {
		// G3D owns the webgl object, it goes away with the texture reference
		mHandle = 0;
	}
}

void Texture::loadImage(const Image& image)
{
	TextureManager::getSingleton()._loadImage(this, image);
}

const String& Texture::resolvePath(const String& name)
{
	// the client names its textures the way the 2007 data folder did, with
	// backslashes and an optional leading content directory
	static std::map<String, String> resolved;
	std::map<String, String>::iterator found = resolved.find(name);
	if (found != resolved.end()) {
		return found->second;
	}

	String path = name;
	for (size_t i = 0; i < path.size(); i++) {
		if (path[i] == '\\') {
			path[i] = '/';
		}
	}
	if (path.compare(0, 8, "content/") == 0) {
		path = path.substr(8);
	}
	resolved[name] = path;
	return resolved[name];
}

Texture* Texture::createFromFile(const String& name)
{
	if (sTextureCache == nullptr) {
		sTextureCache = new std::map<String, Texture*>();
	}

	std::map<String, Texture*>::iterator found = sTextureCache->find(name);
	if (found != sTextureCache->end()) {
		return found->second;
	}

	Texture* texture = new Texture(name, ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	G3D::TextureRef g3d = G3D::Texture::fromFile(resolvePath(name).c_str());
	if (g3d.notNull()) {
		texture->setHandle(g3d->openGLTexture());
		texture->setSize((unsigned int) g3d->getWidth(), (unsigned int) g3d->getHeight());
		texture->setHasAlpha(g3d->hasAlpha());
		texture->_setG3DTexture(g3d);
	}

	(*sTextureCache)[name] = texture;
	return texture;
}

} // namespace Ogre
