#ifndef GLG3D_VAR_H
#define GLG3D_VAR_H

#include "G3D/Array.h"
#include "G3D/ReferenceCount.h"
#include "G3D/platform.h"
#include "GLG3D/VARArea.h"

#include <cstring>

namespace G3D {

class RenderDevice;

/** a range of a VARArea: vertices, normals, texture coordinates */
class VAR
{
public:
	VAR() {}

	template <class T>
	VAR(const T* sourcePtr, int numElements, VARAreaRef area)
	{
		bind(sourcePtr, numElements, area, sizeof(T));
	}

	template <class T>
	VAR(const Array<T>& source, VARAreaRef area)
	{
		bind(source.getCArray(), (int) source.size(), area, sizeof(T));
	}

	void bind(const void* sourcePtr, int numElements, VARAreaRef area, size_t elementSize);

	template <class T>
	void update(const T* sourcePtr, int numElements)
	{
		update(sourcePtr, numElements, sizeof(T));
	}

	template <class T>
	void update(const Array<T>& source)
	{
		update(source.getCArray(), (int) source.size(), sizeof(T));
	}

	void update(const void* sourcePtr, int numElements, size_t elementSize);

	template <class T>
	void set(int index, const T& value)
	{
		if (index < 0 || (size_t) (index * sizeof(T) + sizeof(T)) > mBytes) {
			return;
		}
		memcpy((unsigned char*) mPointer + index * sizeof(T), &value, sizeof(T));
	}

	bool valid() const { return mPointer != nullptr && mNumElements > 0; }
	int numElements() const { return mNumElements; }
	size_t elementSize() const { return mElementSize; }
	void* pointer() const { return mPointer; }
	VARAreaRef area() const { return mArea; }

	bool operator==(const VAR& other) const { return mPointer == other.mPointer && mNumElements == other.mNumElements; }
	bool operator!=(const VAR& other) const { return !operator==(other); }

private:
	VARAreaRef mArea;
	void* mPointer = nullptr;
	size_t mElementSize = 0;
	int mNumElements = 0;
	size_t mBytes = 0;
	uint64 mGeneration = 0;
};

} // namespace G3D

#endif
