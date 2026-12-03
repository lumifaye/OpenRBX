#ifndef GLG3D_TEXTUREMANAGER_H
#define GLG3D_TEXTUREMANAGER_H

#include "G3D/Table.h"
#include "GLG3D/Texture.h"

#include <map>

namespace G3D {

/** caches textures by file name, the behaviour the render library relies on */
class TextureManager
{
public:
	TextureManager(size_t sizeHint = 10 * 1024 * 1024) : mSizeHint(sizeHint) {}

	TextureRef loadTexture(
		const std::string& filename,
		const class TextureFormat* desiredFormat = nullptr,
		Texture::WrapMode wrap = Texture::TILE,
		Texture::InterpolateMode interpolate = Texture::TRILINEAR_MIPMAP,
		Texture::Dimension dimension = Texture::DIM_2D,
		double brighten = 1.0
	);

	/** cache lookup without touching the disk, as the stock manager offers */
	TextureRef findTexture(
		const std::string& filename,
		const class TextureFormat* desiredFormat = nullptr,
		Texture::WrapMode wrap = Texture::TILE,
		Texture::InterpolateMode interpolate = Texture::TRILINEAR_MIPMAP,
		Texture::Dimension dimension = Texture::DIM_2D,
		double brighten = 1.0
	);

	/** records an already built texture under a name so findTexture finds it */
	bool cacheTexture(
		TextureRef texture,
		const std::string& filename,
		const class TextureFormat* desiredFormat = nullptr,
		Texture::WrapMode wrap = Texture::TILE,
		Texture::InterpolateMode interpolate = Texture::TRILINEAR_MIPMAP,
		Texture::Dimension dimension = Texture::DIM_2D,
		double brighten = 1.0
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
