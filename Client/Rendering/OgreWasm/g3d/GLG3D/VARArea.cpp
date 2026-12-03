#include "GLG3D/VARArea.h"

#include <cstring>

namespace G3D {

VARAreaRef VARArea::create(size_t size, UsageHint hint)
{
	(void) hint;
	VARAreaRef area = new VARArea();
	area->mBytes.resize(size + 16);
	return area;
}

VARAreaRef VARArea::create(const void* data, size_t size, UsageHint hint)
{
	(void) hint;
	VARAreaRef area = new VARArea();
	area->mBytes.resize(size + 16);
	memcpy(&area->mBytes[0], data, size);
	area->mAllocated = size;
	return area;
}

VARArea::~VARArea() = default;

void* VARArea::alloc(size_t bytes)
{
	bytes = (bytes + 3) & ~size_t(3);
	if (mAllocated + bytes > mBytes.size()) {
		return nullptr;
	}
	void* pointer = &mBytes[mAllocated];
	mAllocated += bytes;
	return pointer;
}

void VARArea::reset()
{
	mAllocated = 0;
	mGeneration++;
}

} // namespace G3D
