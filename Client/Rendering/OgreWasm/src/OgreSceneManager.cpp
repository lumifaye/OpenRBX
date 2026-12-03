#include "OgreSceneManager.h"

#include "OgreLogManager.h"
#include "OgreMeshManager.h"
#include "OgreStringConverter.h"

namespace Ogre {

const String SceneManagerFactory::FACTORY_TYPE_NAME = "SceneManager";

SceneManager::SceneManager()
{
	mRootSceneNode = new SceneNode(this, "root");
	mSceneNodes["root"] = mRootSceneNode;
}

SceneManager::~SceneManager()
{
	destroyAllLights();
	destroyAllCameras();
	for (std::map<String, Entity*>::iterator it = mEntities.begin(); it != mEntities.end(); ++it) {
		delete it->second;
	}
	mEntities.clear();
	for (SceneNodeList::iterator it = mSceneNodes.begin(); it != mSceneNodes.end(); ++it) {
		delete it->second;
	}
	mSceneNodes.clear();
}

String SceneManager::getNextNodeName(void)
{
	return "SceneNode" + StringConverter::toString(mNodeCounter++);
}

String SceneManager::getNextCameraName(void)
{
	return "Camera" + StringConverter::toString(mCameraCounter++);
}

SceneNode* SceneManager::createSceneNode(void)
{
	SceneNode* node = new SceneNode(this, getNextNodeName());
	mSceneNodes[node->getName()] = node;
	return node;
}

SceneNode* SceneManager::createSceneNode(const String& name)
{
	if (mSceneNodes.find(name) != mSceneNodes.end()) {
		return mSceneNodes[name];
	}
	SceneNode* node = new SceneNode(this, name);
	mSceneNodes[name] = node;
	return node;
}

void SceneManager::destroySceneNode(SceneNode* node)
{
	if (node == nullptr || node == mRootSceneNode) {
		return;
	}
	mSceneNodes.erase(node->getName());
	delete node;
}

void SceneManager::destroySceneNode(const String& name)
{
	SceneNodeList::iterator found = mSceneNodes.find(name);
	if (found != mSceneNodes.end()) {
		destroySceneNode(found->second);
	}
}

SceneNode* SceneManager::getSceneNode(const String& name) const
{
	SceneNodeList::const_iterator found = mSceneNodes.find(name);
	return found == mSceneNodes.end() ? nullptr : found->second;
}

Camera* SceneManager::createCamera(const String& name)
{
	if (mCameras.find(name) != mCameras.end()) {
		return mCameras[name];
	}
	Camera* camera = new Camera(this, name);
	mCameras[name] = camera;
	return camera;
}

Camera* SceneManager::getCamera(const String& name) const
{
	CameraList::const_iterator found = mCameras.find(name);
	return found == mCameras.end() ? nullptr : found->second;
}

bool SceneManager::hasCamera(const String& name) const
{
	return mCameras.find(name) != mCameras.end();
}

void SceneManager::destroyCamera(Camera* camera)
{
	if (camera == nullptr) {
		return;
	}
	mCameras.erase(camera->getName());
	delete camera;
}

void SceneManager::destroyCamera(const String& name)
{
	CameraList::iterator found = mCameras.find(name);
	if (found != mCameras.end()) {
		destroyCamera(found->second);
	}
}

void SceneManager::destroyAllCameras(void)
{
	for (CameraList::iterator it = mCameras.begin(); it != mCameras.end(); ++it) {
		delete it->second;
	}
	mCameras.clear();
}

Light* SceneManager::createLight(const String& name)
{
	if (hasLight(name)) {
		return getLight(name);
	}
	Light* light = new Light(name);
	mLights.push_back(light);
	return light;
}

Light* SceneManager::getLight(const String& name) const
{
	for (size_t i = 0; i < mLights.size(); i++) {
		if (mLights[i]->getName() == name) {
			return mLights[i];
		}
	}
	return nullptr;
}

bool SceneManager::hasLight(const String& name) const
{
	return getLight(name) != nullptr;
}

void SceneManager::destroyLight(Light* light)
{
	if (light == nullptr) {
		return;
	}
	for (size_t i = 0; i < mLights.size(); i++) {
		if (mLights[i] == light) {
			mLights.erase(mLights.begin() + i);
			break;
		}
	}
	delete light;
}

void SceneManager::destroyLight(const String& name)
{
	destroyLight(getLight(name));
}

void SceneManager::destroyAllLights(void)
{
	for (size_t i = 0; i < mLights.size(); i++) {
		delete mLights[i];
	}
	mLights.clear();
}

Entity* SceneManager::createEntity(const String& name, const String& meshName)
{
	MeshPtr mesh = MeshManager::getSingleton().load(meshName, ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
	return createEntity(name, mesh);
}

Entity* SceneManager::createEntity(const String& meshName)
{
	return createEntity(meshName + "_entity", meshName);
}

Entity* SceneManager::createEntity(const String& name, const MeshPtr& mesh)
{
	if (mEntities.find(name) != mEntities.end()) {
		destroyEntity(name);
	}
	Entity* entity = new Entity(this, mesh, name);
	mEntities[name] = entity;
	return entity;
}

void SceneManager::destroyEntity(Entity* entity)
{
	if (entity == nullptr) {
		return;
	}
	mEntities.erase(entity->getName());
	delete entity;
}

void SceneManager::destroyEntity(const String& name)
{
	std::map<String, Entity*>::iterator found = mEntities.find(name);
	if (found != mEntities.end()) {
		destroyEntity(found->second);
	}
}

void SceneManager::clearScene(void)
{
	destroyAllLights();
	destroyAllCameras();
	for (std::map<String, Entity*>::iterator it = mEntities.begin(); it != mEntities.end(); ++it) {
		delete it->second;
	}
	mEntities.clear();
	mRenderQueue.clear();
}

void SceneManager::setSkyBox(bool enable, const String& materialName, Real distance, bool drawFirst,
	const Quaternion& orientation, const String& groupName)
{
	(void) materialName;
	(void) drawFirst;
	(void) orientation;
	(void) groupName;
	mSkyBoxEnabled = enable;
	mSkyBoxDistance = distance;
}

void SceneManager::addRenderQueueListener(RenderQueueListener* listener)
{
	mRenderQueueListeners.push_back(listener);
}

void SceneManager::removeRenderQueueListener(RenderQueueListener* listener)
{
	for (size_t i = 0; i < mRenderQueueListeners.size(); i++) {
		if (mRenderQueueListeners[i] == listener) {
			mRenderQueueListeners.erase(mRenderQueueListeners.begin() + i);
			break;
		}
	}
}

const String& SceneManager::getAmbientLight(void) const
{
	static String unused;
	return unused;
}

void SceneManager::_findVisibleNode(Camera* camera, SceneNode* node)
{
	if (camera == nullptr || node == nullptr) {
		return;
	}

	if (!node->isVisible()) {
		return;
	}

	const std::vector<MovableObject*>& objects = node->attachedObjects();
	for (size_t i = 0; i < objects.size(); i++) {
		MovableObject* object = objects[i];
		if (object == nullptr) {
			continue;
		}
		object->_notifyCurrentCamera(camera);
		if (object->isVisible() && camera->isVisible(object->getWorldBoundingSphere())) {
			mRenderQueue.addRenderable(object, object->getRenderQueueGroup());
		}
	}

	const SceneNode::ChildNodeMap& children = node->getChildren();
	for (SceneNode::ChildNodeMap::const_iterator it = children.begin(); it != children.end(); ++it) {
		_findVisibleNode(camera, it->second);
	}
}

SceneManagerEnumerator& SceneManagerEnumerator::getSingleton(void)
{
	static SceneManagerEnumerator enumerator;
	return enumerator;
}

} // namespace Ogre
