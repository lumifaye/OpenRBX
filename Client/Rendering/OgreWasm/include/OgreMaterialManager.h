#ifndef OGRE_MATERIALMANAGER_H
#define OGRE_MATERIALMANAGER_H

#include "OgreMaterial.h"
#include "OgrePrerequisites.h"

namespace Ogre {

class DataStream;
class Archive;

class MaterialSerializer;

/** one place materials are registered, the client asks by name while drawing */
class MaterialManager
{
public:
	MaterialManager() {}

	static MaterialManager& getSingleton(void);
	static MaterialManager* getSingletonPtr(void);

	MaterialPtr create(const String& name, const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME)
	{
		MaterialPtr existing = getByName(name);
		if (!existing.isNull()) {
			return existing;
		}
		MaterialPtr material = MaterialPtr(new Material(name, groupName));
		mMaterials[name] = material;
		return material;
	}

	MaterialPtr createOrRetrieve(const String& name,
		const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
		bool* created = nullptr)
	{
		MaterialPtr existing = getByName(name);
		if (!existing.isNull()) {
			if (created != nullptr) {
				*created = false;
			}
			return existing;
		}
		if (created != nullptr) {
			*created = true;
		}
		return create(name, groupName);
	}

	MaterialPtr getByName(const String& name)
	{
		std::map<String, MaterialPtr>::iterator found = mMaterials.find(name);
		return found == mMaterials.end() ? MaterialPtr() : found->second;
	}

	bool resourceExists(const String& name) { return mMaterials.find(name) != mMaterials.end(); }

	void remove(ResourceHandle handle)
	{
		for (std::map<String, MaterialPtr>::iterator it = mMaterials.begin(); it != mMaterials.end(); ++it) {
			if (it->second->getHandle() == handle) {
				mMaterials.erase(it);
				return;
			}
		}
	}

	void remove(const String& name) { mMaterials.erase(name); }
	void removeAll(void) { mMaterials.clear(); }

	/** the 2007 client only uses scripts for a couple of effect materials. the
	    parser keeps names and skips the rest, which is all the wasm pass needs */
	void parseScript(DataStream* stream, const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
	void parseScript(const std::shared_ptr<DataStream>& stream, const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	void setActiveScheme(const String& schemeName) { mActiveScheme = schemeName; }
	const String& getActiveScheme(void) const { return mActiveScheme; }
	void setDefaultTextureFiltering(int filter) { (void) filter; }
	void setDefaultAnisotropy(unsigned int maxAniso) { (void) maxAniso; }

	MaterialPtr getDefaultSettings(void) { return create("BaseWhite"); }

private:
	std::map<String, MaterialPtr> mMaterials;
	String mActiveScheme = "Default";
};

} // namespace Ogre

#endif
