#include "OgreString.h"
#include "OgreStringConverter.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>

namespace Ogre {

const String StringUtil::BLANK;

String StringUtil::toLowerCase(const String& str)
{
	String result = str;
	for (size_t i = 0; i < result.size(); i++) {
		result[i] = (char) tolower((unsigned char) result[i]);
	}
	return result;
}

String StringUtil::toUpperCase(const String& str)
{
	String result = str;
	for (size_t i = 0; i < result.size(); i++) {
		result[i] = (char) toupper((unsigned char) result[i]);
	}
	return result;
}

void StringUtil::trim(String& str, bool left, bool right)
{
	const String whitespace = " \t\r\n";
	if (left) {
		size_t found = str.find_first_not_of(whitespace);
		if (found != String::npos) {
			str.erase(0, found);
		}
		else {
			str.clear();
			return;
		}
	}
	if (right) {
		size_t found = str.find_last_not_of(whitespace);
		if (found != String::npos) {
			str.erase(found + 1);
		}
	}
}

std::vector<String> StringUtil::split(const String& str, const String& delims, unsigned int maxSplits)
{
	std::vector<String> ret;
	unsigned int numSplits = 0;
	size_t start, pos;
	start = pos = 0;
	while (pos != String::npos) {
		pos = str.find_first_of(delims, start);
		if (pos == start) {
			start = pos + 1;
		}
		else if (pos == String::npos || (maxSplits && numSplits == maxSplits)) {
			ret.push_back(str.substr(start));
			break;
		}
		else {
			ret.push_back(str.substr(start, pos - start));
			start = pos + 1;
		}
		++numSplits;
	}
	return ret;
}

StringVector StringUtil::tokenise(const String& str, const String& delims, const String& trimChars)
{
	StringVector ret;
	String remaining = str;
	while (!remaining.empty()) {
		size_t start = remaining.find_first_not_of(delims);
		if (start == String::npos) {
			break;
		}
		size_t end = remaining.find_first_of(delims, start);
		String token = remaining.substr(start, end == String::npos ? String::npos : end - start);
		trim(token);
		if (!token.empty()) {
			ret.push_back(token);
		}
		if (end == String::npos) {
			break;
		}
		remaining = remaining.substr(end);
		(void) trimChars;
	}
	return ret;
}

static bool matchImpl(const char* str, const char* pattern, bool caseSensitive)
{
	for (;;) {
		if (!*pattern) {
			return !*str;
		}
		if (*pattern == '*') {
			pattern++;
			if (!*pattern) {
				return true;
			}
			for (; *str; str++) {
				if (matchImpl(str, pattern, caseSensitive)) {
					return true;
				}
			}
			return matchImpl(str, pattern, caseSensitive);
		}
		if (!*str) {
			return false;
		}
		char a = *str;
		char b = *pattern;
		if (!caseSensitive) {
			a = (char) tolower((unsigned char) a);
			b = (char) tolower((unsigned char) b);
		}
		if (b != '?' && a != b) {
			return false;
		}
		str++;
		pattern++;
	}
}

bool StringUtil::match(const String& str, const String& pattern, bool caseSensitive)
{
	return matchImpl(str.c_str(), pattern.c_str(), caseSensitive);
}

bool StringUtil::startsWith(const String& str, const String& pattern, bool caseSensitive)
{
	if (str.size() < pattern.size()) {
		return false;
	}
	String head = str.substr(0, pattern.size());
	if (caseSensitive) {
		return head == pattern;
	}
	return toLowerCase(head) == toLowerCase(pattern);
}

bool StringUtil::endsWith(const String& str, const String& pattern, bool caseSensitive)
{
	if (str.size() < pattern.size()) {
		return false;
	}
	String tail = str.substr(str.size() - pattern.size());
	if (caseSensitive) {
		return tail == pattern;
	}
	return toLowerCase(tail) == toLowerCase(pattern);
}

void StringUtil::splitFilename(const String& qualifiedName, String& outBasename, String& outPath)
{
	String name = qualifiedName;
	size_t i = name.find_last_of(":\\/");
	if (i == String::npos) {
		outPath = StringUtil::BLANK;
		outBasename = name;
	}
	else {
		outPath = name.substr(0, i + 1);
		outBasename = name.substr(i + 1);
		if (outBasename.empty() && !outPath.empty()) {
			outPath = outPath.substr(0, outPath.size() - 1);
		}
	}
}

String StringUtil::standardisePath(const String& init)
{
	String path = init;
	for (size_t i = 0; i < path.size(); i++) {
		if (path[i] == '\\') {
			path[i] = '/';
		}
	}
	if (!path.empty() && path.back() != '/') {
		path += '/';
	}
	return path;
}

} // namespace Ogre
