#ifndef GLG3D_RENDERDEVICE_H
#define GLG3D_RENDERDEVICE_H

// wasm-sized GLG3D::RenderDevice. the client treats it as an opaque draw
// context that happens to share a pointer with Ogre::VisualEngine, and the
// handful of calls it makes here are the ones the meshes use: vertex and
// index arrays, the material colour, one texture, and the frame brackets.

#include "G3D/platform.h"
#include "G3D/Array.h"
#include "G3D/Color3.h"
#include "G3D/Color4.h"
#include "G3D/GLight.h"
#include "G3D/MeshAlg.h"
#include "G3D/Vector2.h"
#include "G3D/Vector3.h"

#include "GLG3D/Texture.h"

namespace G3D {

class GCamera;
class VAR;

class RenderDevice
{
public:
	enum Primitive
	{
		LINES = MeshAlg::LINES,
		LINE_STRIP = MeshAlg::LINE_STRIP,
		TRIANGLES = MeshAlg::TRIANGLES,
		TRIANGLE_STRIP = MeshAlg::TRIANGLE_STRIP,
		TRIANGLE_FAN = MeshAlg::TRIANGLE_FAN,
		QUADS = MeshAlg::QUADS,
		QUAD_STRIP = MeshAlg::QUAD_STRIP
	};

	enum DepthTest
	{
		DEPTH_TEST_NONE = 1,
		DEPTH_TEST_LEQUAL = 3,
		DEPTH_TEST_LESS = 4
	};

	enum CullFace
	{
		CULL_NONE = 0,
		CULL_FRONT = 1,
		CULL_BACK = 2
	};

	enum SrcBlendFunc
	{
		SRC_BLEND_ONE = 1,
		SRC_BLEND_SRC_ALPHA = 2,
		SRC_BLEND_SRC_COLOR = 3
	};

	enum DstBlendFunc
	{
		DST_BLEND_ZERO = 0,
		DST_BLEND_ONE = 1,
		DST_BLEND_ONE_MINUS_SRC_ALPHA = 2
	};

	RenderDevice() = default;
	virtual ~RenderDevice() = default;

	void beginFrame();
	void endFrame();

	void setViewport(int x, int y, int width, int height);
	void clear(const Color4& colour, bool clearDepth = false, bool clearStencil = false, float depth = 1.0f);
	void setColorClearValue(const Color4& colour);

	void beginIndexedPrimitives();
	void endIndexedPrimitives();
	void setVertexArray(const class VAR& v);
	void setNormalArray(const class VAR& v);
	void setColorArray(const class VAR& v);
	void setTexCoordArray(unsigned int unit, const class VAR& v);
	void sendIndices(Primitive primitive, int numIndices, const unsigned int* indices);
	void sendIndices(Primitive primitive, const Array<unsigned int>& indices)
	{
		sendIndices(primitive, indices.size(), indices.getCArray());
	}
	void sendIndices(Primitive primitive, int numIndices, const unsigned short* indices);
	void sendIndices(Primitive primitive, const Array<unsigned short>& indices)
	{
		sendIndices(primitive, indices.size(), indices.getCArray());
	}

	void setTexture(unsigned int textureUnit, TextureRef texture);
	void setColor(const Color3& colour);
	void setColor(const Color4& colour);
	void setSpecularCoefficient(float coefficient);
	void setShininess(float shininess);

	void setBlendFunc(SrcBlendFunc src, DstBlendFunc dst);
	void setDepthTest(DepthTest test);
	void setDepthWrite(bool enable);
	void setCullFace(CullFace f);
	void setAlphaTest(float minimumAlpha);

	void pushState();
	void popState();

	int width() const { return mWidth; }
	int height() const { return mHeight; }

	/** the page owns the canvas size; the host pushes it on every resize */
	void resize(int width, int height);

	Color4 mClearValue = Color4(0.0f, 0.0f, 0.0f, 1.0f);
	Color4 mColour = Color4(1.0f, 1.0f, 1.0f, 1.0f);
	float mSpecular = 0.0f;
	float mShininess = 0.0f;
	TextureRef mTexture;
	bool mTextureSet = false;
	int mWidth = 1;
	int mHeight = 1;

private:
	void beginVertexCapture();
	void capturePositions(const class VAR& v);
	void captureNormals(const class VAR& v);
	void captureColours(const class VAR& v);
	void captureTexCoords(const class VAR& v);
	void sendIndices(Primitive primitive, int numIndices, const void* indices, bool indices32);

	const float* mCapturePositions = nullptr;
	const float* mCaptureNormals = nullptr;
	const unsigned char* mCaptureColours = nullptr;
	const float* mCaptureTexCoords = nullptr;
	size_t mCaptureColourSize = 4;
	int mCaptureCount = 0;
};

} // namespace G3D

#include "GLG3D/VAR.h"

#endif
