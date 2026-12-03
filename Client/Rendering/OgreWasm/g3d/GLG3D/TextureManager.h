#ifndef GLG3D_TEXTUREMANAGER_H
#define GLG3D_TEXTUREMANAGER_H

#include "GLG3D/Texture.h"
#include "G3D/Table.h"

#include <map>

namespace G3D {

/** caches textures by file name, the behaviour the render library relies on */
class TextureManager
{
public:
	TextureManager(size_t sizeHint = 10 * 1024 * 1024) : mSizeHint(sizeHint) {}

	TextureRef loadTexture(
		const std::string& filename,
		Texture::WrapMode wrap = Texture::TILE,
		Texture::InterpolateMode interpolate = Texture::TRILINEAR_MIPMAP,
		Texture::Dimension dimension = Texture::DIM_2D
	);

	TextureRef createTexture(const std::string& name, const Texture::Settings& settings, Texture::Dimension dimension);

	void setMemoryBudget(size_t bytes) { mSizeHint = bytes; }
	void trimCache() {}
	void flushCache() { mCache.clear(); }

private:
	size_t mSizeHint;
	std::map<std::string, TextureRef> mCache;
};

} // namespace G3D

#endif
