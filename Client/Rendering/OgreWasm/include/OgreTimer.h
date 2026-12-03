#ifndef OGRE_TIMER_H
#define OGRE_TIMER_H

#include "OgrePrerequisites.h"

#include <chrono>

namespace Ogre {

/** wall clock in microseconds and seconds, the two the client asks for */
class Timer
{
public:
	Timer();

	void reset(void);
	unsigned long getMilliseconds(void);
	unsigned long getMicroseconds(void);
	Real getSeconds(void);
	unsigned long getMillisecondsCPU(void);
	unsigned long getMicrosecondsCPU(void);
	Real getSecondsCPU(void);

private:
	std::chrono::steady_clock::time_point mStart;
};

} // namespace Ogre

#endif
