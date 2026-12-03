// entry point for the wasm build of the client. it boots a datamodel, loads a
// place document, runs its scripts and hands the page a json report.
#include "script/ScriptContext.h"
#include "util/ContentProvider.h"
#include "util/Profiling.h"
#include "util/standardout.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/factoryregistration.h"
#include "v8xml/SerializerV2.h"
#include "WebInput.h"
#include "WebPlay.h"
#include "WebRender.h"

#include <cstdio>
#include <emscripten/emscripten.h>
#include <filesystem>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::string logLines;

// the live session the page drives: WebPlay steps the datamodel, WebRender
// draws it. both are created by rbx_play_start and torn down by rbx_play_stop.
struct Session
{
	std::shared_ptr<RBX::DataModel> dataModel;
	std::unique_ptr<RBX::Web::WebPlay> play;
	std::unique_ptr<RBX::Web::WebRender> render;
};

Session session;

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
			if ((unsigned char) c < 0x20) {
				char buffer[8];
				std::snprintf(buffer, sizeof(buffer), "\\u%04x", (unsigned char) c);
				result += buffer;
			}
			else {
				result += c;
			}
		}
	}

	return result;
}

void writeTree(std::string& out, RBX::Instance* instance, int& count)
{
	++count;

	out += "{\"className\":\"";
	out += escapeJson(instance->getClassName().toString());
	out += "\",\"name\":\"";
	out += escapeJson(instance->getName());
	out += "\"";

	const std::shared_ptr<const std::vector<std::shared_ptr<RBX::Instance>>> children = instance->getChildren2();
	if (children && !children->empty()) {
		out += ",\"children\":[";
		bool first = true;
		for (const std::shared_ptr<RBX::Instance>& child : *children) {
			if (!first) {
				out += ",";
			}
			first = false;
			writeTree(out, child.get(), count);
		}
		out += "]";
	}

	out += "}";
}

class PageLog : public RBX::Listener<RBX::StandardOut, RBX::StandardOutMessage>
{
public:
	PageLog() : standardOut(RBX::StandardOut::singleton())
	{
		std::scoped_lock lock(RBX::StandardOut::singleton()->sync);
		RBX::startListening(standardOut, this);
	}

	~PageLog() override
	{
		std::scoped_lock lock(RBX::StandardOut::singleton()->sync);
		RBX::stopListening(standardOut, this);
	}

protected:
	void onEvent(const RBX::StandardOut*, RBX::StandardOutMessage event) override
	{
		const char* kind = event.type >= RBX::MESSAGE_ERROR     ? "error"
						   : event.type >= RBX::MESSAGE_WARNING ? "warn"
																: "log";
		logLines += kind;
		logLines += '\t';
		logLines += event.message;
		logLines += '\n';
	}

private:
	std::shared_ptr<RBX::StandardOut> standardOut;
};

} // namespace

extern "C"
{

	// starts a live session on the page canvas: load the place, bring the
	// renderer up on the webgl2 context, and start the character. returns
	// {"ok": true, "instances": n} or {"error": "..."}.
	EMSCRIPTEN_KEEPALIVE const char* rbx_play_start(const char* xml, int width, int height)
	{
		static std::string report;
		report.clear();

		PageLog pageLog;


		try {
			RBX::Profiling::init(true);

			std::error_code fsError;
			std::filesystem::create_directories("/content", fsError);
			RBX::ContentProvider::singleton().setAssetFolder("/content");

			static RBX::FactoryRegistrator registerFactoryObjects;

			session.play.reset(new RBX::Web::WebPlay());
			std::string error;
			if (!session.play->load(xml ? xml : "", error)) {
				report = "{\"error\":\"" + escapeJson(error) + "\"}";
				session.play.reset();
				return report.c_str();
			}

			session.play->createInput();
			session.play->step(1.0f / 60.0f);

			session.render.reset(new RBX::Web::WebRender());
			if (!session.render->attach(session.play->getDataModel(), width, height, error)) {
				report = "{\"error\":\"" + escapeJson(error) + "\"}";
				session.render.reset();
				return report.c_str();
			}


			// draw one frame straight away so the page has something up before
			// the first animation frame arrives
			session.render->render();

			int count = 0;
			std::string tree;
			writeTree(tree, session.play->getDataModel().get(), count);

			report = "{\"ok\":true,\"instanceCount\":" + std::to_string(count) + ",\"log\":\"";
			report += escapeJson(logLines);
			report += "\",\"tree\":";
			report += tree;
			report += "}";
		}
		catch (const std::exception& e) {
			report = "{\"error\":\"" + escapeJson(e.what()) + "\"}";
			session.render.reset();
			session.play.reset();
		}

		return report.c_str();
	}

	// one frame: step the datamodel by dt seconds and draw it
	EMSCRIPTEN_KEEPALIVE void rbx_play_step(float dt)
	{
		if (session.play) {
			session.play->step(dt);
		}
		if (session.render) {
			session.render->render();
		}
	}

	EMSCRIPTEN_KEEPALIVE void rbx_play_resize(int width, int height)
	{
		if (session.render) {
			session.render->resize(width, height);
		}
		if (session.play) {
			if (RBX::Web::WebInput* input = session.play->getInput()) {
				input->setViewportSize(width, height);
			}
		}
	}

	EMSCRIPTEN_KEEPALIVE void rbx_play_stop()
	{
		session.render.reset();
		session.play.reset();
		session.dataModel.reset();
	}

	// loads one place document and returns {"log": "...", "tree": {...}} or
	// {"error": "..."}. the page feeds the whole xml in and reads json back.
	EMSCRIPTEN_KEEPALIVE const char* rbx_load_place(const char* xml, int runScripts)
	{
		logLines.clear();

		static std::string report;
		report.clear();

		PageLog pageLog;

		try {
			RBX::Profiling::init(true);

			// a browser has no install directory, so the virtual fs stands in
			std::error_code fsError;
			std::filesystem::create_directories("/content", fsError);
			RBX::ContentProvider::singleton().setAssetFolder("/content");

			static RBX::FactoryRegistrator registerFactoryObjects;

			std::shared_ptr<RBX::DataModel> dataModel = RBX::DataModel::createDataModel();

			{
				std::istringstream stream(xml);
				SerializerV2 serializer;
				serializer.loadXML(stream, dataModel.get());
			}

			if (runScripts) {
				RBX::DataModel::Lock lock(dataModel);
				if (RBX::ScriptContext* context = dataModel->create<RBX::ScriptContext>()) {
					context->executeInNewThread(
						RBX::Security::GameScript, "print('web boot: scripts are live')", "webboot"
					);
				}
			}

			dataModel->step(1.0f / 60.0f);

			int count = 0;
			report = "{\"log\":\"";
			report += escapeJson(logLines);
			report += "\",\"instanceCount\":";
			std::string tree;
			writeTree(tree, dataModel.get(), count);
			report += std::to_string(count);
			report += ",\"tree\":";
			report += tree;
			report += "}";

			RBX::DataModel::closeDataModel(dataModel, false);
		}
		catch (const std::exception& e) {
			report = "{\"error\":\"";
			report += escapeJson(e.what());
			report += "\"}";
		}

		return report.c_str();
	}
}
