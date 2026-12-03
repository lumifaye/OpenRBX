#ifndef RBXVIEW_WEB_WEBINPUT_H
#define RBXVIEW_WEB_WEBINPUT_H

#include "util/UIEvent.h"
#include "util/UserInputBase.h"

#include <G3D/Vector2.h>
#include <G3D/Vector2int16.h>

namespace RBX {

class DataModel;

namespace Web {

class WebInput : public UserInputBase
{
public:
	explicit WebInput(DataModel* dataModel);

	void setViewportSize(int width, int height);
	void syncModifiers(SDLMod mod);

	void setKeyState(SDLKey key, bool down) override;
	void pointerMoved(float x, float y);
	void pointerButton(bool down, int button);
	void wheel(bool forward);

	void setWrapMode(WrapMode wrapMode) override;
	WrapMode getWrapMode() const override;
	void centerCursor() override;
	bool keyDown(SDLKey key) const override;

protected:
	G3D::Vector2 getCursorPosition() override;

private:
	void sendMouseEvent(UIEvent::EventType type, const G3D::Vector2& position);

	DataModel* dataModel;
	WrapMode wrapMode;
	G3D::Vector2 cursor;
	// where the engine last saw the cursor, which is what look deltas measure from
	G3D::Vector2 lastSent;
	G3D::Vector2int16 viewport;
	SDLMod modifiers;
	bool keys[SDLK_LAST] = {};
};

} // namespace Web
} // namespace RBX

#endif // RBXVIEW_WEB_WEBINPUT_H
