#ifndef GLG3D_TEXTURE_H
#define GLG3D_TEXTURE_H

// wasm-sized GLG3D::Texture: the render library keeps using its own texture
// handles and settings, and this class carries them to the webgl2 device.

#include "G3D/Array.h"
#include "G3D/ReferenceCount.h"
#include "G3D/Vector2.h"
#include "GLG3D/TextureFormat.h"

#include <string>
#include <vector>

namespace G3D {

class GImage;
class TextureFormat;

typedef ReferenceCountedPointer<class Texture> TextureRef;

class Texture : public ReferenceCountedObject
{
public:
	enum Dimension
	{
		DIM_2D = 2,
		DIM_2D_RECT = 4,
		DIM_CUBE_MAP = 5,
		DIM_2D_NPOT = 6,
		DIM_CUBE_MAP_NPOT = 7
	};

	enum WrapMode
	{
		TILE = 1,
		CLAMP = 0,
		TRANSPARENT_BORDER = 2
	};

	enum InterpolateMode
	{
		TRILINEAR_MIPMAP = 3,
		BILINEAR_MIPMAP = 4,
		NEAREST_MIPMAP = 5,
		BILINEAR_NO_MIPMAP = 2,
		NEAREST_NO_MIPMAP = 6,
		NO_INTERPOLATION = 1
	};

	enum DepthReadMode
	{
		DEPTH_NORMAL = 0,
		DEPTH_LEQUAL = 1,
		DEPTH_GEQUAL = 2
	};

	class Settings
	{
	public:
		InterpolateMode interpolateMode;
		WrapMode wrapMode;
		DepthReadMode depthReadMode;
		float maxAnisotropy;
		bool autoMipMap;
		int maxMipMap;
		int minMipMap;

		Settings();

		static const Settings& defaults();
		static const Settings& video();
		static const Settings& shadow();
	};

	typedef Settings Parameters;

	class PreProcess
	{
	public:
		float brighten;
		float scaleFactor;
		PreProcess() : brighten(1.0f), scaleFactor(1.0f) {}
		static PreProcess& defaults();
	};

	static TextureRef fromFile(
		const std::string& filename,
		const class TextureFormat* desiredFormat = nullptr,
		Dimension dimension = DIM_2D,
		const Parameters& param = Parameters::defaults(),
		const PreProcess& process = PreProcess()
	);

	static TextureRef fromMemory(
		const std::string& name,
		const unsigned char* bytes,
		Dimension dimension,
		int width,
		int height,
		const Parameters& param = Parameters::defaults()
	);

	static TextureRef createEmpty(
		const std::string& name,
		int width,
		int height,
		Dimension dimension = DIM_2D,
		const Parameters& param = Parameters::defaults()
	);

	/** an unnamed blank texture, the shorthand the render library also uses */
	static TextureRef createEmpty(int width, int height);

	/** uploads an image the render library generated in memory */
	static TextureRef fromGImage(
		const std::string& name,
		const GImage& image,
		const TextureFormat* desiredFormat = nullptr,
		Dimension dimension = DIM_2D,
		const Parameters& param = Parameters::defaults()
	);

	~Texture() override;

	/** the webgl texture object the device draws with */
	unsigned int openGLTexture() const { return mTexture; }
	unsigned int getOpenGLID() const { return mTexture; }
	unsigned int getOpenGLTextureTarget() const { return mTarget; }

	inline bool opaque() const { return mOpaque; }
	inline bool hasAlpha() const { return !mOpaque; }
	inline int getWidth() const { return mWidth; }
	inline int getHeight() const { return mHeight; }
	inline int texelWidth() const { return mWidth; }
	inline int texelHeight() const { return mHeight; }
	inline int getDepth() const { return 1; }
	inline Dimension dimension() const { return mDimension; }
	inline const std::string& name() const { return mName; }

	TextureRef alphaOnlyVersion() const;

	G3D::Vector2 vector2() const { return G3D::Vector2((float) mWidth, (float) mHeight); }

private:
	friend class TextureManager;

	Texture();

	void uploadRgba(const unsigned char* rgba, int width, int height, bool shouldMip, bool repeat);

	unsigned int mTexture = 0;
	unsigned int mTarget = 0;
	Dimension mDimension = DIM_2D;
	InterpolateMode mInterpolate = TRILINEAR_MIPMAP;
	WrapMode mWrap = TILE;
	bool mOpaque = true;
	int mWidth = 0;
	int mHeight = 0;
	std::string mName;
	Parameters mSettings;
};

} // namespace G3D

#endif
