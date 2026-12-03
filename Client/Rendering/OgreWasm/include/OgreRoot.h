#ifndef OGRE_ROOT_H
#define OGRE_ROOT_H

#include "OgrePrerequisites.h"
#include "OgreRenderSystem.h"

namespace Ogre {

class SceneManagerFactory;
class MovableObjectFactory;
class FrameListener;

/** the wasm stand in for ogre's root. the browser canvas takes the place of a
    window, so the plugin and config calls are accepted and ignored. */
class Root
{
public:
	Root(const String& pluginFileName = "", const String& configFileName = "", const String& logFileName = "");
	~Root();

	static Root& getSingleton(void);
	static Root* getSingletonPtr(void);

	void loadPlugin(const String& pluginName, bool debug = false, const String& macPluginName = "")
	{
		(void) pluginName;
		(void) debug;
		(void) macPluginName;
	}
	void unloadPlugin(const String& pluginName) { (void) pluginName; }

	void addSceneManagerFactory(SceneManagerFactory* factory);
	void removeSceneManagerFactory(SceneManagerFactory* factory);
	SceneManagerFactory* getSceneManagerFactory(const String& typeName) const;
	bool hasSceneManagerFactory(const String& typeName) const;

	SceneManager* createSceneManager(const String& typeName, const String& instanceName = "General");
	SceneManager* createSceneManager(int typeMask, const String& instanceName = "General");
	void destroySceneManager(SceneManager* sceneManager);
	SceneManager* getSceneManager(const String& instanceName) const;

	void addMovableObjectFactory(MovableObjectFactory* factory, bool overrideExisting = false);
	void removeMovableObjectFactory(MovableObjectFactory* factory);
	bool hasMovableObjectFactory(const String& typeName) const;
	MovableObjectFactory* getMovableObjectFactory(const String& typeName);
	void _setCurrentSceneManager(SceneManager* sceneManager) { mCurrentSceneManager = sceneManager; }
	unsigned long getCurrentFrameNumber(void) const { return mFrameNumber; }

	RenderSystemList* getAvailableRenderers(void);
	RenderSystem* getRenderSystem(void) { return mRenderSystem; }
	void setRenderSystem(RenderSystem* renderSystem) { mRenderSystem = renderSystem; }

	void initialise(bool autoCreateWindow, const String& windowTitle = "OGRE Render Window");
	void shutdown(void);

	RenderWindow* createRenderWindow(const String& name, unsigned int width, unsigned int height, bool fullScreen,
		const NameValuePairList* miscParams = nullptr);
	void detachRenderTarget(RenderTarget* target) { (void) target; }

	RenderWindow* getAutoCreatedWindow(void) { return mAutoWindow; }
	RenderWindow* getRenderWindow(void) { return mAutoWindow; }

	void addFrameListener(FrameListener* listener) { mFrameListeners.push_back(listener); }
	void removeFrameListener(FrameListener* listener)
	{
		for (size_t i = 0; i < mFrameListeners.size(); i++) {
			if (mFrameListeners[i] == listener) {
				mFrameListeners.erase(mFrameListeners.begin() + i);
				return;
			}
		}
	}

	bool renderOneFrame(void);
	bool _fireFrameStarted(void); // NOLINT(readability-identifier-naming)
	
	bool _fireFrameEnded(void); // NOLINT(readability-identifier-naming)

	void startRendering(void);

	void queueEndRendering(bool stop = true) { mQueuedEnd = stop; }
	bool endRenderingQueued(void) const { return mQueuedEnd; }

	void setFrameSkipping(bool enabled) { (void) enabled; }
	Real getFrameSmoothingPeriod(void) const { return 0.0f; }

	/** the wasm host calls this once per animation frame instead of startRendering */
	void _tickOneFrame(void);

	void setTimeOut(unsigned int timeout) { (void) timeout; }
	unsigned int getTimeSinceLastFrame(void) const { return mLastFrameMs; }

private:
	void createRenderSystem(void);

	static Root* sRoot;

	RenderSystem* mRenderSystem = nullptr;
	std::vector<RenderSystem*> mRenderSystems;
	std::vector<SceneManagerFactory*> mSceneManagerFactories;
	std::vector<SceneManager*> mSceneManagers;
	std::vector<SceneManager*> mSceneManagersToDelete;
	std::vector<MovableObjectFactory*> mMovableObjectFactories;
	std::vector<FrameListener*> mFrameListeners;
	SceneManager* mCurrentSceneManager = nullptr;
	SceneManager* mNextSceneManager = nullptr;
	RenderWindow* mAutoWindow = nullptr;
	RenderWindow* mWindow = nullptr;
	bool mQueuedEnd = false;
	unsigned long mFrameNumber = 0;
	unsigned int mLastFrameMs = 16;
	String mLogFileName;
};

} // namespace Ogre

#endif
