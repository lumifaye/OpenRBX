#ifndef OGRE_RENDERQUEUE_H
#define OGRE_RENDERQUEUE_H

#include "OgreMovableObject.h"
#include "OgreSceneNode.h"

namespace Ogre {

class Renderable;
class MovableObject;

enum RenderQueueGroupID
{
	RENDER_QUEUE_BACKGROUND = 0,
	RENDER_QUEUE_SKIES_EARLY = 5,
	RENDER_QUEUE_MAIN = 50,
	RENDER_QUEUE_SKIES_LATE = 95,
	RENDER_QUEUE_OVERLAY = 100
};

/** what the scene hands over per visible object, drained by the wasm render system */
struct RenderQueueItem
{
	MovableObject* object = nullptr;
	Renderable* renderable = nullptr;
	SceneNode* parentNode = nullptr;
	Real distance = 0.0f;
	uint8 group = RENDER_QUEUE_MAIN;
};

class RenderQueue
{
public:
	void clear(void) { mItems.clear(); }

	void addRenderable(MovableObject* object, uint8 group = RENDER_QUEUE_MAIN)
	{
		if (object == nullptr) {
			return;
		}
		RenderQueueItem item;
		item.object = object;
		item.parentNode = object->getParentNode();
		item.group = group;
		mItems.push_back(item);
	}

	/** sub entities are renderables, not movable objects, so they queue through
	    their own entry point */
	void addRenderable(Renderable* renderable, uint8 group, MovableObject* owner)
	{
		if (renderable == nullptr || owner == nullptr) {
			return;
		}
		RenderQueueItem item;
		item.object = owner;
		item.renderable = renderable;
		item.parentNode = owner->getParentNode();
		item.group = group;
		mItems.push_back(item);
	}

	void addRenderable(MovableObject* object, uint8 group, Real distance)
	{
		addRenderable(object, group);
		mItems.back().distance = distance;
	}

	const std::vector<RenderQueueItem>& getItems(void) const { return mItems; }

	unsigned long getRenderOperationCount(void) const { return (unsigned long) mItems.size(); }

private:
	std::vector<RenderQueueItem> mItems;
};

} // namespace Ogre

#endif
