#ifndef APPDRAW_RBXENTITY_H
#define APPDRAW_RBXENTITY_H

#include "appdraw/RbxSubEntity.h"
#include "appdraw/VisualEngine.h"

#include <OgreAxisAlignedBox.h>
#include <OgreEntity.h>
#include <vector>

namespace RBX::RenderNew {
class RenderScene;
} // namespace RBX::RenderNew

namespace Ogre {

class VisualEngine;

class RbxEntity : public Entity
{
public:
	struct Candidate
	{
		bool operator<(const Candidate& other) const { return m_priority < other.m_priority; }

		int m_index;
		Real m_priority;
	};

	RbxEntity();
	~RbxEntity() override;

	void _notifyCurrentCamera(Camera* cam) override;
	void _updateRenderQueue(RenderQueue* queue) override;

	void setBounds(AxisAlignedBox box) { m_bounds = box; }

	void setFrameRateManager(VisualEngine::FrameRateManager* frameRateManager);
	void setMesh(MeshPtr mesh);
	void removeSubEntity(RbxSubEntity* subEntity);
	void clearSubEntities();
	RbxSubEntity* createSubEntity(SubMesh* subMesh, int lodIndex);
	void addSubEntity(RbxSubEntity* subEntity);
	void findShadowCasters(Camera* camera, const Light* light, std::vector<ShadowCaster*>* casters);

	virtual void updateVisibility(Camera* cam);
	virtual void setSubEntitiesVisible(bool visible);

private:
	friend class RBX::RenderNew::RenderScene;

	VisualEngine::FrameRateManager* m_frameRateManager = nullptr;
	bool m_frustumCull = true;
	bool m_visibilityUpdated = false;
	bool m_recordFrameStats = false;
	AxisAlignedBox m_bounds;
	Real m_minVisiblePercent = 0.05f;
	int m_minVisibleCount = 5;
	std::vector<unsigned char> m_subEntityStates;

	/** the sub entities this entity made, in creation order */
	std::vector<RbxSubEntity*> mRbxSubEntities;
};

class RbxEntityFactory : public MovableObjectFactory
{
public:
	static String FACTORY_TYPE_NAME;

	const String& getType(void) const override;

protected:
	MovableObject* createInstanceImpl(const String& name, const NameValuePairList* params = nullptr) override;

public:
	void destroyInstance(MovableObject* obj) override;
};

} // namespace Ogre

#endif
