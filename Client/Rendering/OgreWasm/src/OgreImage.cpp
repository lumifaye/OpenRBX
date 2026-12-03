#include "OgreImage.h"

#include "OgreDataStream.h"

#include <G3D/GImage.h>
#include <G3D/Log.h>

#include <fstream>

namespace Ogre {

unsigned char Image::getPixelSize(PixelFormat format)
{
	switch (format) {
		case PF_L8:
		case PF_A8:
			return 1;
		case PF_L16:
		case PF_A4R4G4B4:
		case PF_A1R5G5B5:
		case PF_R5G6B5:
		case PF_B5G6R5:
			return 2;
		case PF_A8R8G8B8:
		case PF_A8B8G8R8:
		case PF_X8R8G8B8:
		case PF_X8B8G8R8:
		case PF_R8G8B8:
		case PF_B8G8R8:
		case PF_B8G8R8A8:
		case PF_R8G8B8A8:
			return 4;
		case PF_A2R10G10B10:
		case PF_A2B10G10R10:
			return 4;
		default:
			return 0;
	}
}

size_t Image::calculateSize(size_t mipmaps, unsigned int faces, size_t width, size_t height, size_t depth,
	PixelFormat format)
{
	size_t size = 0;
	size_t pixelSize = getPixelSize(format);
	for (size_t level = 0; level <= mipmaps; level++) {
		size += width * height * depth * faces * pixelSize;
		if (width > 1) {
			width /= 2;
		}
		if (height > 1) {
			height /= 2;
		}
		if (depth > 1) {
			depth /= 2;
		}
	}
	return size;
}

static void adoptGImage(Image& image, const G3D::GImage& gimage)
{
	const unsigned char* pixels = gimage.byte();
	const int width = gimage.width;
	const int height = gimage.height;

	image.loadDynamicImage(const_cast<unsigned char*>(pixels), (size_t) width, (size_t) height, 1,
		gimage.channels == 4 ? PF_A8B8G8R8 : (gimage.channels == 1 ? PF_L8 : PF_R8G8B8), false, 1, 0);
}

void Image::load(const String& filename, const String& group)
{
	(void) group;
	try {
		G3D::GImage gimage(filename.c_str(), G3D::GImage::AUTODETECT);
		if (gimage.width <= 0 || gimage.height <= 0) {
			return;
		}
		adoptGImage(*this, gimage);
		convertToRGBA();
	}
	catch (const std::exception& e) {
		G3D::debugPrintf("wasm image load failed for %s: %s\n", filename.c_str(), e.what());
	}
}

void Image::load(const std::shared_ptr<DataStream>& streamPtr, const String& type)
{
	(void) type;
	DataStream* stream = streamPtr.get();
	if (stream == nullptr) {
		return;
	}
	const size_t size = stream->size();
	if (size == 0) {
		return;
	}
	std::vector<unsigned char> bytes(size);
	stream->read(&bytes[0], size);

	try {
		G3D::GImage gimage(&bytes[0], (int) size);
		if (gimage.width <= 0 || gimage.height <= 0) {
			return;
		}
		adoptGImage(*this, gimage);
		convertToRGBA();
	}
	catch (const std::exception& e) {
		G3D::debugPrintf("wasm image stream load failed: %s\n", e.what());
	}
}

void Image::convertToRGBA(void)
{
	if (mData == nullptr) {
		return;
	}

	const size_t pixels = mWidth * mHeight;
	if (mFormat == PF_A8B8G8R8) {
		return;
	}

	mOwned.resize(pixels * 4);
	if (mFormat == PF_R8G8B8 || mFormat == PF_B8G8R8) {
		for (size_t i = 0; i < pixels; i++) {
			mOwned[i * 4 + 0] = mData[i * 3 + 0];
			mOwned[i * 4 + 1] = mData[i * 3 + 1];
			mOwned[i * 4 + 2] = mData[i * 3 + 2];
			mOwned[i * 4 + 3] = 255;
		}
	}
	else if (mFormat == PF_L8) {
		for (size_t i = 0; i < pixels; i++) {
			mOwned[i * 4 + 0] = mData[i];
			mOwned[i * 4 + 1] = mData[i];
			mOwned[i * 4 + 2] = mData[i];
			mOwned[i * 4 + 3] = 255;
		}
	}
	else {
		// already four bytes a pixel, just take it as rgba
		for (size_t i = 0; i < pixels * 4; i++) {
			mOwned[i] = mData[i];
		}
	}

	mData = &mOwned[0];
	mFormat = PF_A8B8G8R8;
}

void Image::resize(unsigned short width, unsigned short height, Image::Filter filter)
{
	if (mData == nullptr || width == 0 || height == 0 || (width == mWidth && height == mHeight)) {
		return;
	}
	(void) filter;

	convertToRGBA();

	std::vector<unsigned char> scaled((size_t) width * height * 4);
	for (unsigned short y = 0; y < height; y++) {
		const size_t sourceY = (size_t) y * mHeight / height;
		for (unsigned short x = 0; x < width; x++) {
			const size_t sourceX = (size_t) x * mWidth / width;
			const size_t source = (sourceY * mWidth + sourceX) * 4;
			const size_t target = ((size_t) y * width + x) * 4;
			scaled[target + 0] = mData[source + 0];
			scaled[target + 1] = mData[source + 1];
			scaled[target + 2] = mData[source + 2];
			scaled[target + 3] = mData[source + 3];
		}
	}

	mOwned.swap(scaled);
	mData = &mOwned[0];
	mWidth = width;
	mHeight = height;
}

} // namespace Ogre
