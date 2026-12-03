#ifndef OGRE_DATASTREAM_H
#define OGRE_DATASTREAM_H

#include "OgrePrerequisites.h"

namespace Ogre {

class DataStream
{
public:
	DataStream() {}
	virtual ~DataStream() {}

	static DataStream* loadFromMemory(const String& data);

	virtual size_t read(void* buf, size_t count) { (void) buf; (void) count; return 0; }
	virtual void skip(long count) { (void) count; }
	virtual void seek(size_t pos) { (void) pos; }
	virtual size_t tell(void) const { return 0; }
	virtual bool eof(void) const { return true; }
	virtual void close(void) {}

	size_t size(void) const { return mSize; }

	String getAsString(void)
	{
		String out;
		out.resize(mSize);
		if (!out.empty()) {
			read(&out[0], mSize);
		}
		return out;
	}

	String getLine(bool trimAfter = true)
	{
		(void) trimAfter;
		return String();
	}

	const String& getName(void) const { return mName; }

protected:
	size_t mSize = 0;
	String mName;
};

class MemoryDataStream : public DataStream
{
public:
	MemoryDataStream() { mStream = &mContent; mSize = 0; }
	explicit MemoryDataStream(const String& data) : mContent(data), mOffset(0)
	{
		mStream = &mContent;
		mSize = data.size();
	}

	size_t read(void* buf, size_t count) override
	{
		const size_t remaining = mContent.size() - mOffset;
		if (count > remaining) {
			count = remaining;
		}
		if (count != 0) {
			memcpy(buf, mContent.data() + mOffset, count);
			mOffset += count;
		}
		return count;
	}

	size_t tell(void) const override { return mOffset; }
	void seek(size_t pos) override { mOffset = pos < mContent.size() ? pos : mContent.size(); }
	bool eof(void) const override { return mOffset >= mContent.size(); }

private:
	String mContent;
	size_t mOffset = 0;
	String* mStream = nullptr;
};

} // namespace Ogre

#endif
