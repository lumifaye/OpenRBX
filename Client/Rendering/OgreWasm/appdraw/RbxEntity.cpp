#include "appdraw/RbxEntity.h"

#include "appdraw/RbxSceneNode.h"
#include "appdraw/RbxSubEntity.h"

#include <OgreCamera.h>
#include <OgreLogManager.h>
#include <OgreMesh.h>
#include <OgreRenderQueue.h>
#include <OgreSubMesh.h>
#include <algorithm>

namespace Ogre {

String RbxEntityFactory::FACTORY_TYPE_NAME = "RbxEntity";

RbxEntity::RbxEntity() : Entity(nullptr, MeshPtr(), "rbxentity") {}

RbxEntity::~RbxEntity()
{
	clearBaseSubEntities();
	for (size_t i = 0; i < mRbxSubEntities.size(); i++) {
		delete mRbxSubEntities[i];
	}
	mRbxSubEntities.clear();
	m_subEntityStates.clear();
}

void RbxEntity::setFrameRateManager(VisualEngine::FrameRateManager* frameRateManager)
{
	m_frameRateManager = frameRateManager;
}

void RbxEntity::setMesh(MeshPtr mesh)
{
	setMeshPtr(mesh);

	// the shared mesh changes whenever the scene does, so the sub entities are
	// rebuilt against it rather than kept from the last one
	clearBaseSubEntities();
	for (size_t i = 0; i < mRbxSubEntities.size(); i++) {
		delete mRbxSubEntities[i];
	}
	mRbxSubEntities.clear();

	if (getMesh().isNull()) {
		return;
	}

	for (unsigned short i = 0; i < getMesh()->getNumSubMeshes(); i++) {
		SubMesh* subMesh = getMesh()->getSubMesh(i);
		if (subMesh != nullptr && subMesh->getMaterialName().empty()) {
			subMesh->setMaterialName("BaseWhite");
		}
	}
}

RbxSubEntity* RbxEntity::createSubEntity(SubMesh* subMesh, int lodIndex)
{
	RbxSubEntity* entity = new RbxSubEntity(this, subMesh, lodIndex);
	mRbxSubEntities.push_back(entity);
	baseSubEntities().push_back(entity);
	m_subEntityStates.push_back(0);
	return entity;
}

void RbxEntity::addSubEntity(RbxSubEntity* subEntity)
{
	mRbxSubEntities.push_back(subEntity);
	baseSubEntities().push_back(subEntity);
	m_subEntityStates.push_back(0);
}

void RbxEntity::removeSubEntity(RbxSubEntity* subEntity)
{
	for (size_t i = 0; i < mRbxSubEntities.size(); i++) {
		if (mRbxSubEntities[i] == subEntity) {
			mRbxSubEntities.erase(mRbxSubEntities.begin() + i);
			break;
		}
	}

	SubEntityList& base = baseSubEntities();
	for (size_t i = 0; i < base.size(); i++) {
		if (base[i] == subEntity) {
			base.erase(base.begin() + i);
			break;
		}
	}

	delete subEntity;
}

void RbxEntity::clearSubEntities()
{
	for (size_t i = 0; i < mRbxSubEntities.size(); i++) {
		delete mRbxSubEntities[i];
	}
	mRbxSubEntities.clear();
	clearBaseSubEntities();
	m_subEntityStates.clear();
}

void RbxEntity::_notifyCurrentCamera(Camera* cam)
{
	if (!m_visibilityUpdated) {
		updateVisibility(cam);
		m_visibilityUpdated = true;
	}
}

void RbxEntity::updateVisibility(Camera* cam)
{
	// nothing here needs a per object cull yet: the shared mesh already bounds
	// the whole scene and the scene manager culls that
	(void) cam;
}

void RbxEntity::setSubEntitiesVisible(bool visible)
{
	for (size_t i = 0; i < mRbxSubEntities.size(); i++) {
		mRbxSubEntities[i]->setVisible(visible);
	}
}

void RbxEntity::_updateRenderQueue(RenderQueue* queue)
{
	if (queue == nullptr) {
		return;
	}

	for (size_t i = 0; i < mRbxSubEntities.size(); i++) {
		RbxSubEntity* subEntity = mRbxSubEntities[i];
		if (subEntity != nullptr && subEntity->isVisible()) {
			queue->addRenderable(subEntity, subEntity->getRenderQueueGroup(), this);
		}
	}
}

void RbxEntity::findShadowCasters(Camera* camera, const Light* light, std::vector<ShadowCaster*>* casters)
{
	(void) camera;
	(void) light;
	(void) casters;
}

const String& RbxEntityFactory::getType(void) const
{
	return FACTORY_TYPE_NAME;
}

MovableObject* RbxEntityFactory::createInstanceImpl(const String& name, const NameValuePairList* params)
{
	(void) params;
	RbxEntity* entity = new RbxEntity();
	entity->setFactoryName(name);
	return entity;
}

void RbxEntityFactory::destroyInstance(MovableObject* obj)
{
	delete obj;
}

} // namespace Ogre
