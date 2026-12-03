#include "OgreRenderSystem.h"

#include "OgreGLDevice.h"
#include "OgreTexture.h"

namespace Ogre {

static RenderSystem* sRenderSystem = nullptr;
static GLDevice* sDevice = nullptr;

RenderSystem* RenderSystem::getSingletonPtr(void)
{
	if (sRenderSystem == nullptr) {
		sRenderSystem = new RenderSystem();
	}
	return sRenderSystem;
}

RenderSystem& RenderSystem::getSingleton(void)
{
	return *getSingletonPtr();
}

void RenderSystem::_attachDevice(void* device)
{
	sDevice = (GLDevice*) device;
}

void RenderSystem::_beginFrame(void)
{
	if (sDevice != nullptr) {
		sDevice->beginFrame();
	}
}

void RenderSystem::_endFrame(void)
{
	if (sDevice != nullptr) {
		sDevice->endFrame();
	}
}

void RenderSystem::setAmbientLight(Real red, Real green, Real blue)
{
	mAmbient = ColourValue(red, green, blue);
	if (sDevice != nullptr) {
		gl::DrawParams& params = sDevice->currentParams();
		params.ambient[0] = mAmbient.r;
		params.ambient[1] = mAmbient.g;
		params.ambient[2] = mAmbient.b;
		params.ambient[3] = mAmbient.a;
	}
}

const ColourValue& RenderSystem::getAmbientLight(void) const
{
	return mAmbient;
}

void RenderSystem::_setTexture(size_t unit, bool enabled, Texture* texture)
{
	if (unit >= 8) {
		return;
	}
	mTextures[unit] = enabled ? texture : nullptr;
	if (sDevice != nullptr) {
		gl::DrawParams& params = sDevice->currentParams();
		const unsigned int handle = (enabled && texture != nullptr) ? texture->getHandle() : 0;
		if (unit == 0) {
			params.texture = handle;
			params.textureEnabled = handle != 0;
		}
		else if (unit == 1) {
			params.texture2 = handle;
		}
	}
}

void RenderSystem::_setTexture(size_t unit, bool enabled, const String& textureName)
{
	Texture* texture = enabled ? Texture::createFromFile(textureName) : nullptr;
	_setTexture(unit, enabled, texture);
}

void RenderSystem::_setDepthBufferParams(bool depthTest, bool depthWrite, CompareFunction depthFunction)
{
	(void) depthFunction;
	if (sDevice != nullptr) {
		gl::DrawParams& params = sDevice->currentParams();
		params.depthTest = depthTest;
		params.depthWrite = depthWrite;
	}
}

void RenderSystem::_setSurfaceParams(const ColourValue& ambient, const ColourValue& diffuse, const ColourValue& specular,
	const ColourValue& emissive, Real shininess, int vertexColourTracking)
{
	mSurfaceAmbient = ambient;
	mSurfaceDiffuse = diffuse;
	mSurfaceSpecular = specular;
	mSurfaceEmissive = emissive;
	mSurfaceShininess = shininess;
	mVertexColourTracking = vertexColourTracking;
	if (sDevice != nullptr) {
		gl::DrawParams& params = sDevice->currentParams();
		params.ambient[0] = ambient.r;
		params.ambient[1] = ambient.g;
		params.ambient[2] = ambient.b;
		params.ambient[3] = ambient.a;
		params.diffuse[0] = diffuse.r;
		params.diffuse[1] = diffuse.g;
		params.diffuse[2] = diffuse.b;
		params.diffuse[3] = diffuse.a;
		params.specular[0] = specular.r;
		params.specular[1] = specular.g;
		params.specular[2] = specular.b;
		params.specular[3] = specular.a;
		params.emissive[0] = emissive.r;
		params.emissive[1] = emissive.g;
		params.emissive[2] = emissive.b;
		params.emissive[3] = emissive.a;
		params.shininess = shininess;
	}
}

void RenderSystem::_render(const RenderOperation& op)
{
	if (sDevice == nullptr) {
		return;
	}
	gl::DrawParams& params = sDevice->currentParams();
	params.proj = mProjection;
	params.view = mView;
	params.world = mWorld;
	params.depthBias = mDepthBias;
	params.alphaReject = mAlphaReject;
	sDevice->drawPrimitives(op, mWorld, params);
}

void RenderSystem::_render(const RenderOperation& op, const class VertexDeclaration* declaration)
{
	(void) declaration;
	_render(op);
}

void RenderSystem::clearFrameBuffer(unsigned int buffers, const ColourValue& colour, Real depth, unsigned short stencil)
{
	if (sDevice != nullptr) {
		sDevice->clear((buffers & FBT_COLOUR) != 0, (buffers & FBT_DEPTH) != 0, colour, depth, stencil);
	}
}

} // namespace Ogre
