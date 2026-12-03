#ifndef OGRE_ENTITY_H
#define OGRE_ENTITY_H

#include "OgreAxisAlignedBox.h"
#include "OgreMesh.h"
#include "OgreMovableObject.h"
#include "OgrePrerequisites.h"
#include "OgreSubEntity.h"

namespace Ogre {

class Entity : public MovableObject
{
public:
	typedef std::vector<SubEntity*> SubEntityList;

	Entity(SceneManager* creator, const MeshPtr& mesh, const String& name)
		: mCreator(creator), mMesh(mesh)
	{
		mName = name;
		buildSubEntities();
	}

	~Entity() override
	{
		for (size_t i = 0; i < mSubEntities.size(); i++) {
			delete mSubEntities[i];
		}
	}

	const MeshPtr& getMesh(void) const { return mMesh; }

protected:
	/** replaces the sub entity list, which RbxEntity rebuilds with its own */
	void clearBaseSubEntities(void)
	{
		mSubEntities.clear();
	}

	void setMeshPtr(const MeshPtr& mesh) { mMesh = mesh; }

	SubEntityList& baseSubEntities(void) { return mSubEntities; }

public:
	const String& getMeshName(void) const { return mMesh->getName(); }

	void setMaterialName(const String& name) { mMaterialName = name; }
	const String& getMaterialName(void) const { return mMaterialName; }

	void setMaterial(const MaterialPtr& material) { mMaterial = material; }

	SubEntity* getSubEntity(unsigned int index) { return index < mSubEntities.size() ? mSubEntities[index] : nullptr; }
	const SubEntity* getSubEntity(unsigned int index) const { return index < mSubEntities.size() ? mSubEntities[index] : nullptr; }
	unsigned int getNumSubEntities(void) const { return (unsigned int) mSubEntities.size(); }

	SubEntity* getSubEntity(const String& name)
	{
		for (size_t i = 0; i < mSubEntities.size(); i++) {
			if (mSubEntities[i]->getMaterialName() == name) {
				return mSubEntities[i];
			}
		}
		return nullptr;
	}

	void setCastShadows(bool enabled)
	{
		mCastShadows = enabled;
		for (size_t i = 0; i < mSubEntities.size(); i++) {
			mSubEntities[i]->setCastShadows(enabled);
		}
	}

	void setVisible(bool visible)
	{
		mVisible = visible;
		for (size_t i = 0; i < mSubEntities.size(); i++) {
			mSubEntities[i]->setVisible(visible);
		}
	}

	void _updateRenderQueue(RenderQueue* queue) override
	{
		for (size_t i = 0; i < mSubEntities.size(); i++) {
			mSubEntities[i]->_updateRenderQueue(queue);
		}
	}

	const AxisAlignedBox& getBoundingBox(void) const override { return mMesh->getBounds(); }
	const AxisAlignedBox& getWorldBoundingBox(bool derive = false) const override
	{
		(void) derive;
		return mMesh->getBounds();
	}
	Real getBoundingRadius(void) const override { return mMesh->getBoundingSphereRadius(); }

	const String& getMovableType(void) const override
	{
		static String s = "Entity";
		return s;
	}

	SceneManager* getCreator(void) const { return mCreator; }

private:
	void buildSubEntities(void)
	{
		const Mesh& mesh = *mMesh;
		for (unsigned short i = 0; i < mesh.getNumSubMeshes(); i++) {
			SubMesh* subMesh = mesh.getSubMesh(i);
			mSubEntities.push_back(new SubEntity(this, subMesh));
		}
	}

	SceneManager* mCreator = nullptr;
	MeshPtr mMesh;
	SubEntityList mSubEntities;
	String mMaterialName;
	MaterialPtr mMaterial;
};

typedef std::vector<Entity*> EntityList;

} // namespace Ogre

#endif
