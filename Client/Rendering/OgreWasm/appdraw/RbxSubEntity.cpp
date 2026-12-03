#include "appdraw/RbxSubEntity.h"

#include "appdraw/VisualEngine.h"

#include <OgreCamera.h>
#include <OgreEntity.h>
#include <OgreSubMesh.h>

namespace Ogre {

RbxSubEntity::RbxSubEntity(Entity* parent) : SubEntity(parent, nullptr) {}

RbxSubEntity::RbxSubEntity(Entity* parent, SubMesh* subMesh, int lodIndex) : SubEntity(parent, subMesh)
{
	m_lodSubMeshes[0] = subMesh;
	m_lodIndex = lodIndex;
}

RbxSubEntity::~RbxSubEntity()
{
	for (size_t i = 0; i < m_shadowRenderables.size(); i++) {
		delete m_shadowRenderables[i];
	}
}

void RbxSubEntity::setSubMesh(SubMesh* subMesh)
{
	mSubMesh = subMesh;
	m_lodSubMeshes[0] = subMesh;
}

void RbxSubEntity::setMaterial(const MaterialPtr& material)
{
	mMaterial = material;
}

void RbxSubEntity::setLodSubMesh(int lodIndex, SubMesh* subMesh)
{
	if (lodIndex == 0) {
		mSubMesh = subMesh;
	}
	else if (lodIndex - 1 < (int) (sizeof(m_lodSubMeshes) / sizeof(m_lodSubMeshes[0]))) {
		m_lodSubMeshes[lodIndex - 1] = subMesh;
	}
}

SubMesh* RbxSubEntity::getLodSubMesh(int lodIndex)
{
	if (lodIndex == 0) {
		return mSubMesh;
	}
	if (lodIndex - 1 < (int) (sizeof(m_lodSubMeshes) / sizeof(m_lodSubMeshes[0]))) {
		return m_lodSubMeshes[lodIndex - 1];
	}
	return nullptr;
}

void RbxSubEntity::setLodIndex(int lodIndex)
{
	m_lodIndex = lodIndex;
}

void RbxSubEntity::getRenderOperation(RenderOperation& op)
{
	SubMesh* subMesh = getLodSubMesh(m_lodIndex);
	if (subMesh == nullptr) {
		subMesh = mSubMesh;
	}
	if (subMesh != nullptr) {
		subMesh->_getRenderOperation(op);
	}
}

void RbxSubEntity::getWorldTransforms(Matrix4* xform) const
{
	// the scene hands every chunk its own placement, and the shared mesh is
	// already relative to the centre of the set, so the transform is the whole
	// of where the chunk sits
	*xform = m_worldTransform;
}

const Quaternion& RbxSubEntity::getWorldOrientation(void) const
{
	if (!mOrientationValid) {
		mCachedOrientation.FromRotationMatrix(m_worldTransform.extract3x3Matrix());
		mOrientationValid = true;
	}
	return mCachedOrientation;
}

const Vector3& RbxSubEntity::getWorldPosition(void) const
{
	mCachedPosition = m_worldTransform.getTrans();
	return mCachedPosition;
}

Real RbxSubEntity::getSquaredViewDepth(const Camera* cam) const
{
	if (cam == nullptr) {
		return 0.0f;
	}

	Vector3 diff = m_worldTransform.getTrans() - cam->getDerivedPosition();
	return diff.squaredLength();
}

void RbxSubEntity::setRenderImportance(Real value)
{
	m_renderImportance = value;
}

Real RbxSubEntity::getRenderImportance(void) const
{
	return m_renderImportance;
}

bool RbxSubEntity::getCastShadows(void) const
{
	return m_castShadows;
}

EdgeData* RbxSubEntity::getEdgeList(void)
{
	return nullptr;
}

bool RbxSubEntity::hasEdgeList(void)
{
	return false;
}

const AxisAlignedBox& RbxSubEntity::getWorldBoundingBox(bool derive) const
{
	(void) derive;
	return getLightCapBounds();
}

const AxisAlignedBox& RbxSubEntity::getLightCapBounds(void) const
{
	static AxisAlignedBox bounds;
	bounds = AxisAlignedBox(Vector3::ZERO, Vector3::ZERO);
	return bounds;
}

const AxisAlignedBox& RbxSubEntity::getDarkCapBounds(const Light& light, Real dirLightExtrusionDist) const
{
	(void) light;
	(void) dirLightExtrusionDist;
	return getLightCapBounds();
}

ShadowRenderableListIterator RbxSubEntity::getShadowVolumeRenderableIterator(ShadowTechnique shadowTechnique,
	const Light* light, HardwareIndexBufferSharedPtr* indexBuffer, bool extrudeVertices, Real extrusionDistance,
	unsigned long flags)
{
	// the wasm device draws no stencil shadows, so the volume stays empty
	(void) shadowTechnique;
	(void) light;
	(void) indexBuffer;
	(void) extrudeVertices;
	(void) extrusionDistance;
	(void) flags;
	return ShadowRenderableListIterator();
}

Real RbxSubEntity::getPointExtrusionDistance(const Light* l) const
{
	(void) l;
	return 0.0f;
}

} // namespace Ogre
