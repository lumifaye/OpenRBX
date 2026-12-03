#ifndef OGRE_MESH_H
#define OGRE_MESH_H

#include "OgreAxisAlignedBox.h"
#include "OgrePrerequisites.h"
#include "OgreResource.h"
#include "OgreSharedPtr.h"
#include "OgreSphere.h"
#include "OgreSubMesh.h"

namespace Ogre {

class Mesh;

typedef SharedPtr<Mesh> MeshPtr;

class Mesh : public Resource
{
public:
	Mesh(const String& name, const String& group) : Resource(name, group) {}
	~Mesh() override
	{
		for (size_t i = 0; i < mSubMeshes.size(); i++) {
			delete mSubMeshes[i];
		}
	}

	size_t getNumSubMeshes(void) const { return mSubMeshes.size(); }

	SubMesh* getSubMesh(unsigned short index) const
	{
		return index < mSubMeshes.size() ? mSubMeshes[index] : nullptr;
	}

	SubMesh* createSubMesh(const String& name = StringUtil::BLANK)
	{
		(void) name;
		SubMesh* sub = new SubMesh();
		mSubMeshes.push_back(sub);
		return sub;
	}

	void destroySubMesh(unsigned short index)
	{
		if (index < mSubMeshes.size()) {
			delete mSubMeshes[index];
			mSubMeshes.erase(mSubMeshes.begin() + index);
		}
	}

	void load(bool backgroundThread = false) override { (void) backgroundThread; }
	void unload(void) override {}

	void _setBounds(const AxisAlignedBox& bounds) { mBounds = bounds; }
	void _setBoundingSphereRadius(Real radius) { mBoundRadius = radius; }
	const AxisAlignedBox& getBounds(void) const { return mBounds; }
	Real getBoundingSphereRadius(void) const { return mBoundRadius; }

	bool isLodManual(void) const { return false; }
	unsigned short getNumLodLevels(void) const { return 1; }

	void setSkeletonName(const String& name) { (void) name; }

private:
	VertexData* mSharedVertexData = nullptr;

public:
	/** the shared vertex data the client builds its one big mesh around */
	VertexData* sharedVertexData = nullptr;
	std::vector<SubMesh*> mSubMeshes;
	AxisAlignedBox mBounds;
	Real mBoundRadius = 0.0f;
};

} // namespace Ogre

#endif
