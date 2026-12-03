#ifndef OGRE_HARDWAREBUFFERMANAGER_H
#define OGRE_HARDWAREBUFFERMANAGER_H

#include "OgreHardwareIndexBuffer.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgrePrerequisites.h"

namespace Ogre {

/** buffers are allocated straight from the wasm heap, the device uploads them
    the first time a draw needs them */
class HardwareBufferManager
{
public:
	static HardwareBufferManager& getSingleton(void);
	static HardwareBufferManager* getSingletonPtr(void);

	HardwareVertexBufferSharedPtr createVertexBuffer(size_t vertexSize, size_t numVertices, int usage,
		bool useSystemMemory = true, bool useShadowBuffer = false);
	HardwareIndexBufferSharedPtr createIndexBuffer(HardwareIndexBuffer::IndexType itype, size_t numIndexes,
		int usage, bool useSystemMemory = true, bool useShadowBuffer = false);

	void releaseVertexBuffer(HardwareVertexBuffer* buffer) { delete buffer; }
	void releaseIndexBuffer(HardwareIndexBuffer* buffer) { delete buffer; }
	void _changeOwner(HardwareVertexBuffer* buffer, HardwareBufferManager* newManager)
	{
		(void) buffer;
		(void) newManager;
	}
};

} // namespace Ogre

#endif
