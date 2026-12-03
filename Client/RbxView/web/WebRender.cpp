#include "WebRender.h"

#include "appdraw/VisualEngine.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "View.h"
#include "renderlibnew/Chunk.h"

#include <OgreCamera.h>
#include <OgreRenderWindow.h>
#include <OgreViewport.h>

#include <cstdio>
#include <stdexcept>

namespace RBX {
namespace Web {

WebRender::WebRender() = default;

WebRender::~WebRender()
{
	view.reset();

	if (engine != nullptr) {
		delete engine;
		engine = nullptr;
	}
}

bool WebRender::attach(std::shared_ptr<DataModel> dataModelIn, int widthIn, int heightIn, std::string& error)
{
	if (engine != nullptr) {
		return true;
	}

	if (!dataModelIn) {
		error = "no datamodel to render";
		return false;
	}

	try {
		// the wasm root already points at the page canvas, so initialise finds
		// the webgl2 device attached and only has to make a scene manager,
		// camera and viewport for it
		std::unique_ptr<Ogre::VisualEngine> created(new Ogre::VisualEngine());
		created->initialise(1, "wasm", widthIn, heightIn, 0, "web-gfx.log");

		engine = created.release();
		dataModel = dataModelIn;
		width = widthIn;
		height = heightIn;

		view.reset(new RBX::ViewNew::View(dataModelIn));
		return true;
	}
	catch (const std::exception& e) {
		error = e.what();
		engine = nullptr;
		return false;
	}
	catch (...) {
		error = "unknown error bringing the renderer up";
		engine = nullptr;
		return false;
	}
}

void WebRender::syncCamera()
{
	// the scene render reads the camera frame out of the datamodel's camera, so
	// all this class has to keep true is the aspect ratio
	if (engine == nullptr) {
		return;
	}

	engine->setViewportSize(width, height);
}

void WebRender::render()
{
	if (engine == nullptr || !view) {
		return;
	}

	syncCamera();
	view->render(engine);
}

void WebRender::resize(int widthIn, int heightIn)
{
	width = widthIn;
	height = heightIn;

	if (engine == nullptr) {
		return;
	}

	if (Ogre::RenderWindow* window = engine->getRenderWindow()) {
		window->windowMovedOrResized();
	}
}

} // namespace Web
} // namespace RBX
