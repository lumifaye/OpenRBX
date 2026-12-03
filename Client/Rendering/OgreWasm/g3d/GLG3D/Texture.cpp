#include "GLG3D/Texture.h"

#include "G3D/GImage.h"
#include "GLG3D/TextureFormat.h"
#include "OgreGLDevice.h"

#include <cstring>
#include <stdexcept>

namespace G3D {

Texture::Settings::Settings()
	: interpolateMode(TRILINEAR_MIPMAP), wrapMode(TILE), depthReadMode(DEPTH_NORMAL), maxAnisotropy(2.0f),
	  autoMipMap(true), maxMipMap(1000), minMipMap(-1000)
{
}

const Texture::Settings& Texture::Settings::defaults()
{
	static Settings settings;
	return settings;
}

const Texture::Settings& Texture::Settings::video()
{
	static Settings settings;
	settings.interpolateMode = BILINEAR_NO_MIPMAP;
	settings.wrapMode = CLAMP;
	settings.autoMipMap = false;
	return settings;
}

const Texture::Settings& Texture::Settings::shadow()
{
	static Settings settings;
	settings.interpolateMode = BILINEAR_NO_MIPMAP;
	settings.wrapMode = CLAMP;
	settings.depthReadMode = DEPTH_LEQUAL;
	settings.maxAnisotropy = 1.0f;
	settings.autoMipMap = false;
	return settings;
}

Texture::PreProcess& Texture::PreProcess::defaults()
{
	static PreProcess preProcess;
	return preProcess;
}

const TextureFormat* TextureFormat::RGB8 = new TextureFormat(TextureFormat::CODE_RGB8);
const TextureFormat* TextureFormat::RGBA8 = new TextureFormat(TextureFormat::CODE_RGBA8);
const TextureFormat* TextureFormat::ARGB8 = new TextureFormat(TextureFormat::CODE_ARGB8);
const TextureFormat* TextureFormat::AUTO = new TextureFormat(TextureFormat::CODE_AUTO);

const TextureFormat* TextureFormat::depth(int depthBits)
{
	(void) depthBits;
	static TextureFormat format(CODE_RGB8);
	return &format;
}

Texture::Texture() = default;

Texture::~Texture()
{
	if (mTexture != 0) {
		Ogre::GLDevice::singleton().destroyTexture(mTexture);
	}
}

void Texture::uploadRgba(const unsigned char* rgba, int width, int height, bool shouldMip, bool repeat)
{
	Ogre::GLDevice& device = Ogre::GLDevice::singleton();
	if (mTexture == 0) {
		mTexture = device.createTexture();
		mTarget = 0x0DE1; // GL_TEXTURE_2D, kept opaque outside the device
	}
	device.uploadTexture(
		mTexture,
		width,
		height,
		rgba,
		!mOpaque,
		shouldMip && mSettings.autoMipMap,
		repeat,
		mInterpolate == NEAREST_NO_MIPMAP || mInterpolate == NO_INTERPOLATION,
		false
	);
	mWidth = width;
	mHeight = height;
}

TextureRef Texture::fromFile(
	const std::string& filename,
	const class TextureFormat* desiredFormat,
	Dimension dimension,
	const Parameters& param,
	const PreProcess& process
)
{
	(void) desiredFormat;
	(void) process;

	GImage image;
	try {
		image.load(filename, GImage::AUTODETECT);
	}
	catch (const std::exception&) {
		return nullptr;
	}

	if (image.width <= 0 || image.height <= 0) {
		return nullptr;
	}

	bool opaque = image.channels < 4;
	TextureRef texture = new Texture();
	texture->mSettings = param;
	texture->mDimension = dimension;
	texture->mInterpolate = param.interpolateMode;
	texture->mWrap = param.wrapMode;
	texture->mName = filename;
	texture->mOpaque = opaque;

	const unsigned char* bytes = image.byte();
	std::vector<unsigned char> rgba((size_t) image.width * image.height * 4);
	if (image.channels == 3) {
		for (int i = 0; i < image.width * image.height; i++) {
			rgba[i * 4 + 0] = bytes[i * 3 + 0];
			rgba[i * 4 + 1] = bytes[i * 3 + 1];
			rgba[i * 4 + 2] = bytes[i * 3 + 2];
			rgba[i * 4 + 3] = 255;
		}
	}
	else if (image.channels == 4) {
		memcpy(&rgba[0], bytes, rgba.size());
	}
	else if (image.channels == 1) {
		for (int i = 0; i < image.width * image.height; i++) {
			rgba[i * 4 + 0] = rgba[i * 4 + 1] = rgba[i * 4 + 2] = 255;
			rgba[i * 4 + 3] = bytes[i];
		}
	}
	else {
		return nullptr;
	}

	texture->uploadRgba(
		&rgba[0],
		image.width,
		image.height,
		param.interpolateMode == TRILINEAR_MIPMAP || param.interpolateMode == BILINEAR_MIPMAP,
		param.wrapMode == TILE
	);
	return texture;
}

TextureRef Texture::fromMemory(
	const std::string& name,
	const unsigned char* bytes,
	Dimension dimension,
	int width,
	int height,
	const Parameters& param
)
{
	TextureRef texture = new Texture();
	texture->mSettings = param;
	texture->mDimension = dimension;
	texture->mInterpolate = param.interpolateMode;
	texture->mWrap = param.wrapMode;
	texture->mName = name;
	texture->mOpaque = true;
	texture->uploadRgba(bytes, width, height, false, param.wrapMode == TILE);
	return texture;
}

TextureRef Texture::createEmpty(
	const std::string& name, int width, int height, Dimension dimension, const Parameters& param
)
{
	(void) dimension;
	(void) param;
	TextureRef texture = new Texture();
	texture->mName = name;
	texture->mWidth = width;
	texture->mHeight = height;
	return texture;
}

TextureRef Texture::createEmpty(int width, int height)
{
	return createEmpty(std::string(), width, height);
}

TextureRef Texture::fromGImage(
	const std::string& name,
	const GImage& image,
	const TextureFormat* desiredFormat,
	Dimension dimension,
	const Parameters& param
)
{
	(void) desiredFormat;

	if (image.width <= 0 || image.height <= 0) {
		return nullptr;
	}

	TextureRef texture = new Texture();
	texture->mSettings = param;
	texture->mDimension = dimension;
	texture->mInterpolate = param.interpolateMode;
	texture->mWrap = param.wrapMode;
	texture->mName = name;
	texture->mOpaque = image.channels < 4;

	const unsigned char* bytes = image.byte();
	std::vector<unsigned char> rgba((size_t) image.width * image.height * 4);
	if (image.channels == 3) {
		for (int i = 0; i < image.width * image.height; i++) {
			rgba[i * 4 + 0] = bytes[i * 3 + 0];
			rgba[i * 4 + 1] = bytes[i * 3 + 1];
			rgba[i * 4 + 2] = bytes[i * 3 + 2];
			rgba[i * 4 + 3] = 255;
		}
	}
	else if (image.channels == 4) {
		memcpy(&rgba[0], bytes, rgba.size());
	}
	else if (image.channels == 1) {
		for (int i = 0; i < image.width * image.height; i++) {
			rgba[i * 4 + 0] = rgba[i * 4 + 1] = rgba[i * 4 + 2] = 255;
			rgba[i * 4 + 3] = bytes[i];
		}
	}
	else {
		return nullptr;
	}

	texture->uploadRgba(
		&rgba[0],
		image.width,
		image.height,
		param.interpolateMode == TRILINEAR_MIPMAP || param.interpolateMode == BILINEAR_MIPMAP,
		param.wrapMode == TILE
	);
	return texture;
}

TextureRef Texture::alphaOnlyVersion() const
{
	// the client asks for a matte copy when a base texture has alpha. on the
	// wasm device the shader already multiplies the same texel in, so the
	// matte is the texture itself.
	return const_cast<Texture*>(this);
}

} // namespace G3D
