#ifndef OGRE_SUBMESH_H
#define OGRE_SUBMESH_H

#include "OgrePrerequisites.h"
#include "OgreString.h"
#include "OgreRenderOperation.h"
#include "OgreVertexIndexData.h"

namespace Ogre {

class SubMesh
{
public:
	SubMesh() {}
	virtual ~SubMesh() {}

	unsigned int getMaterialIndex(void) const { return 0; }
	void setMaterialIndex(unsigned int index) { (void) index; }

	bool isMatInitialised(void) const { return mMatInitialised; }
	void setMaterialName(const String& name, const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME)
	{
		(void) groupName;
		mMatName = name;
		mMatInitialised = true;
	}

	const String& getMaterialName(void) const { return mMatName; }

	void _getRenderOperation(RenderOperation& op, unsigned short lodIndex = 0)
	{
		(void) lodIndex;
		op.vertexData = vertexData;
		op.operationType = (operationType == RenderOperation::OT_TRIANGLE_FAN) ? RenderOperation::OT_TRIANGLE_FAN : RenderOperation::OT_TRIANGLE_LIST;
		op.indexData = indexData;
		op.useIndexes = true;
	}

	unsigned short getLodIndex() const { return 0; }

	bool useSharedVertices = false;
	IndexData* indexData = nullptr;
	VertexData* vertexData = nullptr;
	RenderOperation::OperationType operationType = RenderOperation::OT_TRIANGLE_LIST;

protected:
	String mMatName;
	bool mMatInitialised = false;
};

} // namespace Ogre

#endif
