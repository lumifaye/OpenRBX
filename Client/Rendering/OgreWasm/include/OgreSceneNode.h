#ifndef OGRE_SCENENODE_H
#define OGRE_SCENENODE_H

#include "OgreAxisAlignedBox.h"
#include "OgreMath.h"
#include "OgreMatrix4.h"
#include "OgreQuaternion.h"
#include "OgrePrerequisites.h"
#include "OgreVector3.h"

namespace Ogre {

class SceneManager;
class MovableObject;
class Camera;
class RenderQueue;
class SubMesh;

/** bounds of everything a camera saw this frame, filled while rendering */
class VisibleObjectsBoundsInfo
{
public:
	void reset()
	{
		mAABB.setNull();
	}

	void merge(const AxisAlignedBox& box, const Sphere& sphere, const Camera* camera)
	{
		(void) sphere;
		(void) camera;
		mAABB.merge(box);
	}

	AxisAlignedBox mAABB;
};

class SceneNode
{
public:
	typedef std::map<String, MovableObject*> ObjectMap;
	typedef std::map<String, SceneNode*> ChildNodeMap;

	SceneNode(SceneManager* creator, const String& name) : mCreator(creator), mName(name) {}
	virtual ~SceneNode() {}

	const String& getName(void) const { return mName; }
	SceneManager* getCreator(void) const { return mCreator; }
	virtual SceneNode* getParentSceneNode(void) const { return mParent; }

	virtual void _update(bool updateChildren, bool parentHasChanged)
	{
		(void) updateChildren;
		(void) parentHasChanged;
	}

	virtual void _updateBounds() {}

	virtual void _findVisibleObjects(Camera* cam, RenderQueue* queue, VisibleObjectsBoundsInfo* visibleBounds,
		bool includeChildren = true, bool displayNodes = false, bool onlyShadowCasters = false)
	{
		(void) cam;
		(void) queue;
		(void) visibleBounds;
		(void) includeChildren;
		(void) displayNodes;
		(void) onlyShadowCasters;
	}

	SceneNode* createChildSceneNode(const Vector3& translate = Vector3::ZERO, const Quaternion& rotate = Quaternion::IDENTITY)
	{
		SceneNode* child = new SceneNode(mCreator, mName + "_child" + std::to_string(mChildren.size()));
		child->mParent = this;
		child->setPosition(translate);
		child->setOrientation(rotate);
		mChildren[child->mName] = child;
		return child;
	}

	SceneNode* createChildSceneNode(const String& name, const Vector3& translate = Vector3::ZERO)
	{
		SceneNode* child = new SceneNode(mCreator, name);
		child->mParent = this;
		child->setPosition(translate);
		mChildren[name] = child;
		return child;
	}

	void addChild(SceneNode* child)
	{
		child->mParent = this;
		mChildren[child->mName] = child;
	}

	virtual void removeChild(const String& name)
	{
		ChildNodeMap::iterator found = mChildren.find(name);
		if (found == mChildren.end()) {
			return;
		}
		SceneNode* child = found->second;
		mChildren.erase(found);
		child->mParent = nullptr;
		delete child;
	}

	void removeChild(SceneNode* child)
	{
		if (child != nullptr) {
			removeChild(child->getName());
		}
	}

	void removeAllChildren(void) {} // wasm scene graph owns its children while the page runs

	void setPosition(const Vector3& position) { mPosition = position; }
	void setPosition(Real x, Real y, Real z) { mPosition = Vector3(x, y, z); }
	const Vector3& getPosition(void) const { return mPosition; }
	void translate(const Vector3& d, int transformSpace = 0)
	{
		(void) transformSpace;
		mPosition += d;
	}

	void setOrientation(const Quaternion& orientation) { mOrientation = orientation; }
	const Quaternion& getOrientation(void) const { return mOrientation; }
	void setScale(const Vector3& scale) { mScale = scale; }
	const Vector3& getScale(void) const { return mScale; }

	const Vector3& getDerivedPosition(void) const { return mDerivedPosition; }
	const Quaternion& getDerivedOrientation(void) const { return mDerivedOrientation; }
	const Vector3& getDerivedScale(void) const { return mDerivedScale; }

	void attachObject(MovableObject* obj) { mObjects[obj->getName()] = obj; mObjectOrder.push_back(obj); }
	void detachObject(MovableObject* obj)
	{
		(void) obj;
	}
	void detachAllObjects()
	{
		mObjects.clear();
		mObjectOrder.clear();
	}

	ObjectMap::iterator getAttachedObjectIterator() { return mObjects.begin(); }
	ObjectMap* getAttachedObjects() { return &mObjects; }
	MovableObject* getAttachedObject(const String& name)
	{
		ObjectMap::iterator found = mObjects.find(name);
		return found == mObjects.end() ? nullptr : found->second;
	}

	unsigned short numAttachedObjects(void) const { return (unsigned short) mObjectOrder.size(); }
	MovableObject* getAttachedObject(unsigned short index)
	{
		return index < mObjectOrder.size() ? mObjectOrder[index] : nullptr;
	}

	const std::vector<MovableObject*>& attachedObjects(void) const { return mObjectOrder; }
	const ChildNodeMap& getChildren(void) const { return mChildren; }

	void setVisible(bool visible) { mVisible = visible; }
	bool isVisible(void) const { return mVisible; }
	void setShowBoundingBox(bool show) { (void) show; }
	bool getShowBoundingBox(void) const { return false; }

	AxisAlignedBox _getWorldAABB(void) const { return mWorldAABB; }
	const Matrix4& _getFullTransform(void) const { return mFullTransform; }

	void setInheritOrientation(bool inherit) { mInheritOrientation = inherit; }
	void setInheritScale(bool inherit) { mInheritScale = inherit; }

	void _notifyMoved(void) {}
	void needUpdate(void) {}

protected:
	SceneManager* mCreator = nullptr;
	String mName;
	SceneNode* mParent = nullptr;
	ObjectMap mObjects;
	std::vector<MovableObject*> mObjectOrder;
	ChildNodeMap mChildren;
	Vector3 mPosition = Vector3::ZERO;
	Quaternion mOrientation = Quaternion::IDENTITY;
	Vector3 mScale = Vector3::UNIT_SCALE;
	Vector3 mDerivedPosition = Vector3::ZERO;
	Quaternion mDerivedOrientation = Quaternion::IDENTITY;
	Vector3 mDerivedScale = Vector3::UNIT_SCALE;
	AxisAlignedBox mWorldAABB;
	Matrix4 mFullTransform = Matrix4::IDENTITY;
	bool mVisible = true;
	bool mInheritOrientation = true;
	bool mInheritScale = true;
	bool mShowBoundingBox = false;
};

} // namespace Ogre

#endif
