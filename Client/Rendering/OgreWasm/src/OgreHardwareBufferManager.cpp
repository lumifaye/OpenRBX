#include "OgreHardwareBufferManager.h"

namespace Ogre {

static HardwareBufferManager* sHardwareBufferManager = nullptr;

HardwareBufferManager& HardwareBufferManager::getSingleton(void)
{
	if (sHardwareBufferManager == nullptr) {
		sHardwareBufferManager = new HardwareBufferManager();
	}
	return *sHardwareBufferManager;
}

HardwareBufferManager* HardwareBufferManager::getSingletonPtr(void)
{
	return &getSingleton();
}

HardwareVertexBufferSharedPtr HardwareBufferManager::createVertexBuffer(size_t vertexSize, size_t numVertices,
	int usage, bool useSystemMemory, bool useShadowBuffer)
{
	(void) useSystemMemory;
	(void) useShadowBuffer;
	return std::make_shared<HardwareVertexBuffer>(vertexSize, numVertices, (HardwareBuffer::Usage) usage);
}

HardwareIndexBufferSharedPtr HardwareBufferManager::createIndexBuffer(HardwareIndexBuffer::IndexType itype,
	size_t numIndexes, int usage, bool useSystemMemory, bool useShadowBuffer)
{
	(void) useSystemMemory;
	(void) useShadowBuffer;
	return std::make_shared<HardwareIndexBuffer>(itype, numIndexes, (HardwareBuffer::Usage) usage);
}

} // namespace Ogre
