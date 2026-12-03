#ifndef OGRE_MESHMANAGER_H
#define OGRE_MESHMANAGER_H

#include "OgreMesh.h"
#include "OgrePrerequisites.h"

namespace Ogre {

class MeshManager
{
public:
	/** there is one mesh table per page, created on first use */
	static MeshManager& getSingleton(void)
	{
		static MeshManager instance;
		return instance;
	}

	static MeshManager* getSingletonPtr(void) { return &getSingleton(); }

	MeshPtr create(const String& name, const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME)
	{
		MeshPtr mesh = MeshPtr(new Mesh(name, groupName));
		mMeshes[name] = mesh;
		return mesh;
	}

	typedef std::pair<MeshPtr, bool> MeshPtrAndCreated;

	MeshPtrAndCreated createOrRetrieve(const String& name,
		const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME)
	{
		std::map<String, MeshPtr>::iterator found = mMeshes.find(name);
		if (found != mMeshes.end()) {
			return MeshPtrAndCreated(found->second, false);
		}
		return MeshPtrAndCreated(create(name, groupName), true);
	}

	MeshPtr load(const String& name, const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME)
	{
		std::map<String, MeshPtr>::iterator found = mMeshes.find(name);
		if (found != mMeshes.end()) {
			return found->second;
		}
		MeshPtr mesh = MeshPtr(new Mesh(name, groupName));
		mMeshes[name] = mesh;
		return mesh;
	}

	MeshPtr getByName(const String& name)
	{
		std::map<String, MeshPtr>::iterator found = mMeshes.find(name);
		return found == mMeshes.end() ? MeshPtr() : found->second;
	}

	void remove(Mesh* mesh)
	{
		if (mesh != nullptr) {
			mMeshes.erase(mesh->getName());
		}
	}
	void remove(const String& name) { mMeshes.erase(name); }
	void removeUnreferencedResources(void) {}
	void unloadUnusedResources(void) {}

private:
	std::map<String, MeshPtr> mMeshes;
};

} // namespace Ogre

#endif
