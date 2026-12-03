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

void RenderDevice::beginVertexCapture()
{
	mCapturePositions = nullptr;
	mCaptureNormals = nullptr;
	mCaptureColours = nullptr;
	mCaptureTexCoords = nullptr;
	mCaptureCount = 0;
}

void RenderDevice::capturePositions(const class VAR& v)
{
	mCapturePositions = (const float*) v.pointer();
	mCaptureCount = v.numElements();
}

void RenderDevice::captureNormals(const class VAR& v)
{
	mCaptureNormals = (const float*) v.pointer();
}

void RenderDevice::captureColours(const class VAR& v)
{
	mCaptureColours = (const unsigned char*) v.pointer();
	mCaptureColourSize = v.elementSize();
}

void RenderDevice::captureTexCoords(const class VAR& v)
{
	mCaptureTexCoords = (const float*) v.pointer();
}

void RenderDevice::sendIndices(Primitive primitive, int numIndices, const void* indices, bool indices32)
{
	Ogre::GLDevice& device = Ogre::GLDevice::singleton();

	// quads have no gl counterpart, expand to triangles here the same way the
	// desktop path did before it handed the draw to the driver
	std::vector<unsigned int> expanded;
	const unsigned int* triangles32 = nullptr;
	const unsigned short* triangles16 = nullptr;
	int triangleCount = numIndices;

	const Ogre::gl::PrimitiveType glPrimitive = toGL(primitive);
	if (primitive == QUADS || primitive == QUAD_STRIP) {
		if (indices32) {
			expandQuads((const unsigned int*) indices, numIndices, expanded);
		}
		else {
			expandQuads((const unsigned short*) indices, numIndices, expanded);
		}
		triangles32 = expanded.empty() ? nullptr : &expanded[0];
		triangleCount = (int) expanded.size();
		indices32 = true;
	}
	else if (indices32) {
		triangles32 = (const unsigned int*) indices;
	}
	else {
		triangles16 = (const unsigned short*) indices;
	}

	// one packed vertex per element, in the layout the device program reads
	std::vector<Ogre::gl::Vertex> vertices((size_t) mCaptureCount);
	for (int i = 0; i < mCaptureCount; i++) {
		Ogre::gl::Vertex& vertex = vertices[i];
		if (mCapturePositions != nullptr) {
			vertex.position[0] = mCapturePositions[i * 3 + 0];
			vertex.position[1] = mCapturePositions[i * 3 + 1];
			vertex.position[2] = mCapturePositions[i * 3 + 2];
		}
		if (mCaptureNormals != nullptr) {
			vertex.normal[0] = mCaptureNormals[i * 3 + 0];
			vertex.normal[1] = mCaptureNormals[i * 3 + 1];
			vertex.normal[2] = mCaptureNormals[i * 3 + 2];
		}
		else {
			vertex.normal[1] = 1.0f;
		}
		if (mCaptureTexCoords != nullptr) {
			vertex.uv[0] = mCaptureTexCoords[i * 2 + 0];
			vertex.uv[1] = mCaptureTexCoords[i * 2 + 1];
		}
		if (mCaptureColours != nullptr) {
			const size_t offset = (size_t) i * mCaptureColourSize;
			vertex.colour[0] = mCaptureColours[offset + 0];
			vertex.colour[1] = mCaptureColours[offset + 1];
			vertex.colour[2] = mCaptureColours[offset + 2];
			vertex.colour[3] = mCaptureColourSize > 3 ? mCaptureColours[offset + 3] : 255;
		}
		else {
			vertex.colour[0] = vertex.colour[1] = vertex.colour[2] = vertex.colour[3] = 255;
		}
	}

	if (device.currentVertexBuffer == 0) {
		device.currentVertexBuffer = device.createVertexBuffer();
	}
	device.uploadVertices(device.currentVertexBuffer, vertices.empty() ? nullptr : &vertices[0], vertices.size());

	Ogre::gl::DrawParams params = device.currentParams();
	for (int i = 0; i < 4; i++) {
		params.diffuse[i] = i == 3 ? mColour.a : (&mColour.r)[i];
		params.ambient[i] = i == 3 ? mColour.a : (&mColour.r)[i];
	}
	params.specular[0] = params.specular[1] = params.specular[2] = mSpecular;
	params.shininess = mShininess;
	if (mTextureSet && mTexture.notNull()) {
		params.texture = mTexture->openGLTexture();
	}
	else {
		params.texture = 0;
	}
	device.drawIndexed(glPrimitive, device.currentVertexBuffer, 0, (size_t) triangleCount, true, params);
	(void) triangles32;
	(void) triangles16;
}

void RenderDevice::beginFrame()
{
	Ogre::GLDevice& device = Ogre::GLDevice::singleton();
	device.beginFrame();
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
	Ogre::ColourValue clearColour(colour.r, colour.g, colour.b, colour.a);
	Ogre::GLDevice::singleton().clear(true, clearDepth, clearColour, depth, 0);
}

void RenderDevice::setColorClearValue(const Color4& colour)
{
	mClearValue = colour;
}

void RenderDevice::beginIndexedPrimitives()
{
	beginVertexCapture();
}

void RenderDevice::endIndexedPrimitives() {}

void RenderDevice::setVertexArray(const class VAR& v)
{
	(void) v;
	capturePositions(v);
}

void RenderDevice::setNormalArray(const class VAR& v)
{
	captureNormals(v);
}

void RenderDevice::setColorArray(const class VAR& v)
{
	captureColours(v);
}

void RenderDevice::setTexCoordArray(unsigned int unit, const class VAR& v)
{
	if (unit == 0) {
		captureTexCoords(v);
	}
}

void RenderDevice::sendIndices(Primitive primitive, int numIndices, const unsigned int* indices)
{
	sendIndices(primitive, numIndices, indices, true);
}

void RenderDevice::sendIndices(Primitive primitive, int numIndices, const unsigned short* indices)
{
	sendIndices(primitive, numIndices, indices, false);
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
