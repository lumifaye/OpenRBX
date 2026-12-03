#include "OgreStringConverter.h"

#include <cstdio>
#include <cstdlib>

namespace Ogre {

namespace {

template <typename T>
String numberToString(T val)
{
	char buffer[64];
	snprintf(buffer, sizeof(buffer), "%ld", (long) val);
	return String(buffer);
}

} // namespace

String StringConverter::toString(int val) { return numberToString(val); }
String StringConverter::toString(unsigned int val) { return numberToString(val); }
String StringConverter::toString(long val) { return numberToString(val); }
String StringConverter::toString(unsigned long val) { return numberToString(val); }

String StringConverter::toString(float val, unsigned short precision, unsigned short width, char fill, std::ios_base::fmtflags flags)
{
	(void) width;
	(void) fill;
	(void) flags;
	char buffer[64];
	snprintf(buffer, sizeof(buffer), "%.*f", (int) precision, (double) val);
	return String(buffer);
}

String StringConverter::toString(double val, unsigned short precision, unsigned short width, char fill, std::ios_base::fmtflags flags)
{
	(void) width;
	(void) fill;
	(void) flags;
	char buffer[64];
	snprintf(buffer, sizeof(buffer), "%.*f", (int) precision, val);
	return String(buffer);
}

String StringConverter::toString(bool val) { return val ? String("true") : String("false"); }
String StringConverter::toString(Real val, unsigned short precision) { return toString((float) val, precision, 0, (char) 32, std::ios_base::fmtflags(0)); }

int StringConverter::parseInt(const String& val) { return atoi(val.c_str()); }
unsigned int StringConverter::parseUnsignedInt(const String& val) { return (unsigned int) strtoul(val.c_str(), nullptr, 10); }
long StringConverter::parseLong(const String& val) { return strtol(val.c_str(), nullptr, 10); }
Real StringConverter::parseReal(const String& val) { return (Real) atof(val.c_str()); }
bool StringConverter::parseBool(const String& val)
{
	String lower = val;
	for (size_t i = 0; i < lower.size(); i++) {
		lower[i] = (char) tolower((unsigned char) lower[i]);
	}
	return lower == "true" || lower == "yes" || lower == "1";
}

String StringConverter::trim(const String& str, bool left, bool right)
{
	const String whitespace = " \t\r\n";
	size_t begin = 0;
	size_t end = str.size();
	if (left) {
		while (begin < end && whitespace.find(str[begin]) != String::npos) {
			begin++;
		}
	}
	if (right) {
		while (end > begin && whitespace.find(str[end - 1]) != String::npos) {
			end--;
		}
	}
	return str.substr(begin, end - begin);
}

} // namespace Ogre
