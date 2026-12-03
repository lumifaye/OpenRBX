#ifndef OGRE_STRINGCONVERTER_H
#define OGRE_STRINGCONVERTER_H

#include "OgrePrerequisites.h"

#include <ios>

namespace Ogre {

class StringConverter
{
public:
	static String toString(int val);
	static String toString(unsigned int val);
	static String toString(long val);
	static String toString(unsigned long val);
	static String toString(float val, unsigned short precision = 6, unsigned short width = 0, char fill = ' ',
		std::ios_base::fmtflags flags = std::ios_base::fmtflags(0));
	static String toString(double val, unsigned short precision = 6, unsigned short width = 0, char fill = ' ',
		std::ios_base::fmtflags flags = std::ios_base::fmtflags(0));
	static String toString(bool val);
	static String toString(Real val, unsigned short precision = 6);

	static int parseInt(const String& val);
	static unsigned int parseUnsignedInt(const String& val);
	static long parseLong(const String& val);
	static Real parseReal(const String& val);
	static bool parseBool(const String& val);
	static bool isDigit(char c) { return c >= '0' && c <= '9'; }

	static String trim(const String& str, bool left = true, bool right = true);
};

} // namespace Ogre

#include "OgreString.h"

#endif
