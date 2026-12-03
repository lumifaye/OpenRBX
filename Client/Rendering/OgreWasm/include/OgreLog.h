#ifndef OGRE_LOG_H
#define OGRE_LOG_H

#include "OgrePrerequisites.h"

namespace Ogre {

enum LogMessageLevel
{
	LML_TRIVIAL = 0,
	LML_NORMAL = 1,
	LML_CRITICAL = 2
};

/** the log writes to stdout, where the page's console picks it up */
class Log
{
public:
	Log(const String& name, bool debuggerOutput = true, bool suppressFileOutput = false)
		: mName(name), mDebugOut(debuggerOutput)
	{
	}

	void logMessage(const String& message, LogMessageLevel lml = LML_NORMAL, bool maskDebug = false);

private:
	String mName;
	bool mDebugOut;
};

class LogManager
{
public:
	static LogManager& getSingleton(void);
	static LogManager* getSingletonPtr(void);

	Log* createLog(const String& name, bool defaultLog = false, bool debuggerOutput = true, bool suppressFileOutput = false);
	void destroyLog(Log* log);
	Log* getDefaultLog(void) { return mDefaultLog; }
	void logMessage(const String& message, LogMessageLevel lml = LML_NORMAL);
	void logMessage(LogMessageLevel lml, const String& message);

private:
	LogManager() {}

	Log* mDefaultLog = nullptr;
	std::vector<Log*> mLogs;
	std::vector<String> mLines;
};

} // namespace Ogre

#endif
