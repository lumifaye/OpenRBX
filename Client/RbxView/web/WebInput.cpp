// keyboard and mouse input for the wasm client. the page pushes events in
// through rbx_key and rbx_pointer, and the controller stack reads them
// through UserInputBase like any other platform's device.
#include "rbxgraphics/TextureProxyBase.h"

#include "WebInput.h"

#include "util/KeyCode.h"
#include "util/UIEvent.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"

#include <G3D/Vector2.h>
#include <algorithm>
#include <cmath>

namespace RBX {
namespace Web {

WebInput::WebInput(DataModel* dataModel)
	: dataModel(dataModel), wrapMode(WRAP_AUTO), cursor(0.0f, 0.0f), modifiers(KMOD_NONE)
{
	std::fill(std::begin(keys), std::end(keys), false);
}

void WebInput::setViewportSize(int width, int height)
{
	viewport = G3D::Vector2int16(
		static_cast<G3D::int16>(std::max(width, 1)), static_cast<G3D::int16>(std::max(height, 1))
	);
}

void WebInput::setKeyState(SDLKey key, bool down)
{
	if (key > SDLK_UNKNOWN && key < SDLK_LAST) {
		keys[key] = down;
	}

	if (dataModel) {
		UIEvent event(this, down ? UIEvent::KEY_DOWN : UIEvent::KEY_UP, key, modifiers);
		dataModel->processGui(event);
	}
}

void WebInput::pointerMoved(float x, float y)
{
	cursor = G3D::Vector2(x, y);

	if (wrapMode == WRAP_CENTER) {
		// locked mouse: the page hands us a moving cursor position, and the
		// offset from where the engine last saw it becomes the look delta.
		// unlike wrapping we don't fold the cursor back, or the next delta
		// would count the same movement again
		const G3D::Vector2 delta = cursor - lastSent;

		if (dataModel && (delta.x != 0.0f || delta.y != 0.0f)) {
			lastSent = cursor;
			DataModel::Lock lock(dataModel);
			dataModel->getWorkspace()->onWrapMouse(delta);
			dataModel->processGui(UIEvent(this, UIEvent::MOUSE_DELTA, G3D::Vector2int16(delta), viewport));
		}

		return;
	}

	if (dataModel) {
		sendMouseEvent(UIEvent::MOUSE_MOVE, cursor);
	}
}

void WebInput::pointerButton(bool down, int button)
{
	if (!dataModel) {
		return;
	}

	// the page reports DOM button numbers: 0 left, 1 middle, 2 right
	const bool right = button == 2;
	sendMouseEvent(right ? (down ? UIEvent::MOUSE_RIGHT_BUTTON_DOWN : UIEvent::MOUSE_RIGHT_BUTTON_UP)
						 : (down ? UIEvent::MOUSE_LEFT_BUTTON_DOWN : UIEvent::MOUSE_LEFT_BUTTON_UP),
				   cursor);
}

void WebInput::wheel(bool forward)
{
	if (dataModel) {
		sendMouseEvent(forward ? UIEvent::MOUSE_WHEEL_FORWARD : UIEvent::MOUSE_WHEEL_BACKWARD, cursor);
	}
}

void WebInput::setWrapMode(WrapMode wrapMode)
{
	this->wrapMode = wrapMode;
}

UserInputBase::WrapMode WebInput::getWrapMode() const
{
	return wrapMode;
}

void WebInput::centerCursor()
{
	cursor = G3D::Vector2(viewport.x, viewport.y) * 0.5f;
	lastSent = cursor;
}

void WebInput::syncModifiers(SDLMod mod)
{
	modifiers = mod;
}

bool WebInput::keyDown(SDLKey key) const
{
	return key > SDLK_UNKNOWN && key < SDLK_LAST && keys[key];
}

G3D::Vector2 WebInput::getCursorPosition()
{
	return cursor;
}

void WebInput::sendMouseEvent(UIEvent::EventType type, const G3D::Vector2& position)
{
	UIEvent event(this, type, G3D::Vector2int16(position), viewport);
	DataModel::Lock lock(dataModel);
	dataModel->processGui(event);
}

} // namespace Web
} // namespace RBX
