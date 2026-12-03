#ifndef OGRE_RENDSYSTEM_H
#define OGRE_RENDSYSTEM_H

#include "OgreBlendMode.h"
#include "OgreTextureUnitState.h"
#include "OgreColourValue.h"
#include "OgreMath.h"
#include "OgreMatrix4.h"
#include "OgrePlane.h"
#include "OgrePrerequisites.h"
#include "OgreRenderOperation.h"

namespace Ogre {

struct ConfigOption
{
	String name;
	String currentValue;
	std::vector<String> possibleValues;
	bool immutable = false;
};

typedef std::map<String, ConfigOption> ConfigOptionMap;

/** what RenderLibNew and AppDraw call on the desktop render system. the wasm
    build keeps the surface small and hands the actual drawing to OgreGLDevice */
class RenderSystem
{
public:
	static RenderSystem* getSingletonPtr(void);
	static RenderSystem& getSingleton(void);

	const String& getName(void) const { return mName; }
	void _setName(const String& name) { mName = name; }

	ConfigOptionMap& getConfigOptions(void) { return mOptions; }

	void setAmbientLight(Real red, Real green, Real blue);
	void setAmbientLight(const ColourValue& colour) { setAmbientLight(colour.r, colour.g, colour.b); }
	const ColourValue& getAmbientLight(void) const;

	void setShadingType(int type) { (void) type; }
	void setLightingEnabled(bool enabled) { mLightingEnabled = enabled; }
	bool getLightingEnabled(void) const { return mLightingEnabled; }

	void _setViewport(Viewport* viewport) { mViewport = viewport; }
	Viewport* _getViewport(void) const { return mViewport; }

	void _setProjectionMatrix(const Matrix4& matrix) { mProjection = matrix; }
	void _setViewMatrix(const Matrix4& matrix) { mView = matrix; }
	const Matrix4& getProjectionMatrix(void) const { return mProjection; }
	const Matrix4& getViewMatrix(void) const { return mView; }

	void _beginFrame(void);
	void _endFrame(void);
	void _setWorldMatrix(const Matrix4& matrix) { mWorld = matrix; }
	void _setAlphaRejectSettings(CompareFunction func, unsigned char value, bool alphaToCoverage)
	{
		(void) func;
		mAlphaReject = value;
		(void) alphaToCoverage;
	}

	void _useTexture() {}
	void _disableTextureUnitsFrom(unsigned short unit) { (void) unit; }

	void _setTexture(size_t unit, bool enabled, Texture* texture);
	void _setTexture(size_t unit, bool enabled, const String& textureName);
	void _setTextureCoordSet(size_t unit, size_t coordSet) { (void) unit; (void) coordSet; }
	void _setTextureCoordCalculation(size_t unit, int calc) { (void) unit; (void) calc; }
	void _setTextureMatrix(size_t unit, const Matrix4& matrix)
	{
		if (unit < 8) {
			mTextureMatrix[unit] = matrix;
		}
	}

	void _setTextureUnitFiltering(size_t unit, int minFilter, int magFilter) { (void) unit; (void) minFilter; (void) magFilter; }
	void _setTextureUnitFiltering(size_t unit, int filter) { (void) unit; (void) filter; }
	void _setTextureLayerAnisotropy(size_t unit, unsigned int maxAnisotropy) { (void) unit; (void) maxAnisotropy; }
	void _setTextureBlendMode(size_t unit, const class LayerBlendModeEx& blend) { (void) unit; (void) blend; }
	void _setTextureAddressingMode(size_t unit, const struct TextureUnitState::UVWAddressingMode& mode);

	void _setCullingMode(int mode) { mCullingMode = mode; }
	int _getCullingMode(void) const { return mCullingMode; }
	void _setDepthBufferParams(bool depthTest = true, bool depthWrite = true, CompareFunction depthFunction = CMPF_LESS_EQUAL);
	void _setDepthBias(float constantBias, float slopeScaleBias) { mDepthBias = constantBias; (void) slopeScaleBias; }

	void _setColourBufferWriteEnabled(bool red, bool green, bool blue, bool alpha)
	{
		(void) red;
		(void) green;
		(void) blue;
		(void) alpha;
	}

	void setStencilState(const class StencilState& state) { (void) state; }
	void _setSurfaceParams(const ColourValue& ambient, const ColourValue& diffuse, const ColourValue& specular,
		const ColourValue& emissive, Real shininess, int vertexColourTracking);

	void _render(const RenderOperation& op);
	void _render(const RenderOperation& op, const class VertexDeclaration* declaration);

	void bindGpuProgramParameters(int type, const class GpuProgramParametersSharedPtr& params, int variability)
	{
		(void) type;
		(void) params;
		(void) variability;
	}

	void initialiseFromRenderSystemCapabilities(void* caps, RenderTarget* target) { (void) caps; (void) target; }

	void setScissorTest(bool enabled, size_t left = 0, size_t top = 0, size_t right = 0, size_t bottom = 0)
	{
		mScissorEnabled = enabled;
		(void) left;
		(void) top;
		(void) right;
		(void) bottom;
	}

	void clearFrameBuffer(unsigned int buffers, const ColourValue& colour = ColourValue::Black, Real depth = 1.0f, unsigned short stencil = 0);

	static const unsigned int FBT_COLOUR = 0x1;
	static const unsigned int FBT_DEPTH = 0x2;
	static const unsigned int FBT_STENCIL = 0x4;

	/** the wasm render system owns one GLDevice, set up when the root starts */
	static void _attachDevice(void* device);

private:
	String mName = "OpenRBX GL Render System";
	ConfigOptionMap mOptions;
	ColourValue mAmbient = ColourValue(0.5f, 0.5f, 0.5f);
	ColourValue mSurfaceAmbient = ColourValue(1, 1, 1);
	ColourValue mSurfaceDiffuse = ColourValue(1, 1, 1);
	ColourValue mSurfaceSpecular = ColourValue(0, 0, 0);
	ColourValue mSurfaceEmissive = ColourValue(0, 0, 0);
	Real mSurfaceShininess = 0.0f;
	int mVertexColourTracking = 0;
	Matrix4 mProjection = Matrix4::IDENTITY;
	Matrix4 mView = Matrix4::IDENTITY;
	Matrix4 mWorld = Matrix4::IDENTITY;
	Matrix4 mTextureMatrix[8];
	Viewport* mViewport = nullptr;
	Texture* mTextures[8] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
	bool mLightingEnabled = true;
	const class VertexDeclaration* mDeclaration = nullptr;
	int mCullingMode = 0;
	float mDepthBias = 0.0f;
	unsigned char mAlphaReject = 0;
	bool mScissorEnabled = false;
};

typedef std::vector<RenderSystem*> RenderSystemList;

} // namespace Ogre

#endif
