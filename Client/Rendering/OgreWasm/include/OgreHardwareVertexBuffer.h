#ifndef OGRE_HARDWAREVERTEXBUFFER_H
#define OGRE_HARDWAREVERTEXBUFFER_H

#include "OgreHardwareBuffer.h"

namespace Ogre {

class HardwareVertexBuffer : public HardwareBuffer
{
public:
	HardwareVertexBuffer(size_t vertexSize, size_t numVertices, Usage usage)
		: HardwareBuffer(vertexSize * numVertices, usage), mVertexSize(vertexSize), mNumVertices(numVertices)
	{
	}

	size_t getVertexSize() const { return mVertexSize; }
	size_t getNumVertices() const { return mNumVertices; }
	void suppressHardwareUpdate(bool suppress) { (void) suppress; }

private:
	size_t mVertexSize;
	size_t mNumVertices;
};

typedef std::shared_ptr<HardwareVertexBuffer> HardwareVertexBufferSharedPtr;

} // namespace Ogre

#endif
