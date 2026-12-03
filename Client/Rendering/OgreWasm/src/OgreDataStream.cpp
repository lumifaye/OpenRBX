#include "OgreDataStream.h"

namespace Ogre {

DataStream* DataStream::loadFromMemory(const String& data)
{
	return new MemoryDataStream(data, data.size());
}

} // namespace Ogre
