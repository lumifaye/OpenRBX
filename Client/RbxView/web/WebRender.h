#ifndef RBXVIEW_WEB_WEBRENDER_H
#define RBXVIEW_WEB_WEBRENDER_H

#include <memory>

namespace Ogre {
class VisualEngine;
}

namespace RBX {

class DataModel;

namespace ViewNew {
class View;
}

namespace Web {

// the renderer's side of a live session: it owns the ogre visual engine (which
// sits on the page's webgl2 context) and the engine's own View, and draws one
// frame per call. the datamodel is stepped by WebPlay; this class only reads it.
class WebRender
{
public:
	WebRender();
	~WebRender();

	WebRender(const WebRender&) = delete;
	WebRender& operator=(const WebRender&) = delete;

	// builds the visual engine for the page canvas. returns false and fills
	// error when the webgl context cannot be brought up.
	bool attach(std::shared_ptr<DataModel> dataModel, int width, int height, std::string& error);

	// one frame: sync the camera into the ogre camera and draw the scene
	void render();

	void resize(int width, int height);

	bool isAttached() const { return engine != nullptr; }

private:
	void syncCamera();

	std::shared_ptr<DataModel> dataModel;
	Ogre::VisualEngine* engine = nullptr;
	std::unique_ptr<RBX::ViewNew::View> view;
	int width = 0;
	int height = 0;
};

} // namespace Web
} // namespace RBX

#endif // RBXVIEW_WEB_WEBRENDER_H
