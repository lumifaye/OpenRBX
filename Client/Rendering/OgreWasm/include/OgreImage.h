#ifndef OGRE_IMAGE_H
#define OGRE_IMAGE_H

#include "OgrePrerequisites.h"

namespace Ogre {

enum PixelFormat
{
	PF_UNKNOWN = 0,
	PF_L8 = 1,
	PF_BYTE_L = PF_L8,
	PF_L16 = 2,
	PF_SHORT_L = PF_L16,
	PF_A8 = 3,
	PF_BYTE_A = PF_A8,
	PF_A4R4G4B4 = 4,
	PF_A1R5G5B5 = 5,
	PF_R5G6B5 = 6,
	PF_B5G6R5 = 7,
	PF_A8R8G8B8 = 8,
	PF_BYTE_BGRA = PF_A8R8G8B8,
	PF_A8B8G8R8 = 9,
	PF_BYTE_RGBA = PF_A8B8G8R8,
	PF_A2R10G10B10 = 10,
	PF_A2B10G10R10 = 11,
	PF_X8R8G8B8 = 12,
	PF_X8B8G8R8 = 13,
	PF_R8G8B8 = 14,
	PF_BYTE_RGB = PF_R8G8B8,
	PF_B8G8R8 = 15,
	PF_BYTE_BGR = PF_B8G8R8,
	PF_R3G3B2 = 16,
	PF_B8G8R8A8 = 17,
	PF_BYTE_BGRA_UINT = PF_B8G8R8A8,
	PF_R8G8B8A8 = 18,
	PF_BYTE_RGBA_UINT = PF_R8G8B8A8,
	PF_DXT1 = 19,
	PF_DXT2 = 20,
	PF_DXT3 = 21,
	PF_DXT4 = 22,
	PF_DXT5 = 23
};

class DataStream;

/** pixel buffer for the texture upload path. the actual decoding is GImage's
    job, the wasm build only ever sees the pixels after that */
class Image
{
public:
	enum Filter {
		FILTER_NEAREST,
		FILTER_LINEAR,
		FILTER_BILINEAR
	};

	Image() {}
	~Image() {}

	void load(const String& filename, const String& group = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
	void load(const std::shared_ptr<DataStream>& stream, const String& type);


	void loadDynamicImage(unsigned char* data, size_t width, size_t height, size_t depth, PixelFormat format,
		bool autoDelete = false, unsigned int numFaces = 1, size_t numMipMaps = 0)
	{
		(void) autoDelete;
		(void) numFaces;
		(void) numMipMaps;
		mData = data;
		mWidth = width;
		mHeight = height;
		mDepth = depth;
		mFormat = format;
	}

	unsigned char* getData(void) { return mData; }
	const unsigned char* getData(void) const { return mData; }
	size_t getWidth(void) const { return mWidth; }
	size_t getHeight(void) const { return mHeight; }
	size_t getDepth(void) const { return mDepth; }
	size_t getSize(void) const { return mWidth * mHeight * getPixelSize(mFormat); }
	PixelFormat getFormat(void) const { return mFormat; }

	/** the wasm renderer wants rgba, so convert when the file was rgb */
	void convertToRGBA(void);
	void resize(unsigned short width, unsigned short height, Image::Filter filter = FILTER_BILINEAR);

	static size_t calculateSize(size_t mipmaps, unsigned int faces, size_t width, size_t height, size_t depth,
		PixelFormat format);
	static unsigned char getPixelSize(PixelFormat format);

	void freeMem(void)
	{
		mOwned.clear();
		mData = nullptr;
		mWidth = 0;
		mHeight = 0;
	}

private:
	unsigned char getPixelSizeBytes(void) const { return getPixelSize(mFormat); }

	std::vector<unsigned char> mOwned;
	unsigned char* mData = nullptr;
	size_t mWidth = 0;
	size_t mHeight = 0;
	size_t mDepth = 1;
	PixelFormat mFormat = PF_UNKNOWN;
};

typedef unsigned char uchar;

} // namespace Ogre

#endif
