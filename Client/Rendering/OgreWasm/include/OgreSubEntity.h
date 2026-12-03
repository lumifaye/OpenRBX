#ifndef OGRE_SUBENTITY_H
#define OGRE_SUBENTITY_H

#include "OgreBlendMode.h"
#include "OgreColourValue.h"
#include "OgreMaterial.h"
#include "OgrePrerequisites.h"
#include "OgreRenderQueue.h"
#include "OgreSubMesh.h"

namespace Ogre {

class Entity;

class SubEntity
{
public:
	SubEntity(Entity* parent, SubMesh* subMesh) : mParentEntity(parent), mSubMesh(subMesh) {}

	Entity* getParent(void) const { return mParentEntity; }
	SubMesh* getSubMesh(void) const { return mSubMesh; }

	void setMaterialName(const String& name)
	{
		mMaterialName = name;
		mMaterial.setNull();
	}

	const String& getMaterialName(void) const
	{
		if (!mMaterial.isNull()) {
			return mMaterial->getName();
		}
		return mSubMesh->getMaterialName();
	}

	bool isMaterialNameSet(void) const { return !mMaterialName.empty() || mSubMesh->isMatInitialised(); }

	void setMaterial(const MaterialPtr& material) { mMaterial = material; }
	const MaterialPtr& getMaterial(void) const { return mMaterial; }

	void setVisible(bool visible) { mVisible = visible; }
	bool isVisible(void) const { return mVisible; }
	void setCastShadows(bool cast) { mCastShadows = cast; }
	bool getCastShadows(void) const { return mCastShadows; }

	void setRenderQueueGroup(uint8 group) { mRenderQueueGroup = group; }
	uint8 getRenderQueueGroup(void) const { return mRenderQueueGroup; }

	/** same shape RenderLibNew expects: material name plus a plain sub mesh */
	void _updateRenderQueue(RenderQueue* queue)
	{
		if (mVisible) {
			queue->addRenderable((MovableObject*) mParentEntity, mRenderQueueGroup);
		}
	}

	const String& getMaterialNameForRender(void) const { return getMaterialName(); }

private:
	Entity* mParentEntity = nullptr;
	SubMesh* mSubMesh = nullptr;
	String mMaterialName;
	MaterialPtr mMaterial;
	bool mVisible = true;
	bool mCastShadows = true;
	uint8 mRenderQueueGroup = RENDER_QUEUE_MAIN;
};

} // namespace Ogre

#endif
