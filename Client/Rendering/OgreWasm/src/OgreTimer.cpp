#include "OgreTimer.h"

namespace Ogre {

namespace {

long long elapsedMicroseconds(const std::chrono::steady_clock::time_point& start)
{
	return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - start).count();
}

} // namespace

Timer::Timer()
{
	reset();
}

void Timer::reset(void)
{
	mStart = std::chrono::steady_clock::now();
}

unsigned long Timer::getMilliseconds(void)
{
	return (unsigned long) (elapsedMicroseconds(mStart) / 1000);
}

unsigned long Timer::getMicroseconds(void)
{
	return (unsigned long) elapsedMicroseconds(mStart);
}

Real Timer::getSeconds(void)
{
	return (Real) (elapsedMicroseconds(mStart) / 1000000.0);
}

unsigned long Timer::getMillisecondsCPU(void) { return getMilliseconds(); }
unsigned long Timer::getMicrosecondsCPU(void) { return getMicroseconds(); }
Real Timer::getSecondsCPU(void) { return getSeconds(); }

} // namespace Ogre
