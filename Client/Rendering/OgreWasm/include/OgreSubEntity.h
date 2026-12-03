#ifndef OGRE_SUBENTITY_H
#define OGRE_SUBENTITY_H

#include "OgreBlendMode.h"
#include "OgreColourValue.h"
#include "OgreMaterial.h"
#include "OgrePrerequisites.h"
#include "OgreRenderQueue.h"
#include "OgreShadowCaster.h"
#include "OgreSubMesh.h"

namespace Ogre {

class Entity;

/** a single renderable piece of an entity, which is also the shadow caster
    the 2007 shadow path works with */
class SubEntity : public Renderable, public ShadowCaster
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

	virtual void setVisible(bool visible) { mVisible = visible; }
	bool isVisible(void) const override { return mVisible; }
	virtual void setCastShadows(bool cast) { mCastShadows = cast; }
	bool getCastShadows(void) const override { return mCastShadows; }

	void setRenderQueueGroup(uint8 group) { mRenderQueueGroup = group; }
	uint8 getRenderQueueGroup(void) const { return mRenderQueueGroup; }

	/** renderable side, the wasm entity walks its own sub meshes instead */
	void getRenderOperation(RenderOperation& op) override { mSubMesh->_getRenderOperation(op); }
	void getWorldTransforms(Matrix4* xform) const override { (void) xform; }
	const Quaternion& getWorldOrientation(void) const override { return mOrientation; }
	const Vector3& getWorldPosition(void) const override { return mPosition; }
	Real getSquaredViewDepth(const Camera* cam) const override
	{
		(void) cam;
		return 0.0f;
	}
	const AxisAlignedBox& getWorldBoundingBox(bool derive = false) const override
	{
		(void) derive;
		return mBounds;
	}

	/** shadow caster side, the edge data stays empty until the shadow pass exists */
	EdgeData* getEdgeList(void) override { return nullptr; }
	bool hasEdgeList(void) override { return false; }
	const AxisAlignedBox& getLightCapBounds(void) const override { return mBounds; }
	const AxisAlignedBox& getDarkCapBounds(const Light& light, Real dirLightExtrusionDist) const override
	{
		(void) light;
		(void) dirLightExtrusionDist;
		return mBounds;
	}
	ShadowRenderableListIterator getShadowVolumeRenderableIterator(ShadowTechnique shadowTechnique, const Light* light,
		HardwareIndexBufferSharedPtr* indexBuffer, bool extrudeVertices, Real extrusionDistance,
		unsigned long flags = 0) override
	{
		(void) shadowTechnique;
		(void) light;
		(void) indexBuffer;
		(void) extrudeVertices;
		(void) extrusionDistance;
		(void) flags;
		return mShadowRenderables.begin();
	}
	Real getPointExtrusionDistance(const Light* l) const override
	{
		(void) l;
		return 0.0f;
	}

	void _updateRenderQueue(RenderQueue* queue)
	{
		if (mVisible) {
			queue->addRenderable((MovableObject*) mParentEntity, mRenderQueueGroup);
		}
	}

	const String& getMaterialNameForRender(void) const { return getMaterialName(); }

protected:
	Entity* mParentEntity = nullptr;
	SubMesh* mSubMesh = nullptr;
	String mMaterialName;
	MaterialPtr mMaterial;
	bool mVisible = true;
	bool mCastShadows = true;
	uint8 mRenderQueueGroup = RENDER_QUEUE_MAIN;
	Quaternion mOrientation;
	Vector3 mPosition;
	AxisAlignedBox mBounds;
	std::vector<ShadowRenderable*> mShadowRenderables;
};

} // namespace Ogre

#endif
