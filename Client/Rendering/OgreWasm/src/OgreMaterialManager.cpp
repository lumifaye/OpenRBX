#include "OgreMaterialManager.h"

#include "OgreDataStream.h"
#include "OgreStringConverter.h"
#include <cstdio>

namespace Ogre {

static MaterialManager* sMaterialManager = nullptr;

MaterialManager& MaterialManager::getSingleton(void)
{
	if (sMaterialManager == nullptr) {
		sMaterialManager = new MaterialManager();
	}
	return *sMaterialManager;
}

MaterialManager* MaterialManager::getSingletonPtr(void)
{
	return &getSingleton();
}

void MaterialManager::parseScript(const std::shared_ptr<DataStream>& streamPtr, const String& groupName)
{
	parseScript(streamPtr.get(), groupName);
}

void MaterialManager::parseScript(DataStream* stream, const String& groupName)
{
	if (stream == nullptr) {
		return;
	}

	const String script = stream->getAsString();
	size_t pos = 0;
	MaterialPtr current;

	while (pos < script.size()) {
		size_t end = script.find('\n', pos);
		if (end == String::npos) {
			end = script.size();
		}
		String line = script.substr(pos, end - pos);
		pos = end + 1;

		size_t first = line.find_first_not_of(" \t\r");
		if (first == String::npos) {
			continue;
		}
		line = line.substr(first);

		if (line.compare(0, 9, "material ") == 0) {
			String name = line.substr(9);
			size_t colon = name.find(':');
			if (colon != String::npos) {
				name = name.substr(0, colon);
			}
			while (!name.empty() && (name[name.size() - 1] == ' ' || name[name.size() - 1] == '\r')) {
				name.erase(name.size() - 1);
			}
			current = create(name, groupName);
			continue;
		}

		if (current.isNull()) {
			continue;
		}

		// only the hand-written effect materials show up here, so line by line
		// is enough to rebuild them: textures, colours and blending
		if (line.compare(0, 8, "texture ") == 0) {
			String rest = line.substr(8);
			while (!rest.empty() && (rest[rest.size() - 1] == ' ' || rest[rest.size() - 1] == '\r')) {
				rest.erase(rest.size() - 1);
			}
			current->getTechnique(0)->getPass(0)->createTextureUnitState(rest);
		}
		else if (line.compare(0, 8, "diffuse ") == 0) {
			Real r = 0, g = 0, b = 0, a = 1;
			sscanf(line.c_str() + 8, "%f %f %f %f", &r, &g, &b, &a);
			current->setDiffuse(r, g, b, a);
		}
		else if (line.compare(0, 8, "ambient ") == 0) {
			Real r = 0, g = 0, b = 0;
			sscanf(line.c_str() + 8, "%f %f %f", &r, &g, &b);
			current->setAmbient(r, g, b);
		}
		else if (line.compare(0, 15, "lighting off\r") == 0 || line.compare(0, 12, "lighting off") == 0) {
			current->setLightingEnabled(false);
		}
	}

	stream->close();
	delete stream;
}

} // namespace Ogre
