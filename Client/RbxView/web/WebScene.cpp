// the page draws the world itself, so the wasm side hands over a flat
// snapshot of every part each frame: where it is, how big, what colour.
#include "WebScene.h"

#include "util/SurfaceType.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"

#include <G3D/CoordinateFrame.h>
#include <algorithm>
#include <cstdio>
#include <string>
#include <G3D/Matrix3.h>

namespace RBX {
namespace Web {

namespace {

const char* shapeName(Part::PartType type)
{
	switch (type) {
	case Part::BALL_PART:
		return "ball";
	case Part::CYLINDER_PART:
		return "cylinder";
	default:
		return "block";
	}
}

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

void appendNumber(std::string& out, float value)
{
	char buffer[32];
	std::snprintf(buffer, sizeof(buffer), "%.4g", value);
	out += buffer;
}

void appendPart(std::string& out, PartInstance* part, bool& first)
{
	const G3D::CoordinateFrame& cframe = part->getCoordinateFrame();
	const G3D::Vector3& size = part->getPartSizeXml();
	const G3D::Color4 color = part->getColor().color4();

	if (!first) {
		out += ',';
	}
	first = false;

	out += "{\"shape\":\"";
	out += shapeName(part->getPartType());
	out += "\",\"name\":\"";
	out += escapeJson(part->getName());
	out += "\",\"size\":[";
	appendNumber(out, size.x);
	out += ',';
	appendNumber(out, size.y);
	out += ',';
	appendNumber(out, size.z);
	out += "],\"position\":[";
	appendNumber(out, cframe.translation.x);
	out += ',';
	appendNumber(out, cframe.translation.y);
	out += ',';
	appendNumber(out, cframe.translation.z);
	out += "],\"rotation\":[";
	for (int row = 0; row < 3; ++row) {
		for (int column = 0; column < 3; ++column) {
			if (row != 0 || column != 0) {
				out += ',';
			}
			appendNumber(out, cframe.rotation[row][column]);
		}
	}
	out += "],\"corners\":[";
	for (int corner = 0; corner < 8; ++corner) {
		const G3D::Vector3 point = cframe.pointToWorldSpace(G3D::Vector3(
			(corner & 1) ? size.x : -size.x,
			(corner & 2) ? size.y : -size.y,
			(corner & 4) ? size.z : -size.z
		) * 0.5f);
		if (corner != 0) {
			out += ',';
		}
		appendNumber(out, point.x);
		out += ',';
		appendNumber(out, point.y);
		out += ',';
		appendNumber(out, point.z);
	}
	out += "],\"color\":\"#";
	char hex[8];
	const int red = static_cast<int>(std::clamp(color.r, 0.0f, 1.0f) * 255.0f);
	const int green = static_cast<int>(std::clamp(color.g, 0.0f, 1.0f) * 255.0f);
	const int blue = static_cast<int>(std::clamp(color.b, 0.0f, 1.0f) * 255.0f);
	std::snprintf(hex, sizeof(hex), "%02x%02x%02x", red, green, blue);
	out += hex;
	out += '"';
	out += ",\"transparency\":";
	appendNumber(out, part->getTransparencyXml());
	out += '}';
}

} // namespace

void writeScene(std::string& out, Workspace* workspace, const char* cameraJson)
{
	out += "{\"camera\":";
	out += cameraJson;
	out += ",\"parts\":[";

	bool first = true;
	workspace->visitDescendents([&out, &first](const std::shared_ptr<Instance>& instance) {
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance.get())) {
			appendPart(out, part, first);
		}
	});

	out += "]}";
}

} // namespace Web
} // namespace RBX
