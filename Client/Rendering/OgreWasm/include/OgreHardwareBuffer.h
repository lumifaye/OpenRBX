#ifndef OGRE_HARDWAREBUFFER_H
#define OGRE_HARDWAREBUFFER_H

#include "OgrePrerequisites.h"

namespace Ogre {

/** the buffer keeps a copy of its bytes so the device can upload them the
    first time a draw needs them, and again whenever the client rewrites them */
class HardwareBuffer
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

	HardwareBuffer(size_t size, Usage usage) : mSize(size), mUsage(usage) { mData.resize(size, 0); }
	virtual ~HardwareBuffer() = default;

	size_t getSizeInBytes() const { return mSize; }
	Usage getUsage() const { return mUsage; }

	static bool isWriteOnly(Usage usage) { return usage == HBU_STATIC_WRITE_ONLY || usage == HBU_DYNAMIC_WRITE_ONLY; }

	/** copies count bytes in, returns false if it did not fit */
	virtual void writeData(size_t offset, size_t length, const void* source, bool discardWholeBuffer = false)
	{
		(void) discardWholeBuffer;
		if (source == nullptr || offset >= mSize) {
			return;
		}
		if (offset + length > mSize) {
			length = mSize - offset;
		}
		memcpy(&mData[offset], source, length);
		mDirty = true;
	}

	virtual void readData(size_t offset, size_t length, void* dest) const
	{
		if (dest == nullptr || offset >= mSize) {
			return;
		}
		if (offset + length > mSize) {
			length = mSize - offset;
		}
		memcpy(dest, &mData[offset], length);
	}

	virtual void* lock(size_t offset, size_t length, int options = 0)
	{
		(void) options;
		if (offset >= mSize) {
			return nullptr;
		}
		if (offset + length > mSize) {
			length = mSize - offset;
		}
		mDirty = true;
		return &mData[offset];
	}

	virtual void unlock(void) {}
	virtual void copyData(HardwareBuffer& srcBuffer) { memcpy(&mData[0], srcBuffer.mData.data(), mSize); }
	void suppressHardwareUpdate(bool suppress) { (void) suppress; }

	const unsigned char* getData(void) const { return &mData[0]; }
	unsigned char* getData(void) { return &mData[0]; }
	bool isDirty(void) const { return mDirty; }
	void markClean(void) { mDirty = false; }

	/** the webgl buffer, handed out by the device on first use */
	unsigned int getHandle(void) const { return mHandle; }
	void setHandle(unsigned int handle) const { mHandle = handle; }

protected:
	std::vector<unsigned char> mData;
	mutable unsigned int mHandle = 0;
	size_t mSize;
	Usage mUsage;
	mutable bool mDirty = true;
};

typedef std::shared_ptr<HardwareBuffer> HardwareBufferSharedPtr;

} // namespace Ogre

#endif
