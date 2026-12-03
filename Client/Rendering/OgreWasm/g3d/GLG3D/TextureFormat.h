#ifndef GLG3D_TEXTUREFORMAT_H
#define GLG3D_TEXTUREFORMAT_H

// wasm-sized TextureFormat: the render library only passes these around as
// opaque descriptors, so the web renderer keeps the code and little else.
namespace G3D {

class TextureFormat
{
public:
	enum Code
	{
		CODE_RGB8,
		CODE_RGBA8,
		CODE_ARGB8,
		CODE_AUTO
	};

	Code code;

	TextureFormat() : code(CODE_RGB8) {}
	explicit TextureFormat(Code c) : code(c) {}

	static const TextureFormat* RGB8;
	static const TextureFormat* RGBA8;
	static const TextureFormat* ARGB8;
	static const TextureFormat* AUTO;

	static const TextureFormat* depth(int depthBits = 0);
};

} // namespace G3D

#endif
