#ifndef OGRE_MOVABLEOBJECT_H
#define OGRE_MOVABLEOBJECT_H

#include "OgreAxisAlignedBox.h"
#include "OgrePrerequisites.h"
#include "OgreQuaternion.h"
#include "OgreMovableObjectFactory.h"
#include "OgreVector3.h"
#include "OgreSphere.h"

namespace Ogre {

class Camera;
class Light;
class SceneNode;
class RenderQueue;
class ShadowCaster;

class MovableObject
{
public:
	MovableObject() {}
	virtual ~MovableObject() {}

	virtual const String& getName(void) const { return mName; }
	virtual void setVisible(bool visible) { mVisible = visible; }
	virtual bool isVisible(void) const { return mVisible; }
	virtual bool getCastShadows(void) const { return mCastShadows; }

	virtual void _notifyCurrentCamera(Camera* cam) { (void) cam; }
	virtual void _updateRenderQueue(RenderQueue* queue) { (void) queue; }

	virtual const AxisAlignedBox& getWorldBoundingBox(bool derive = false) const { (void) derive; return mWorldAABB; }
	virtual const Sphere& getWorldBoundingSphere(bool derive = false) const { (void) derive; return mWorldBoundingSphere; }
	virtual const AxisAlignedBox& getBoundingBox(void) const { return mWorldAABB; }
	virtual Real getBoundingRadius(void) const { return 0.0f; }

	virtual void setQueryFlags(uint32 flags) { (void) flags; }
	virtual void addQueryFlags(uint32 flags) { (void) flags; }
	virtual void removeQueryFlags(uint32 flags) { (void) flags; }
	virtual uint32 getQueryFlags(void) const { return 1; }

	virtual void setRenderQueueGroup(uint8 queueID) { mRenderQueueID = queueID; }
	virtual uint8 getRenderQueueGroup(void) const { return mRenderQueueID; }

	virtual const String& getMovableType(void) const { static String s = "MovableObject"; return s; }
	virtual const Vector3& getDerivedPosition(void) const { static Vector3 p; return p; }

	virtual void _notifyAttached(SceneNode* parent, bool isTagPoint = false)
	{
		(void) isTagPoint;
		mParentNode = parent;
	}

	/** the factory path names an instance after it is built */
	void setFactoryName(const String& name) { mName = name; }

	SceneNode* getParentNode(void) const { return mParentNode; }
	virtual void setCastShadows(bool enabled) { mCastShadows = enabled; }

	SceneNode* mParentNode = nullptr;
	AxisAlignedBox mWorldAABB;
	Sphere mWorldBoundingSphere;

protected:
	String mName;
	bool mVisible = true;
	bool mCastShadows = true;
	uint8 mRenderQueueID = 100;
	bool mRenderQueueIDSet = false;
};

} // namespace Ogre

#endif
