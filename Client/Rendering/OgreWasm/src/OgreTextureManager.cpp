#include "OgreTextureManager.h"

#include "OgreGLDevice.h"

namespace Ogre {

static TextureManager* sTextureManager = nullptr;

TextureManager& TextureManager::getSingleton(void)
{
	if (sTextureManager == nullptr) {
		sTextureManager = new TextureManager();
	}
	return *sTextureManager;
}

TextureManager* TextureManager::getSingletonPtr(void)
{
	return &getSingleton();
}

TexturePtr TextureManager::create(const String& name, const String& groupName)
{
	std::map<String, TexturePtr>::iterator found = mTextures.find(name);
	if (found != mTextures.end()) {
		return found->second;
	}
	TexturePtr texture = TexturePtr(new Texture(name, groupName));
	mTextures[name] = texture;
	return texture;
}

TexturePtr TextureManager::getByName(const String& name)
{
	std::map<String, TexturePtr>::iterator found = mTextures.find(name);
	return found == mTextures.end() ? TexturePtr() : found->second;
}

void TextureManager::remove(ResourceHandle handle)
{
	for (std::map<String, TexturePtr>::iterator it = mTextures.begin(); it != mTextures.end(); ++it) {
		if (it->second->getHandle() == handle) {
			mTextures.erase(it);
			return;
		}
	}
}

void TextureManager::_loadImage(Texture* texture, const Image& image)
{
	if (texture == nullptr || image.getData() == nullptr || image.getWidth() == 0 || image.getHeight() == 0) {
		return;
	}

	GLDevice& device = GLDevice::singleton();
	unsigned int handle = texture->getHandle();
	if (handle == 0) {
		handle = device.createTexture();
		texture->setHandle(handle);
	}

	// GImage hands the client rgb or rgba pixels, the device wants rgba
	const unsigned char* pixels = image.getData();
	std::vector<unsigned char> rgba;
	if (image.getFormat() != PF_A8B8G8R8 && image.getFormat() != PF_BYTE_RGBA) {
		const size_t count = image.getWidth() * image.getHeight();
		rgba.resize(count * 4);
		for (size_t i = 0; i < count; i++) {
			rgba[i * 4 + 0] = pixels[i * 3 + 0];
			rgba[i * 4 + 1] = pixels[i * 3 + 1];
			rgba[i * 4 + 2] = pixels[i * 3 + 2];
			rgba[i * 4 + 3] = 255;
			if (image.getFormat() == PF_L8) {
				rgba[i * 4 + 0] = pixels[i];
				rgba[i * 4 + 1] = pixels[i];
				rgba[i * 4 + 2] = pixels[i];
			}
		}
		pixels = &rgba[0];
	}

	device.uploadTexture(handle, (int) image.getWidth(), (int) image.getHeight(), pixels, true, true, false, false, false);
	texture->setSize((unsigned int) image.getWidth(), (unsigned int) image.getHeight());
}

} // namespace Ogre
