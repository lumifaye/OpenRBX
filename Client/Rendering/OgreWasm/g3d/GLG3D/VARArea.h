#ifndef GLG3D_VARAREA_H
#define GLG3D_VARAREA_H

#include "G3D/ReferenceCount.h"

#include <cstddef>
#include <cstring>
#include <vector>

namespace G3D {

class RenderDevice;

typedef ReferenceCountedPointer<class VARArea> VARAreaRef;

/** system memory that VARs point into, sized the way the client asks */
class VARArea : public ReferenceCountedObject
{
public:
	enum UsageHint
	{
		WRITE_ONCE,
		WRITE_EVERY_FEW_FRAMES,
		WRITE_EVERY_FRAME
	};

	static VARAreaRef create(size_t size, UsageHint hint = WRITE_ONCE);
	static VARAreaRef create(const void* data, size_t size, UsageHint hint = WRITE_ONCE);

	~VARArea() override;

	void* alloc(size_t bytes);
	void reset();
	void finish() {}

	uint64 currentGeneration() const { return mGeneration; }
	size_t size() const { return mBytes.size(); }

	void* basePointer() { return mBytes.empty() ? nullptr : &mBytes[0]; }

private:
	VARArea() {}

	std::vector<unsigned char> mBytes;
	size_t mAllocated = 0;
	uint64 mGeneration = 1;
};

} // namespace G3D

#endif
