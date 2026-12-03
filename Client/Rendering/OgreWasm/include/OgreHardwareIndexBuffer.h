#ifndef OGRE_HARDWAREINDEXBUFFER_H
#define OGRE_HARDWAREINDEXBUFFER_H

#include "OgreHardwareBuffer.h"

namespace Ogre {

class HardwareIndexBuffer : public HardwareBuffer
{
public:
	enum IndexType
	{
		IT_16BIT,
		IT_32BIT
	};

	HardwareIndexBuffer(IndexType idxType, size_t numIndices, Usage usage)
		: HardwareBuffer(numIndices * (idxType == IT_16BIT ? 2 : 4), usage), mType(idxType), mNumIndices(numIndices)
	{
	}

	IndexType getType() const { return mType; }
	size_t getNumIndexes() const { return mNumIndices; }

private:
	IndexType mType;
	size_t mNumIndices;
};

typedef std::shared_ptr<HardwareIndexBuffer> HardwareIndexBufferSharedPtr;

} // namespace Ogre

#endif
