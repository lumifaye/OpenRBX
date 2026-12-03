#include "appdraw/RbxSceneNode.h"

#include <OgreCamera.h>
#include <OgreRenderQueue.h>

namespace Ogre {

static std::map<const SubMesh*, Sphere>* sSubMeshSpheres = nullptr;

RbxSceneNode::~RbxSceneNode()
{
	for (std::map<const SubMesh*, Matrix4*>::iterator it = m_subMeshTransforms.begin(); it != m_subMeshTransforms.end();
		 ++it) {
		delete it->second;
	}
	m_subMeshTransforms.clear();
}

void RbxSceneNode::_update(bool updateChildren, bool parentHasChanged)
{
	SceneNode::_update(updateChildren, parentHasChanged);
}

void RbxSceneNode::_updateBounds()
{
	SceneNode::_updateBounds();
}

void RbxSceneNode::_findVisibleObjects(Camera* cam, RenderQueue* queue, VisibleObjectsBoundsInfo* visibleBounds,
	bool includeChildren, bool displayNodes, bool onlyShadowCasters)
{
	SceneNode::_findVisibleObjects(cam, queue, visibleBounds, includeChildren, displayNodes, onlyShadowCasters);
}

void RbxSceneNode::setSubMeshTransform(SubMesh* subMesh, const Matrix4& transform)
{
	Matrix4*& stored = m_subMeshTransforms[subMesh];
	if (stored == nullptr) {
		stored = new Matrix4();
	}
	*stored = transform;
}

const Matrix4& RbxSceneNode::getSubMeshTransform(SubMesh* subMesh)
{
	static Matrix4 identity = Matrix4::IDENTITY;
	std::map<const SubMesh*, Matrix4*>::iterator found = m_subMeshTransforms.find(subMesh);
	if (found == m_subMeshTransforms.end() || found->second == nullptr) {
		return identity;
	}
	return *found->second;
}

bool RbxSceneNode::hasSubMeshTransform(SubMesh* subMesh) const
{
	return m_subMeshTransforms.find(subMesh) != m_subMeshTransforms.end();
}

void RbxSceneNode::setSubMeshSphere(SubMesh* subMesh, const Sphere& sphere)
{
	// the spheres live on the class, the desktop build shares them across all
	// rbx scene nodes so a submesh keeps its bounds when it changes parent
	if (sSubMeshSpheres == nullptr) {
		sSubMeshSpheres = new std::map<const SubMesh*, Sphere>();
	}
	(*sSubMeshSpheres)[subMesh] = sphere;
}

const Sphere& RbxSceneNode::getSubMeshSphere(SubMesh* subMesh)
{
	static Sphere fallback;
	if (sSubMeshSpheres == nullptr) {
		return fallback;
	}
	std::map<const SubMesh*, Sphere>::iterator found = sSubMeshSpheres->find(subMesh);
	if (found == sSubMeshSpheres->end()) {
		return fallback;
	}
	return found->second;
}

bool RbxSceneNode::hasSubMeshSphere(SubMesh* subMesh) const
{
	if (sSubMeshSpheres == nullptr) {
		return false;
	}
	return sSubMeshSpheres->find(subMesh) != sSubMeshSpheres->end();
}

bool RbxSceneNode::removeSubMeshSphere(SubMesh* subMesh)
{
	if (sSubMeshSpheres == nullptr) {
		return false;
	}
	return sSubMeshSpheres->erase(subMesh) > 0;
}

void RbxSceneNode::createSubMeshSpheres(void)
{
	if (sSubMeshSpheres == nullptr) {
		sSubMeshSpheres = new std::map<const SubMesh*, Sphere>();
	}
}

} // namespace Ogre
