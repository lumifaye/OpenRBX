#include "OgreRoot.h"


#include "OgreFrameListener.h"
#include "OgreGLDevice.h"
#include "OgreLogManager.h"
#include "OgreRenderWindow.h"
#include "OgreSceneManager.h"
#include "OgreViewport.h"

namespace Ogre {

Root* Root::sRoot = nullptr;

Root::Root(const String& pluginFileName, const String& configFileName, const String& logFileName)
{
	(void) pluginFileName;
	(void) configFileName;
	mLogFileName = logFileName;
	sRoot = this;

	// the wasm build has exactly one renderer and it is already compiled in,
	// so the plugin and config files have nothing to say here
	createRenderSystem();

	LogManager::getSingleton().logMessage("OpenRBX wasm root created");
}

Root::~Root()
{
	for (size_t i = 0; i < mSceneManagers.size(); i++) {
		delete mSceneManagers[i];
	}
	mSceneManagers.clear();
	if (mAutoWindow != nullptr) {
		delete mAutoWindow;
		mAutoWindow = nullptr;
	}
	if (mRenderSystem != nullptr) {
		delete mRenderSystem;
		mRenderSystem = nullptr;
	}
	if (sRoot == this) {
		sRoot = nullptr;
	}
}

Root& Root::getSingleton(void)
{
	return *sRoot;
}

Root* Root::getSingletonPtr(void)
{
	return sRoot;
}

void Root::createRenderSystem(void)
{
	mRenderSystem = RenderSystem::getSingletonPtr();
	mRenderSystems.push_back(mRenderSystem);
	mRenderSystem->getConfigOptions()["Floating-point mode"] = ConfigOption{"Floating-point mode", "Consistent", {}, true};
	mRenderSystem->getConfigOptions()["Colour Depth"] = ConfigOption{"Colour Depth", "32", {"16", "32"}, false};
	mRenderSystem->getConfigOptions()["Full Screen"] = ConfigOption{"Full Screen", "No", {"Yes", "No"}, false};
}

void Root::addSceneManagerFactory(SceneManagerFactory* factory)
{
	mSceneManagerFactories.push_back(factory);
}

void Root::removeSceneManagerFactory(SceneManagerFactory* factory)
{
	for (size_t i = 0; i < mSceneManagerFactories.size(); i++) {
		if (mSceneManagerFactories[i] == factory) {
			mSceneManagerFactories.erase(mSceneManagerFactories.begin() + i);
			return;
		}
	}
}

SceneManagerFactory* Root::getSceneManagerFactory(const String& typeName) const
{
	for (size_t i = 0; i < mSceneManagerFactories.size(); i++) {
		if (mSceneManagerFactories[i]->getTypeName() == typeName) {
			return mSceneManagerFactories[i];
		}
	}
	return nullptr;
}

bool Root::hasSceneManagerFactory(const String& typeName) const
{
	return getSceneManagerFactory(typeName) != nullptr;
}

SceneManager* Root::createSceneManager(const String& typeName, const String& instanceName)
{
	SceneManagerFactory* factory = getSceneManagerFactory(typeName);
	if (factory == nullptr) {
		LogManager::getSingleton().logMessage("no scene manager factory for " + typeName);
		return nullptr;
	}
	SceneManager* sceneManager = factory->createInstance(instanceName);
	mSceneManagers.push_back(sceneManager);
	mCurrentSceneManager = sceneManager;
	return sceneManager;
}

SceneManager* Root::createSceneManager(int typeMask, const String& instanceName)
{
	(void) typeMask;
	if (mSceneManagerFactories.empty()) {
		return nullptr;
	}
	return createSceneManager(mSceneManagerFactories.front()->getTypeName(), instanceName);
}

void Root::destroySceneManager(SceneManager* sceneManager)
{
	for (size_t i = 0; i < mSceneManagers.size(); i++) {
		if (mSceneManagers[i] == sceneManager) {
			mSceneManagers.erase(mSceneManagers.begin() + i);
			break;
		}
	}
	SceneManagerFactory* factory = getSceneManagerFactory(sceneManager->getTypeName());
	if (factory != nullptr) {
		factory->destroyInstance(sceneManager);
	}
	else {
		delete sceneManager;
	}
}

SceneManager* Root::getSceneManager(const String& instanceName) const
{
	for (size_t i = 0; i < mSceneManagers.size(); i++) {
		if (mSceneManagers[i]->getName() == instanceName) {
			return mSceneManagers[i];
		}
	}
	return nullptr;
}

void Root::addMovableObjectFactory(MovableObjectFactory* factory, bool overrideExisting)
{
	(void) overrideExisting;
	mMovableObjectFactories.push_back(factory);
}

void Root::removeMovableObjectFactory(MovableObjectFactory* factory)
{
	for (size_t i = 0; i < mMovableObjectFactories.size(); i++) {
		if (mMovableObjectFactories[i] == factory) {
			mMovableObjectFactories.erase(mMovableObjectFactories.begin() + i);
			return;
		}
	}
}

bool Root::hasMovableObjectFactory(const String& typeName) const
{
	for (size_t i = 0; i < mMovableObjectFactories.size(); i++) {
		if (mMovableObjectFactories[i]->getType() == typeName) {
			return true;
		}
	}
	return false;
}

MovableObjectFactory* Root::getMovableObjectFactory(const String& typeName)
{
	for (size_t i = 0; i < mMovableObjectFactories.size(); i++) {
		if (mMovableObjectFactories[i]->getType() == typeName) {
			return mMovableObjectFactories[i];
		}
	}
	return nullptr;
}

RenderSystemList* Root::getAvailableRenderers(void)
{
	return &mRenderSystems;
}

void Root::initialise(bool autoCreateWindow, const String& windowTitle)
{
	(void) autoCreateWindow;
	(void) windowTitle;

	// the canvas belongs to the page, so attaching happens on the first frame
	GLDevice::singleton().attach();
	LogManager::getSingleton().logMessage("render system initialised on the page canvas");
}

void Root::shutdown(void)
{
}

RenderWindow* Root::createRenderWindow(const String& name, unsigned int width, unsigned int height, bool fullScreen,
	const NameValuePairList* miscParams)
{
	(void) miscParams;
	if (mAutoWindow == nullptr) {
		mAutoWindow = new RenderWindow();
	}
	mAutoWindow->create(name, width, height, fullScreen);
	mWindow = mAutoWindow;

	GLDevice::singleton().resize(width, height);
	return mAutoWindow;
}

bool Root::renderOneFrame(void)
{
	if (!_fireFrameStarted()) {
		return false;
	}
	RenderSystem::getSingleton()._beginFrame();
	if (mCurrentSceneManager != nullptr && mCurrentSceneManager->getCurrentViewport() != nullptr) {
		Viewport* viewport = mCurrentSceneManager->getCurrentViewport();
		mCurrentSceneManager->_renderScene(mCurrentSceneManager->getCurrentViewport()->getCamera(), viewport);
	}
	RenderSystem::getSingleton()._endFrame();
	if (!_fireFrameEnded()) {
		return false;
	}
	mFrameNumber++;
	return true;
}

bool Root::_fireFrameStarted(void)
{
	FrameEvent evt;
	evt.timeSinceLastFrame = 0.016f;
	evt.timeSinceLastEvent = 0.016f;
	for (size_t i = 0; i < mFrameListeners.size(); i++) {
		if (!mFrameListeners[i]->frameStarted(evt)) {
			return false;
		}
	}
	return true;
}

bool Root::_fireFrameEnded(void)
{
	FrameEvent evt;
	evt.timeSinceLastFrame = 0.016f;
	evt.timeSinceLastEvent = 0.016f;
	for (size_t i = 0; i < mFrameListeners.size(); i++) {
		if (!mFrameListeners[i]->frameEnded(evt)) {
			return false;
		}
	}
	return true;
}

void Root::startRendering(void)
{
	// nothing to loop over here: the page calls _tickOneFrame from its own
	// animation frame, so starting means the first frame is ready to run
	renderOneFrame();
}

void Root::_tickOneFrame(void)
{
	renderOneFrame();
}

} // namespace Ogre
