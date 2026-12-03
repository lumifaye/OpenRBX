#include "OgreVertexIndexData.h"

namespace Ogre {

size_t VertexElement::getSize(void) const
{
	switch (mType) {
	case VET_COLOUR:
	case VET_COLOUR_ARGB:
	case VET_COLOUR_ABGR:
	case VET_UBYTE4:
	case VET_FLOAT1:
	case VET_SHORT2:
		return 4;
	case VET_SHORT1:
		return 2;
	case VET_FLOAT2:
		return 8;
	case VET_FLOAT3:
		return 12;
	case VET_SHORT3:
		return 6;
	case VET_FLOAT4:
		return 16;
	case VET_SHORT4:
		return 8;
	default:
		return 0;
	}
}

const VertexElement& VertexDeclaration::addElement(unsigned short source, size_t offset, VertexElementType theType,
	VertexElementSemantic semantic, unsigned short index)
{
	mElements.push_back(VertexElement(source, offset, theType, semantic, index));
	return mElements.back();
}

const VertexElement& VertexDeclaration::addElement(VertexElementType theType, VertexElementSemantic semantic,
	unsigned short index)
{
	size_t offset = 0;
	for (size_t i = 0; i < mElements.size(); i++) {
		offset += mElements[i].getSize();
	}
	return addElement(0, offset, theType, semantic, index);
}

const VertexElement* VertexDeclaration::findElementBySemantic(VertexElementSemantic sem, unsigned short index) const
{
	for (size_t i = 0; i < mElements.size(); i++) {
		if (mElements[i].getSemantic() == sem && mElements[i].getIndex() == index) {
			return &mElements[i];
		}
	}
	return nullptr;
}

size_t VertexDeclaration::getVertexSize(unsigned short source) const
{
	size_t size = 0;
	for (size_t i = 0; i < mElements.size(); i++) {
		if (mElements[i].getSource() == source) {
			size += mElements[i].getSize();
		}
	}
	return size;
}

} // namespace Ogre

namespace Ogre {

size_t VertexElement::getTypeSize(VertexElementType type)
{
	switch (type) {
		case VET_COLOUR:
		case VET_COLOUR_ARGB:
		case VET_COLOUR_ABGR:
		case VET_UBYTE4:
		case VET_FLOAT1:
		case VET_SHORT1:
		case VET_SHORT2:
			return type == VET_COLOUR || type == VET_COLOUR_ARGB || type == VET_COLOUR_ABGR || type == VET_UBYTE4
					   ? 4
					   : (type == VET_SHORT2 ? 4 : (type == VET_SHORT1 ? 2 : 4));
		case VET_FLOAT2:
		case VET_SHORT3:
			return type == VET_FLOAT2 ? 8 : 8;
		case VET_FLOAT3:
		case VET_SHORT4:
			return 12;
		case VET_FLOAT4:
			return 16;
	}
	return 0;
}

} // namespace Ogre
