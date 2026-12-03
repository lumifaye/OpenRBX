#ifndef OGRE_SCENEMANAGER_H
#define OGRE_SCENEMANAGER_H

#include "OgreAxisAlignedBox.h"
#include "OgreCamera.h"
#include "OgreEntity.h"
#include "OgreLight.h"
#include "OgreMaterial.h"
#include "OgreMovableObject.h"
#include "OgrePrerequisites.h"
#include "OgreRenderQueue.h"
#include "OgreSceneNode.h"
#include "OgreShadowCaster.h"

namespace Ogre {

class SceneManagerFactory
{
public:
	SceneManagerFactory() {}
	virtual ~SceneManagerFactory() {}

	static const String FACTORY_TYPE_NAME;

	/** virtual so a factory reports its own type: each one declares its own
	    FACTORY_TYPE_NAME, and the base one would otherwise shadow it */
	virtual const String& getTypeName(void) const { return FACTORY_TYPE_NAME; }

	virtual SceneManager* createInstance(const String& instanceName) = 0;
	virtual void destroyInstance(SceneManager* instance) = 0;

protected:
	virtual void initMetaData(void) const {}
};

/** the wasm scene manager: keeps nodes and cameras and does not try to do
    culling or batching itself, RenderLibNew walks the graph and issues draws */
class SceneManager
{
public:
	typedef std::map<String, SceneNode*> SceneNodeList;
	typedef std::map<String, Camera*> CameraList;
	typedef std::vector<SceneNode*> SceneNodeArray;

	SceneManager();
	virtual ~SceneManager();

	const String& getName(void) const { return mName; }
	virtual const String& getTypeName(void) const { return mTypeName; }

	virtual SceneNode* getRootSceneNode(void) { return mRootSceneNode; }
	virtual SceneNode* createSceneNode(void);
	virtual SceneNode* createSceneNode(const String& name);
	virtual void destroySceneNode(SceneNode* node);
	virtual void destroySceneNode(const String& name);
	SceneNode* getSceneNode(const String& name) const;

	virtual Camera* createCamera(const String& name);
	virtual Camera* getCamera(const String& name) const;
	virtual bool hasCamera(const String& name) const;
	virtual void destroyCamera(Camera* camera);
	virtual void destroyCamera(const String& name);
	virtual void destroyAllCameras(void);
	const CameraList& getCameras(void) const { return mCameras; }

	virtual Light* createLight(const String& name);
	virtual Light* getLight(const String& name) const;
	virtual bool hasLight(const String& name) const { return getLight(name) != nullptr; }
	virtual void destroyLight(Light* light);
	virtual void destroyLight(const String& name) { destroyLight(getLight(name)); }
	virtual void destroyAllLights(void);
	const LightList& getLights(void) const { return mLights; }
	bool isLightInScene(const String& name) const { return hasLight(name); }
	void _notifyLightsDirty(void) {}

	virtual Entity* createEntity(const String& name, const String& meshName);
	virtual Entity* createEntity(const String& meshName);
	virtual Entity* createEntity(const String& name, const MeshPtr& mesh);
	virtual void destroyEntity(Entity* entity);
	virtual void destroyEntity(const String& name);

	virtual void clearScene(void);
	virtual void setViewport(Viewport* vp) { mViewport = vp; }

	virtual const String& getAmbientLight(void) const;
	virtual void setAmbientLight(const ColourValue& colour) { mAmbient = colour; }
	virtual void setAmbientLight(Real red, Real green, Real blue) { mAmbient = ColourValue(red, green, blue); }

