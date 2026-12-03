// entry point for the wasm build. the page loads a place once, then drives
// the session frame by frame through these functions.
#include "WebInput.h"
#include "WebPlay.h"
#include "WebScene.h"

#include "util/standardout.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"

#include <G3D/Matrix3.h>
#include <cstdio>
#include <memory>
#include <string>

#include <emscripten/emscripten.h>

namespace {

std::unique_ptr<RBX::Web::WebPlay> play;
std::string logLines;
// the page reads this string through a raw pointer, so it has to outlive the
// call that produced it
std::string report;

std::string escapeJson(const std::string& text)
{
	std::string result;
	result.reserve(text.size() + 8);

	for (const char c : text) {
		switch (c) {
		case '"':
			result += "\\\"";
			break;
		case '\\':
			result += "\\\\";
			break;
		case '\n':
			result += "\\n";
			break;
		case '\r':
			result += "\\r";
			break;
		case '\t':
			result += "\\t";
			break;
		default:
			if ((unsigned char) c < 0x20 || c == 0x7f) {
				result += ' ';
			}
			else {
				result += c;
			}
		}
	}

	return result;
}

class PageLog : public RBX::Listener<RBX::StandardOut, RBX::StandardOutMessage>
{
public:
	PageLog()
	{
		RBX::startListening(RBX::StandardOut::singleton(), this);
	}

	~PageLog() override
	{
		RBX::stopListening(RBX::StandardOut::singleton(), this);
	}

protected:
	void onEvent(const RBX::StandardOut*, RBX::StandardOutMessage event) override
	{
		const char* kind = event.type >= RBX::MESSAGE_ERROR ? "error"
						   : event.type >= RBX::MESSAGE_WARNING ? "warn"
																: "log";
		logLines += kind;
		logLines += '\t';
		logLines += event.message;
		logLines += '\n';
	}
};

const char* finishJson(std::string& report, const std::string& body)
{
	report = "{\"log\":\"";
	report += escapeJson(logLines);
	report += "\",";
	report += body;
	report += "}";
	return report.c_str();
}

void writeCamera(std::string& out, RBX::Workspace* workspace)
{
	const G3D::CoordinateFrame& frame = workspace->getGCamera().getCoordinateFrame();

	char buffer[512];
	std::snprintf(
		buffer,
		sizeof(buffer),
		"{\"position\":[%.4g,%.4g,%.4g],\"rotation\":[%.4g,%.4g,%.4g,%.4g,%.4g,%.4g,%.4g,%.4g,%.4g],"
		"\"fieldOfView\":%.4g}",
		frame.translation.x,
		frame.translation.y,
		frame.translation.z,
		frame.rotation[0][0],
		frame.rotation[0][1],
		frame.rotation[0][2],
		frame.rotation[1][0],
		frame.rotation[1][1],
		frame.rotation[1][2],
		frame.rotation[2][0],
		frame.rotation[2][1],
		frame.rotation[2][2],
		workspace->getGCamera().getFieldOfView()
	);
	out += buffer;
}

} // namespace

extern "C" {

EMSCRIPTEN_KEEPALIVE void rbx_shutdown()
{
	play.reset();
	logLines.clear();
	report.clear();
}

// loads a place and returns the log for it. an empty log with ok=true means
// the session is live and the page can start calling rbx_step.
EMSCRIPTEN_KEEPALIVE const char* rbx_play_start(const char* xml)
{
	report.clear();
	logLines.clear();

	PageLog pageLog;

	play.reset();
	play = std::make_unique<RBX::Web::WebPlay>();

	std::string error;
	if (!play->load(xml ? xml : "", error)) {
		play.reset();
		logLines += "error\t";
		logLines += error;
		return finishJson(report, "\"ok\":false");
	}

	return finishJson(report, "\"ok\":true");
}

EMSCRIPTEN_KEEPALIVE const char* rbx_scene()
{
	report.clear();

	if (!play || !play->isLoaded()) {
		return "{\"error\":\"no place loaded\"}";
	}

	RBX::Workspace* workspace = play->getWorkspace();
	if (!workspace) {
		return "{\"error\":\"no workspace\"}";
	}

	std::string camera;
	writeCamera(camera, workspace);

	RBX::Web::writeScene(report, workspace, camera.c_str());
	return report.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* rbx_step(float dt)
{
	report.clear();
	logLines.clear();

	if (!play || !play->isLoaded()) {
		return finishJson(report, "\"ok\":false");
	}

	if (dt < 0.0f || dt > 0.25f) {
		dt = 1.0f / 60.0f;
	}

	play->step(dt);
	return finishJson(report, "\"ok\":true");
}

EMSCRIPTEN_KEEPALIVE void rbx_input_attach()
{
	if (play && play->isLoaded()) {
		play->createInput();
	}
}

EMSCRIPTEN_KEEPALIVE void rbx_viewport(int width, int height)
{
	if (play && play->getInput()) {
		play->getInput()->setViewportSize(width, height);
	}
}

EMSCRIPTEN_KEEPALIVE void rbx_key(int key, int down, int shift, int control, int alt)
{
	if (play && play->getInput()) {
		play->getInput()->syncModifiers(static_cast<SDLMod>(
			(shift ? KMOD_LSHIFT : 0) | (control ? KMOD_LCTRL : 0) | (alt ? KMOD_LALT : 0)
		));
		play->getInput()->setKeyState(static_cast<SDLKey>(key), down != 0);
	}
}

EMSCRIPTEN_KEEPALIVE void rbx_pointer_move(float x, float y)
{
	if (play && play->getInput()) {
		play->getInput()->pointerMoved(x, y);
	}
}

EMSCRIPTEN_KEEPALIVE void rbx_pointer_button(int down, int button)
{
	if (play && play->getInput()) {
		play->getInput()->pointerButton(down != 0, button);
	}
}

EMSCRIPTEN_KEEPALIVE void rbx_wheel(int forward)
{
	if (play && play->getInput()) {
		play->getInput()->wheel(forward != 0);
	}
}

}
