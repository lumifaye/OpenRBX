#include "GLG3D/TextureManager.h"

namespace G3D {

TextureRef TextureManager::loadTexture(
	const std::string& filename, Texture::WrapMode wrap, Texture::InterpolateMode interpolate, Texture::Dimension dimension
)
{
	char key[512];
	snprintf(key, sizeof(key), "%s|%d|%d|%d", filename.c_str(), (int) wrap, (int) interpolate, (int) dimension);

	std::map<std::string, TextureRef>::iterator found = mCache.find(key);
	if (found != mCache.end() && !found->second.isNull()) {
		return found->second;
	}

	Texture::Parameters parameters = Texture::Parameters::defaults();
	parameters.wrapMode = wrap;
	parameters.interpolateMode = interpolate;

	TextureRef texture = Texture::fromFile(filename, nullptr, dimension, parameters);
	if (!texture.isNull()) {
		mCache[key] = texture;
	}
	return texture;
}

TextureRef TextureManager::createTexture(const std::string& name, const Texture::Settings& settings, Texture::Dimension dimension)
{
	(void) name;
	(void) settings;
	(void) dimension;
	return nullptr;
}

} // namespace G3D
