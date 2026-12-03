#ifndef OGRE_STRING_H
#define OGRE_STRING_H

#include "OgrePrerequisites.h"

#include <sstream>

namespace Ogre {

class StringUtil
{
public:
	static const String BLANK;

	static String toLowerCase(const String& str);
	static String toUpperCase(const String& str);
	static void trim(String& str, bool left = true, bool right = true);
	static std::vector<String> split(const String& str, const String& delims = "\t\n ", unsigned int maxSplits = 0);
	static StringVector tokenise(const String& str, const String& delims = "\t\n ", const String& trimChars = " ");
	static bool match(const String& str, const String& pattern, bool caseSensitive = true);
	static bool startsWith(const String& str, const String& pattern, bool caseSensitive = true);
	static bool endsWith(const String& str, const String& pattern, bool caseSensitive = true);
	static void splitFilename(const String& qualifiedName, String& outBasename, String& outPath);
	static String standardisePath(const String& init);
};

} // namespace Ogre

#endif
