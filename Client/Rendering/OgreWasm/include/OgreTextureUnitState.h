#ifndef OGRE_TEXTUREUNITSTATE_H
#define OGRE_TEXTUREUNITSTATE_H

#include "OgrePrerequisites.h"
#include "OgreColourValue.h"

namespace Ogre {

enum TextureType
{
	TEX_TYPE_1D = 1,
	TEX_TYPE_2D,
	TEX_TYPE_3D,
	TEX_TYPE_CUBE_MAP,
	TEX_TYPE_2D_RECT
};

enum TextureAddressingMode
{
	TAM_WRAP,
	TAM_MIRROR,
	TAM_CLAMP,
	TAM_BORDER,
	TAM_UNKNOWN
};

enum FilterOptions
{
	FO_NONE,
	FO_POINT,
	FO_LINEAR,
	FO_ANISOTROPIC
};

enum LayerBlendOperation
{
	LBO_REPLACE,
	LBO_ADD,
	LBO_MODULATE,
	LBO_SUBTRACT,
	LBO_BLEND_TEXTURE_ALPHA,
	LBO_BLEND_CURRENT_ALPHA,
	LBO_BLEND_MANUAL,
	LBO_SOURCE1,
	LBO_SOURCE2
};

enum LayerBlendSource
{
	LBS_CURRENT,
	LBS_TEXTURE,
	LBS_DIFFUSE,
	LBS_SPECULAR,
	LBS_MANUAL
};

enum LayerBlendOperationEx
{
	LBX_SOURCE1,
	LBX_SOURCE2,
	LBX_MODULATE,
	LBX_MODULATE_X2,
	LBX_MODULATE_X4,
	LBX_ADD,
	LBX_ADD_SIGNED,
	LBX_ADD_SMOOTH,
	LBX_SUBTRACT,
	LBX_BLEND_DIFFUSE_ALPHA,
	LBX_BLEND_TEXTURE_ALPHA,
	LBX_BLEND_CURRENT_ALPHA,
	LBX_BLEND_MANUAL,
	LBX_DOTPRODUCT,
	LBX_BLEND_DIFFUSE_COLOUR
};

enum EnvMapType
{
	ENV_PLANAR,
	ENV_CURVED,
	ENV_REFLECTION,
	ENV_NORMAL
};

class TextureUnitState
{
public:
	static const EnvMapType ENV_CURVED = ::Ogre::ENV_CURVED;
	static const EnvMapType ENV_PLANAR = ::Ogre::ENV_PLANAR;
	static const EnvMapType ENV_REFLECTION = ::Ogre::ENV_REFLECTION;
	static const EnvMapType ENV_NORMAL = ::Ogre::ENV_NORMAL;
	static const TextureAddressingMode TAM_WRAP = ::Ogre::TAM_WRAP;
	static const TextureAddressingMode TAM_CLAMP = ::Ogre::TAM_CLAMP;
	static const TextureAddressingMode TAM_MIRROR = ::Ogre::TAM_MIRROR;
	static const TextureAddressingMode TAM_BORDER = ::Ogre::TAM_BORDER;
	struct UVWAddressingMode
	{
		TextureAddressingMode u = TAM_WRAP;
		TextureAddressingMode v = TAM_WRAP;
		TextureAddressingMode w = TAM_WRAP;
	};

	TextureUnitState() = default;
	explicit TextureUnitState(const String& textureName) : mTextureName(textureName) {}

	void setTextureName(const String& name, TextureType ttype = TEX_TYPE_2D)
	{
		mTextureName = name;
		mTextureType = ttype;
	}

	const String& getTextureName(void) const { return mTextureName; }
	void setTextureFiltering(FilterOptions minFilter, FilterOptions magFilter, FilterOptions mipFilter)
	{
		mMinFilter = minFilter;
		mMagFilter = magFilter;
		mMipFilter = mipFilter;
	}
	void setTextureFiltering(FilterOptions filter) { setTextureFiltering(filter, filter, filter); }
	void setTextureAddressingMode(TextureAddressingMode u, TextureAddressingMode v, TextureAddressingMode w)
	{
		mAddressU = u;
		mAddressV = v;
		mAddressW = w;
	}
	void setTextureAddressingMode(TextureAddressingMode mode) { setTextureAddressingMode(mode, mode, mode); }
	void setTextureBorderColour(const ColourValue& colour) { mBorderColour = colour; }
	void setColourOperation(LayerBlendOperation op) { mColourOperation = op; }
	void setColourOperationEx(LayerBlendOperationEx op, LayerBlendSource source1 = LBS_TEXTURE,
		LayerBlendSource source2 = LBS_CURRENT, const ColourValue& arg = ColourValue::White,
		Real manualBlend = 0.0f)
	{
		mColourOperationEx = op;
		mColourBlendSource1 = source1;
		mColourBlendSource2 = source2;
		mColourBlendArg = arg;
		mColourBlendManual = manualBlend;
	}
	void setEnvironmentMap(bool enable, EnvMapType envMapType = ENV_CURVED)
	{
		mEnvironmentMap = enable;
		mEnvMapType = envMapType;
	}
	void setColourScale(Real scale) { (void) scale; }
	void setAlphaOperation(LayerBlendOperationEx op, LayerBlendSource source1 = LBS_TEXTURE,
		LayerBlendSource source2 = LBS_CURRENT, Real arg = 1.0f)
	{
		(void) op;
		(void) source1;
		(void) source2;
		(void) arg;
	}
	void setScrollAnimation(Real uSpeed, Real vSpeed) { (void) uSpeed; (void) vSpeed; }
	void setTransformAnimation(int waveType, Real base, Real frequency, Real phase, Real amplitude) { (void) waveType; (void) base; (void) frequency; (void) phase; (void) amplitude; }
	void setRotateAnimation(Real speed) { (void) speed; }

	String mTextureName;
	TextureType mTextureType = TEX_TYPE_2D;
	FilterOptions mMinFilter = FO_LINEAR;
	FilterOptions mMagFilter = FO_LINEAR;
	FilterOptions mMipFilter = FO_LINEAR;
	TextureAddressingMode mAddressU = TAM_WRAP;
	TextureAddressingMode mAddressV = TAM_WRAP;
	TextureAddressingMode mAddressW = TAM_WRAP;
	ColourValue mBorderColour = ColourValue::Black;
	LayerBlendOperation mColourOperation = LBO_MODULATE;
	LayerBlendOperationEx mColourOperationEx = LBX_MODULATE;
	LayerBlendSource mColourBlendSource1 = LBS_TEXTURE;
	LayerBlendSource mColourBlendSource2 = LBS_CURRENT;
	ColourValue mColourBlendArg = ColourValue::White;
	Real mColourBlendManual = 0.0f;
	bool mEnvironmentMap = false;
	EnvMapType mEnvMapType = ENV_CURVED;
};

} // namespace Ogre

#endif
