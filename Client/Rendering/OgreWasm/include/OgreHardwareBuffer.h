#ifndef OGRE_HARDWAREBUFFER_H
#define OGRE_HARDWAREBUFFER_H

#include "OgrePrerequisites.h"

namespace Ogre {

class HardwareBuffer : public std::enable_shared_from_this<HardwareBuffer>
{
public:
	enum Usage
	{
		HBU_STATIC = 1,
		HBU_STATIC_WRITE_ONLY = 2,
		HBU_DYNAMIC = 3,
		HBU_DYNAMIC_WRITE_ONLY = 4,
		HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE = 5
	};

	HardwareBuffer(size_t size, Usage usage) : mSize(size), mUsage(usage) {}
	virtual ~HardwareBuffer() = default;

	size_t getSizeInBytes() const { return mSize; }
	Usage getUsage() const { return mUsage; }

private:
	size_t mSize;
	Usage mUsage;
};

typedef std::shared_ptr<HardwareBuffer> HardwareBufferSharedPtr;

} // namespace Ogre

#endif
