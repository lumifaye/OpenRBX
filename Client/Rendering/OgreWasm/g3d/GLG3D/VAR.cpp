#include "GLG3D/VAR.h"

#include <cstring>

namespace G3D {

void VAR::bind(const void* sourcePtr, int numElements, VARAreaRef area, size_t elementSize)
{
	mArea = area;
	if (area.isNull() || numElements <= 0 || elementSize == 0) {
		mPointer = nullptr;
		mNumElements = 0;
		return;
	}

	mBytes = (size_t) numElements * elementSize;
	mPointer = area->alloc(mBytes);
	if (mPointer == nullptr) {
		mNumElements = 0;
		return;
	}

	if (sourcePtr != nullptr) {
		memcpy(mPointer, sourcePtr, mBytes);
	}
	else {
		memset(mPointer, 0, mBytes);
	}

	mElementSize = elementSize;
	mNumElements = numElements;
	mGeneration = area->currentGeneration();
}

void VAR::update(const void* sourcePtr, int numElements, size_t elementSize)
{
	if (mPointer == nullptr || sourcePtr == nullptr) {
		return;
	}

	size_t bytes = (size_t) numElements * elementSize;
	if (bytes > mBytes) {
		bytes = mBytes;
	}
	memcpy(mPointer, sourcePtr, bytes);
	mNumElements = (int) (bytes / (elementSize == 0 ? 1 : elementSize));
	mElementSize = elementSize;
}

} // namespace G3D
