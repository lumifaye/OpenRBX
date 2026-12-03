#include "OgreLog.h"

#include <cstdio>

namespace Ogre {

namespace {

void writeLine(const String& message)
{
	fputs(message.c_str(), stdout);
	if (message.empty() || message.back() != '\n') {
		fputc('\n', stdout);
	}
}

} // namespace

void Log::logMessage(const String& message, LogMessageLevel lml, bool maskDebug)
{
	if (lml == LML_TRIVIAL) {
		return;
	}

	if (maskDebug && !mDebugOut) {
		return;
	}

	writeLine(message);
}

LogManager& LogManager::getSingleton(void)
{
	static LogManager manager;
	return manager;
}

LogManager* LogManager::getSingletonPtr(void)
{
	return &getSingleton();
}

Log* LogManager::createLog(const String& name, bool defaultLog, bool debuggerOutput, bool suppressFileOutput)
{
	Log* log = new Log(name, debuggerOutput, suppressFileOutput);
	mLogs.push_back(log);
	if (defaultLog || mDefaultLog == nullptr) {
		mDefaultLog = log;
	}
	return log;
}

void LogManager::destroyLog(Log* log)
{
	for (size_t i = 0; i < mLogs.size(); i++) {
		if (mLogs[i] == log) {
			mLogs.erase(mLogs.begin() + i);
			break;
		}
	}
	if (mDefaultLog == log) {
		mDefaultLog = mLogs.empty() ? nullptr : mLogs.back();
	}
	delete log;
}

void LogManager::logMessage(const String& message, LogMessageLevel lml)
{
	if (mDefaultLog != nullptr) {
		mDefaultLog->logMessage(message, lml);
	}
	else {
		writeLine(message);
	}
}

void LogManager::logMessage(LogMessageLevel lml, const String& message)
{
	logMessage(message, lml);
}

} // namespace Ogre