	virtual void setShadowTechnique(ShadowTechnique technique) { mShadowTechnique = technique; }
	virtual ShadowTechnique getShadowTechnique(void) const { return mShadowTechnique; }
	virtual void setShadowColour(const ColourValue& colour) { mShadowColour = colour; }
	virtual const ColourValue& getShadowColour(void) const { return mShadowColour; }
	virtual void setShadowFarDistance(Real distance) { mShadowFarDistance = distance; }
	virtual void setShadowDirectionalLightExtrusionDistance(Real distance) { (void) distance; }
	virtual Real getShadowDirectionalLightExtrusionDistance(void) const { return 100000.0f; }
	virtual void setShadowUseInfiniteFarPlane(bool enable) { (void) enable; }
	virtual void setShadowIndexBufferSize(size_t size) { (void) size; }
	virtual void setShadowTextureSettings(unsigned short size, unsigned short count, int format = 0)
	{
		(void) size;
		(void) count;
		(void) format;
	}

	virtual void setSkyBox(bool enable, const String& materialName, Real distance = 5000.0f, bool drawFirst = true,
		const Quaternion& orientation = Quaternion::IDENTITY, const String& groupName = "General");
	virtual bool isSkyBoxEnabled(void) const { return mSkyBoxEnabled; }
	virtual Real getSkyBoxDistance(void) const { return mSkyBoxDistance; }

	virtual void addRenderQueueListener(RenderQueueListener* listener);
	virtual void removeRenderQueueListener(RenderQueueListener* listener);

	virtual RenderQueue* getRenderQueue(void) { return &mRenderQueue; }

	virtual Viewport* getCurrentViewport(void) const { return mViewport; }
	virtual void _setCurrentViewport(Viewport* viewport) { mViewport = viewport; }

	virtual void _renderScene(Camera* camera, Viewport* viewport, bool includeOverlays = true)
	{
		(void) includeOverlays;
		mViewport = viewport;
	}

	virtual void _updateSceneGraph(Camera* camera) { (void) camera; }
	virtual void _findVisibleObjects(Camera* camera, VisibleObjectsBoundsInfo* bounds,
		bool onlyShadowCasters = false)
	{
		(void) bounds;
		(void) onlyShadowCasters;
		mRenderQueue.clear();
		if (mRootSceneNode != nullptr) {
			_findVisibleNode(camera, mRootSceneNode);
		}
	}

	virtual void _queueSkies(void) {}

	virtual void setDisplaySceneNodes(bool display) { (void) display; }
	virtual bool isRenderQueueToBeProcessed(uint8 queueGroupId) const { (void) queueGroupId; return true; }

	virtual MaterialPtr getDefaultMaterial(void) { return MaterialPtr(); }

	virtual SceneNode* createSceneNodeImpl(void) { return new SceneNode(this, getNextNodeName()); }

	virtual void setWorldGeometry(void* worldGeometry) { (void) worldGeometry; }

	void _notifyCameraMoved(void) {}

	/** walks the graph under node and queues what the camera can see */
	void _findVisibleNode(Camera* camera, SceneNode* node);

protected:
	String getNextNodeName(void);
	String getNextCameraName(void);

	String mName = "General";
	String mTypeName = "SceneManager";
	SceneNode* mRootSceneNode = nullptr;
	SceneNodeList mSceneNodes;
	CameraList mCameras;
	LightList mLights;
	std::map<String, Entity*> mEntities;
	RenderQueue mRenderQueue;
	std::vector<RenderQueueListener*> mRenderQueueListeners;
	ColourValue mAmbient = ColourValue(0.5f, 0.5f, 0.5f);
	ColourValue mShadowColour = ColourValue(0.5f, 0.5f, 0.5f);
	ShadowTechnique mShadowTechnique = SHADOWTYPE_NONE;
	Real mShadowFarDistance = 500.0f;
	bool mSkyBoxEnabled = false;
	Real mSkyBoxDistance = 5000.0f;
	Viewport* mViewport = nullptr;
	unsigned int mNodeCounter = 0;
	unsigned int mCameraCounter = 0;
	unsigned int mEntityCounter = 0;
	unsigned int mLightCounter = 0;
};

class SceneManagerEnumerator
{
public:
	static SceneManagerEnumerator& getSingleton(void);
};

} // namespace Ogre

#endif
