#ifndef OGRE_VERTEXINDEXDATA_H
#define OGRE_VERTEXINDEXDATA_H

#include "OgrePrerequisites.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreHardwareIndexBuffer.h"

namespace Ogre {

enum VertexElementType
{
	VET_COLOUR,
	VET_SHORT1,
	VET_SHORT2,
	VET_SHORT3,
	VET_SHORT4,
	VET_UBYTE4,
	VET_FLOAT1,
	VET_FLOAT2,
	VET_FLOAT3,
	VET_FLOAT4,
	VET_COLOUR_ARGB,
	VET_COLOUR_ABGR
};

enum VertexElementSemantic
{
	VES_POSITION = 1,
	VES_BLEND_WEIGHTS = 2,
	VES_BLEND_INDICES = 3,
	VES_NORMAL = 4,
	VES_DIFFUSE = 5,
	VES_SPECULAR = 6,
	VES_TEXTURE_COORDINATES = 7,
	VES_BINORMAL = 8,
	VES_TANGENT = 9
};

class VertexElement
{
public:
	VertexElement(unsigned short source, size_t offset, VertexElementType theType, VertexElementSemantic semantic,
		unsigned short index = 0)
		: mSource(source), mOffset(offset), mType(theType), mSemantic(semantic), mIndex(index)
	{
	}

	unsigned short getSource(void) const { return mSource; }
	size_t getOffset(void) const { return mOffset; }
	VertexElementType getType(void) const { return mType; }
	VertexElementSemantic getSemantic(void) const { return mSemantic; }
	unsigned short getIndex(void) const { return mIndex; }
	size_t getSize(void) const;
	static size_t getTypeSize(VertexElementType type);

private:
	unsigned short mSource;
	size_t mOffset;
	VertexElementType mType;
	VertexElementSemantic mSemantic;
	unsigned short mIndex;
};

class VertexDeclaration
{
public:
	const VertexElement& addElement(unsigned short source, size_t offset, VertexElementType theType,
		VertexElementSemantic semantic, unsigned short index = 0);
	const VertexElement& addElement(VertexElementType theType, VertexElementSemantic semantic,
		unsigned short index = 0);
	const VertexElement* findElementBySemantic(VertexElementSemantic sem, unsigned short index = 0) const;
	std::vector<VertexElement> getElements() const { return mElements; }
	size_t getVertexSize(unsigned short source) const;

private:
	std::vector<VertexElement> mElements;
};

class VertexBufferBinding
{
public:
	void setBinding(unsigned short index, const HardwareVertexBufferSharedPtr& buffer) { mBuffers[index] = buffer; }
	const HardwareVertexBufferSharedPtr& getBuffer(unsigned short index) const
	{
		std::map<unsigned short, HardwareVertexBufferSharedPtr>::const_iterator found = mBuffers.find(index);
		return found == mBuffers.end() ? mEmpty : found->second;
	}
	bool isBufferBound(unsigned short index) const { return mBuffers.find(index) != mBuffers.end(); }
	unsigned short getBufferCount(void) const { return (unsigned short) mBuffers.size(); }

private:
	std::map<unsigned short, HardwareVertexBufferSharedPtr> mBuffers;
	HardwareVertexBufferSharedPtr mEmpty;
};

class VertexData
{
public:
	VertexData() : vertexStart(0), vertexCount(0), hardwareShadowVolWBuffer(nullptr) {}
	~VertexData()
	{
		delete vertexDeclaration;
		delete vertexBufferBinding;
	}

	VertexDeclaration* vertexDeclaration = new VertexDeclaration();
	VertexBufferBinding* vertexBufferBinding = new VertexBufferBinding();
	size_t vertexStart;
	size_t vertexCount;
	HardwareVertexBufferSharedPtr hardwareShadowVolWBuffer;

	/** the shadow volume path would add a w buffer here, wasm leaves the data as built */
	void prepareForShadowVolume(void) {}
};

class IndexData
{
public:
	IndexData() : indexBuffer(nullptr), indexStart(0), indexCount(0) {}
	~IndexData() = default;

	HardwareIndexBufferSharedPtr indexBuffer;
	size_t indexStart;
	size_t indexCount;
};

class RenderOperation
{
public:
	enum OperationType
	{
		OT_POINT_LIST = 1,
		OT_LINE_LIST = 2,
		OT_LINE_STRIP = 3,
		OT_TRIANGLE_LIST = 4,
		OT_TRIANGLE_STRIP = 5,
		OT_TRIANGLE_FAN = 6
	};

	RenderOperation() : vertexData(nullptr), indexData(nullptr), operationType(OT_TRIANGLE_LIST), useIndexes(true) {}

	VertexData* vertexData;
	IndexData* indexData;
	OperationType operationType;
	bool useIndexes;
};

} // namespace Ogre

#endif
