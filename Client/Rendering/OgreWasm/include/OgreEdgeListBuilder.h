#ifndef OGRE_EDGELISTBUILDER_H
#define OGRE_EDGELISTBUILDER_H

#include "OgreAxisAlignedBox.h"
#include "OgrePrerequisites.h"
#include "OgreRenderOperation.h"
#include "OgreVector3.h"
#include "OgreVector4.h"

namespace Ogre {

/** what the shadow volume pass reads back after the edge list is built */
class EdgeData
{
public:
	struct Triangle
	{
		Vector3 vertex[3];
		size_t index[3];
		Vector4 faceNormal;
		bool lightFacing = true;
	};

	struct Edge
	{
		size_t triIndex[2];
		size_t vertexIndex[2];
		size_t sharedVertIndex[2];
		int degeneracyLevel = 0;
		bool operator<(const Edge& rhs) const
		{
			if (triIndex[0] != rhs.triIndex[0]) {
				return triIndex[0] < rhs.triIndex[0];
			}
			return triIndex[1] < rhs.triIndex[1];
		}
	};

	struct EdgeGroup
	{
		Vector3 vertexData[8];
		Vector3 lightFacingVertexData[4];
		std::vector<int> triangles;
	};

	typedef std::vector<Vector4> TriangleFaceNormalList;
	typedef std::vector<char> TriangleLightFacingList;
	typedef std::vector<Triangle> TriangleList;
	typedef std::vector<Edge> EdgeList;
	typedef std::vector<EdgeGroup> EdgeGroupList;

	TriangleList triangles;
	EdgeList edges;
	EdgeGroupList edgeGroups;
	TriangleFaceNormalList triangleFaceNormals;
	TriangleLightFacingList triangleLightFacings;
	AxisAlignedBox boundingBox;
	Real boundingRadius = 0.0f;

	void updateTriangleLightFacing(const Vector4& lightPos)
	{
		triangleLightFacings.resize(triangles.size(), 1);
		for (size_t i = 0; i < triangles.size(); i++) {
			const Vector3& toLight = Vector3(lightPos.x, lightPos.y, lightPos.z) - triangles[i].vertex[0];
			Vector3 normal(triangles[i].faceNormal.x, triangles[i].faceNormal.y, triangles[i].faceNormal.z);
			triangleLightFacings[i] = normal.dotProduct(toLight) > 0.0f ? 1 : 0;
		}
	}
};

/** the 2007 shadow path builds one of these per submesh; wasm uses plain edge groups */
class EdgeListBuilder
{
public:
	void addVertexData(const VertexData* vertexData) { mVertexData.push_back(vertexData); }
	void addIndexData(const IndexData* indexData, size_t vertexSet = 0,
		RenderOperation::OperationType opType = RenderOperation::OT_TRIANGLE_LIST)
	{
		(void) vertexSet;
		(void) opType;
		mIndexData.push_back(indexData);
	}

	EdgeData* build(void)
	{
		EdgeData* result = new EdgeData();
		result->triangleLightFacings.clear();
		return result;
	}

private:
	std::vector<const VertexData*> mVertexData;
	std::vector<const IndexData*> mIndexData;
};

} // namespace Ogre

#endif
