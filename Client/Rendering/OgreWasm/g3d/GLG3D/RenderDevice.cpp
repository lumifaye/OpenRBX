#include "GLG3D/RenderDevice.h"

#include "GLG3D/VAR.h"
#include "OgreGLDevice.h"

#include <cstring>

namespace G3D {

namespace {

Ogre::gl::PrimitiveType toGL(RenderDevice::Primitive primitive)
{
	switch (primitive) {
	case RenderDevice::LINES:
		return Ogre::gl::PT_LINES;
	case RenderDevice::LINE_STRIP:
		return Ogre::gl::PT_LINE_STRIP;
	case RenderDevice::TRIANGLE_STRIP:
		return Ogre::gl::PT_TRIANGLE_STRIP;
	case RenderDevice::TRIANGLE_FAN:
		return Ogre::gl::PT_TRIANGLE_FAN;
	case RenderDevice::QUADS:
	case RenderDevice::QUAD_STRIP:
		// handled by the expanding path below
		return Ogre::gl::PT_TRIANGLES;
	case RenderDevice::TRIANGLES:
	default:
		return Ogre::gl::PT_TRIANGLES;
	}
}

void expandQuads(const unsigned int* quadIndices, int quadIndexCount, std::vector<unsigned int>& triangles)
{
	triangles.clear();
	for (int i = 0; i + 3 < quadIndexCount; i += 4) {
		triangles.push_back(quadIndices[i]);
		triangles.push_back(quadIndices[i + 1]);
		triangles.push_back(quadIndices[i + 3]);
		triangles.push_back(quadIndices[i + 3]);
		triangles.push_back(quadIndices[i + 1]);
		triangles.push_back(quadIndices[i + 2]);
	}
}

void expandQuads(const unsigned short* quadIndices, int quadIndexCount, std::vector<unsigned int>& triangles)
{
	triangles.clear();
	for (int i = 0; i + 3 < quadIndexCount; i += 4) {
		triangles.push_back(quadIndices[i]);
		triangles.push_back(quadIndices[i + 1]);
		triangles.push_back(quadIndices[i + 3]);
		triangles.push_back(quadIndices[i + 3]);
		triangles.push_back(quadIndices[i + 1]);
		triangles.push_back(quadIndices[i + 2]);
	}
}

class StateStack
{
public:
	std::vector<Color4> colours;
};

} // namespace

void RenderDevice::beginFrame()
{
	Ogre::GLDevice& device = Ogre::GLDevice::singleton();
	Ogre::gl::DrawParams params = Ogre::gl::DrawParams();
	(void) params;
	device.beginFrame(&mClearValue.r);
}

void RenderDevice::endFrame()
{
	Ogre::GLDevice::singleton().endFrame();
}

void RenderDevice::setViewport(int x, int y, int width, int height)
{
	(void) x;
	(void) y;
	mWidth = width;
	mHeight = height;
}

void RenderDevice::resize(int width, int height)
{
	mWidth = width;
	mHeight = height;
}

void RenderDevice::clear(const Color4& colour, bool clearDepth, bool clearStencil, float depth)
{
	(void) clearStencil;
	(void) depth;
	Ogre::GLDevice::singleton().clear(clearDepth ? 5 : 1, &colour.r, 1.0f, 0);
}

void RenderDevice::setColorClearValue(const Color4& colour)
{
	mClearValue = colour;
}

void RenderDevice::beginIndexedPrimitives() {}
void RenderDevice::endIndexedPrimitives() {}

void RenderDevice::setVertexArray(const class VAR& v) {}
void RenderDevice::setNormalArray(const class VAR& v) {}
void RenderDevice::setColorArray(const class VAR& v) {}
void RenderDevice::setTexCoordArray(unsigned int unit, const class VAR& v) {}

void RenderDevice::sendIndices(Primitive primitive, int numIndices, const unsigned int* indices)
{
	Ogre::GLDevice& device = Ogre::GLDevice::singleton();
	(void) device;
	(void) primitive;
	(void) numIndices;
	(void) indices;
}

void RenderDevice::sendIndices(Primitive primitive, int numIndices, const unsigned short* indices)
{
	(void) primitive;
	(void) numIndices;
	(void) indices;
}

void RenderDevice::setTexture(unsigned int textureUnit, TextureRef texture)
{
	(void) textureUnit;
	mTexture = texture;
	mTextureSet = true;
}

void RenderDevice::setColor(const Color3& colour)
{
	mColour = Color4(colour.r, colour.g, colour.b, mColour.a);
}

void RenderDevice::setColor(const Color4& colour)
{
	mColour = colour;
}

void RenderDevice::setSpecularCoefficient(float coefficient)
{
	mSpecular = coefficient;
}

void RenderDevice::setShininess(float shininess)
{
	mShininess = shininess;
}

void RenderDevice::setBlendFunc(SrcBlendFunc src, DstBlendFunc dst)
{
	(void) src;
	(void) dst;
}

void RenderDevice::setDepthTest(DepthTest test)
{
	(void) test;
}

void RenderDevice::setDepthWrite(bool enable)
{
	(void) enable;
}

void RenderDevice::setCullFace(CullFace f)
{
	(void) f;
}

void RenderDevice::setAlphaTest(float minimumAlpha)
{
	(void) minimumAlpha;
}

void RenderDevice::pushState() {}
void RenderDevice::popState() {}

} // namespace G3D
