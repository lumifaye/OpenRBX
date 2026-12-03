#ifndef OGRE_SHADOWCASTER_H
#define OGRE_SHADOWCASTER_H

#include "OgreAxisAlignedBox.h"
#include "OgreMatrix4.h"
#include "OgrePrerequisites.h"
#include "OgreQuaternion.h"
#include "OgreRenderOperation.h"
#include "OgreVector3.h"

namespace Ogre {

class Camera;
class Light;

enum ShadowTechnique
{
	SHADOWTYPE_NONE = 0,
	SHADOWTYPE_TEXTURE_MODULATIVE = 1,
	SHADOWTYPE_STENCIL_ADDITIVE = 2,
	SHADOWTYPE_STENCIL_MODULATIVE = 3
};

/** base of everything the shadow pass can draw */
class Renderable
{
public:
	virtual ~Renderable() {}

	virtual void getRenderOperation(RenderOperation& op) = 0;
	virtual void getWorldTransforms(Matrix4* xform) const = 0;
	virtual const Quaternion& getWorldOrientation(void) const = 0;
	virtual const Vector3& getWorldPosition(void) const = 0;
	virtual Real getSquaredViewDepth(const Camera* cam) const = 0;
	virtual const AxisAlignedBox& getWorldBoundingBox(bool derive = false) const = 0;
	virtual bool isVisible(void) const { return true; }
	virtual unsigned short getNumWorldTransforms(void) const { return 1; }
};

class ShadowRenderable : public Renderable
{
public:
	~ShadowRenderable() override {}

	void getRenderOperation(RenderOperation& op) override { op = mRenderOp; }
	RenderOperation* getRenderOperationForUpdate(void) { return &mRenderOp; }

	const Quaternion& getWorldOrientation(void) const override { return mOrientation; }
	const Vector3& getWorldPosition(void) const override { return mPosition; }
	Real getSquaredViewDepth(const Camera* cam) const override { return 0.0f; }
	const AxisAlignedBox& getWorldBoundingBox(bool derive = false) const override
	{
		(void) derive;
		return mBounds;
	}

	ShadowRenderable* mLightCap = nullptr;

protected:
	RenderOperation mRenderOp;
	Quaternion mOrientation;
	Vector3 mPosition;
	AxisAlignedBox mBounds;
};

typedef std::vector<ShadowRenderable*> ShadowRenderableList;
typedef ShadowRenderableList::iterator ShadowRenderableListIterator;

class ShadowCaster
{
public:
	virtual ~ShadowCaster() {}

	virtual bool getCastShadows(void) const = 0;
	virtual EdgeData* getEdgeList(void) = 0;
	virtual bool hasEdgeList(void) = 0;
	virtual const AxisAlignedBox& getLightCapBounds(void) const = 0;
	virtual const AxisAlignedBox& getDarkCapBounds(const Light& light, Real dirLightExtrusionDist) const = 0;
	virtual ShadowRenderableListIterator getShadowVolumeRenderableIterator(ShadowTechnique shadowTechnique,
		const Light* light, HardwareIndexBufferSharedPtr* indexBuffer, bool extrudeVertices, Real extrusionDistance,
		unsigned long flags = 0) = 0;
	virtual Real getPointExtrusionDistance(const Light* l) const = 0;
};

} // namespace Ogre

#endif
