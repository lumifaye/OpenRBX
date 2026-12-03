#ifndef OGRE_PASS_H
#define OGRE_PASS_H

#include "OgreBlendMode.h"
#include "OgreColourValue.h"
#include "OgrePrerequisites.h"
#include "OgreTextureUnitState.h"

namespace Ogre {

class Technique;

class Pass
{
public:
	Pass(Technique* parent = nullptr) : mParent(parent) {}

	unsigned short getIndex(void) const { return mIndex; }
	Technique* getParent(void) const { return mParent; }

	void setAmbient(Real red, Real green, Real blue) { mAmbient = ColourValue(red, green, blue); }
	void setAmbient(const ColourValue& ambient) { mAmbient = ambient; }
	void setDiffuse(Real red, Real green, Real blue, Real alpha) { mDiffuse = ColourValue(red, green, blue, alpha); }
	void setDiffuse(const ColourValue& diffuse) { mDiffuse = diffuse; }
	void setSpecular(Real red, Real green, Real blue, Real alpha) { mSpecular = ColourValue(red, green, blue, alpha); }
	void setSpecular(const ColourValue& specular) { mSpecular = specular; }
	void setShininess(Real val) { mShininess = val; }
	void setSelfIllumination(Real red, Real green, Real blue) { mSelfIllumination = ColourValue(red, green, blue); }
	void setEmissive(Real red, Real green, Real blue) { setSelfIllumination(red, green, blue); }

	const ColourValue& getAmbient(void) const { return mAmbient; }
	const ColourValue& getDiffuse(void) const { return mDiffuse; }
	const ColourValue& getSpecular(void) const { return mSpecular; }
	Real getShininess(void) const { return mShininess; }

	void setSceneBlending(SceneBlendType sbt) { mSourceBlend = SBF_SOURCE_ALPHA; mDestBlend = SBF_ONE_MINUS_SOURCE_ALPHA; mBlendEquation = SBO_ADD; mExplicitBlend = true; (void) sbt; }
	void setSceneBlending(SceneBlendFactor sourceFactor, SceneBlendFactor destFactor, SceneBlendOperation op = SBO_ADD)
	{
		mSourceBlend = sourceFactor;
		mDestBlend = destFactor;
		mBlendEquation = op;
		mExplicitBlend = true;
	}

	SceneBlendFactor getSourceBlendFactor(void) const { return mSourceBlend; }
	SceneBlendFactor getDestBlendFactor(void) const { return mDestBlend; }
	SceneBlendOperation getBlendOperation(void) const { return mBlendEquation; }
	bool isTransparent(void) const { return mSourceBlend != SBF_ONE || mDestBlend != SBF_ZERO; }

	void setDepthCheckEnabled(bool enabled) { mDepthCheck = enabled; }
	void setDepthWriteEnabled(bool enabled) { mDepthWrite = enabled; }
	bool getDepthCheckEnabled(void) const { return mDepthCheck; }
	bool getDepthWriteEnabled(void) const { return mDepthWrite; }
	void setDepthFunction(CompareFunction func) { mDepthFunc = func; }
	void setDepthBias(float constantBias, float slopeScaleBias = 0.0f)
	{
		mDepthBiasConstant = constantBias;
		mDepthBiasSlope = slopeScaleBias;
	}

	void setColourWriteEnabled(bool enabled) { mColourWrite = enabled; }
	bool getColourWriteEnabled(void) const { return mColourWrite; }
	void setCullingMode(CullingMode mode) { mCullMode = mode; }
	CullingMode getCullingMode(void) const { return mCullMode; }
	void setManualCullingMode(ManualCullingMode mode) { mManualCullMode = mode; }
	ManualCullingMode getManualCullingMode(void) const { return mManualCullMode; }
	void setLightingEnabled(bool enabled) { mLighting = enabled; }
	bool getLightingEnabled(void) const { return mLighting; }
	void setAlphaRejectSettings(CompareFunction func, unsigned char value) { mAlphaFunc = func; mAlphaReject = value; }
	CompareFunction getAlphaRejectFunction(void) const { return mAlphaFunc; }
	unsigned char getAlphaRejectValue(void) const { return mAlphaReject; }
	void setFogOverride(bool override) { (void) override; }
	void setFog(bool enabled, const ColourValue& colour, Real density, Real start, Real end)
	{
		(void) enabled;
		(void) colour;
		(void) density;
		(void) start;
		(void) end;
	}
	void setMaxSimultaneousLights(unsigned short maxLights) { mMaxLights = maxLights; }
	unsigned short getMaxSimultaneousLights(void) const { return mMaxLights; }
	void setIteratePerLight(bool enabled, bool onlyForOneLightType = true, int lightType = 1)
	{
		(void) enabled;
		(void) onlyForOneLightType;
		(void) lightType;
	}
	void setStartLight(unsigned short startLight) { mStartLight = startLight; }
	unsigned short getStartLight(void) const { return mStartLight; }

	unsigned short getNumTextureUnitStates(void) const { return (unsigned short) mTextureUnitStates.size(); }
	TextureUnitState* getTextureUnitState(unsigned short index)
	{
		return index < mTextureUnitStates.size() ? mTextureUnitStates[index] : nullptr;
	}
	const TextureUnitState* getTextureUnitState(unsigned short index) const
	{
		return index < mTextureUnitStates.size() ? mTextureUnitStates[index] : nullptr;
	}
	TextureUnitState* createTextureUnitState()
	{
		mTextureUnitStates.push_back(new TextureUnitState());
		return mTextureUnitStates.back();
	}
	TextureUnitState* createTextureUnitState(const String& textureName, unsigned short texCoordSet = 0)
	{
		(void) texCoordSet;
		mTextureUnitStates.push_back(new TextureUnitState(textureName));
		return mTextureUnitStates.back();
	}
	~Pass()
	{
		for (size_t i = 0; i < mTextureUnitStates.size(); i++) {
			delete mTextureUnitStates[i];
		}
	}

	unsigned short mIndex = 0;
	Technique* mParent = nullptr;

private:
	ColourValue mAmbient = ColourValue(1, 0, 0); // ogre's default ambient is red, the client always overwrites it
	ColourValue mDiffuse = ColourValue(1, 1, 1);
	ColourValue mSpecular = ColourValue(0, 0, 0);
	ColourValue mSelfIllumination = ColourValue(0, 0, 0);
	Real mShininess = 0.0f;
	SceneBlendFactor mSourceBlend = SBF_ONE;
	SceneBlendFactor mDestBlend = SBF_ZERO;
	SceneBlendOperation mBlendEquation = SBO_ADD;
	bool mExplicitBlend = false;
	bool mDepthCheck = true;
	bool mDepthWrite = true;
	CompareFunction mDepthFunc = CMPF_LESS_EQUAL;
	float mDepthBiasConstant = 0.0f;
	float mDepthBiasSlope = 0.0f;
	bool mColourWrite = true;
	CullingMode mCullMode = CULL_CLOCKWISE;
	ManualCullingMode mManualCullMode = MANUAL_CULL_BACK;
	bool mLighting = true;
	CompareFunction mAlphaFunc = CMPF_ALWAYS_PASS;
	unsigned char mAlphaReject = 0;
	unsigned short mMaxLights = 8;
	unsigned short mStartLight = 0;
	std::vector<TextureUnitState*> mTextureUnitStates;
};

} // namespace Ogre

#endif
