#ifndef OGRE_MATERIAL_H
#define OGRE_MATERIAL_H

#include "OgreBlendMode.h"
#include "OgreColourValue.h"
#include "OgrePrerequisites.h"
#include "OgreResource.h"
#include "OgreSharedPtr.h"
#include "OgreTechnique.h"

namespace Ogre {

class Material;

typedef SharedPtr<Material> MaterialPtr;

class Material : public Resource
{
public:
	Material(const String& name, const String& group) : Resource(name, group) { mTechniques.push_back(new Technique()); }
	~Material() override
	{
		for (size_t i = 0; i < mTechniques.size(); i++) {
			delete mTechniques[i];
		}
	}

	Technique* getTechnique(unsigned short index)
	{
		return index < mTechniques.size() ? mTechniques[index] : nullptr;
	}

	const Technique* getTechnique(unsigned short index) const
	{
		return index < mTechniques.size() ? mTechniques[index] : nullptr;
	}

	unsigned short getNumTechniques(void) const { return (unsigned short) mTechniques.size(); }

	Technique* createTechnique()
	{
		Technique* technique = new Technique();
		mTechniques.push_back(technique);
		return technique;
	}

	Technique* getBestTechnique(unsigned short lodIndex = 0, const void* renderable = nullptr)
	{
		(void) lodIndex;
		(void) renderable;
		return getTechnique(0);
	}
	const Technique* getBestTechnique(unsigned short lodIndex = 0, const void* renderable = nullptr) const
	{
		(void) lodIndex;
		(void) renderable;
		return getTechnique(0);
	}

	void setAmbient(Real red, Real green, Real blue) { getTechnique(0)->getPass(0)->setAmbient(red, green, blue); }
	void setDiffuse(Real red, Real green, Real blue, Real alpha) { getTechnique(0)->getPass(0)->setDiffuse(red, green, blue, alpha); }
	void setSpecular(Real red, Real green, Real blue, Real alpha) { getTechnique(0)->getPass(0)->setSpecular(red, green, blue, alpha); }
	void setShininess(Real val) { getTechnique(0)->getPass(0)->setShininess(val); }
	void setSelfIllumination(Real red, Real green, Real blue) { getTechnique(0)->getPass(0)->setSelfIllumination(red, green, blue); }
	void setSceneBlending(SceneBlendType sbt) { getTechnique(0)->getPass(0)->setSceneBlending(sbt); }
	void setSceneBlending(SceneBlendFactor sourceFactor, SceneBlendFactor destFactor) { getTechnique(0)->getPass(0)->setSceneBlending(sourceFactor, destFactor); }
	void setDepthWriteEnabled(bool enabled) { getTechnique(0)->getPass(0)->setDepthWriteEnabled(enabled); }
	void setLightingEnabled(bool enabled) { getTechnique(0)->getPass(0)->setLightingEnabled(enabled); }

private:
	std::vector<Technique*> mTechniques;
};

} // namespace Ogre

#endif
