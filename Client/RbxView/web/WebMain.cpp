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

#include <cstdio>
#include <filesystem>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include <emscripten/emscripten.h>

namespace {

std::string logLines;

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

// place files can hold control characters in names; the page shows them on
// one line, so they collapse to spaces
std::string displayName(const std::string& name)
{
	std::string result = name;
	for (char& c : result) {
		if ((unsigned char) c < 0x20 || c == 0x7f) {
			c = ' ';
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
	out += escapeJson(displayName(instance->getName()));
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
		const char* kind = event.type >= RBX::MESSAGE_ERROR ? "error"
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

extern "C" {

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

		// a browser has no install directory, so the virtual fs stands in. this
		// runs before the content provider's constructor looks the folder up.
		std::error_code fsError;
		std::filesystem::create_directories("/content", fsError);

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
				context->executeInNewThread(RBX::Security::GameScript, "print('web boot: scripts are live')", "webboot");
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
