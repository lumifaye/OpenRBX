#ifndef OGRE_PREREQUISITES_H
#define OGRE_PREREQUISITES_H

// a wasm-sized stand-in for ogre's header set. the client's rendering code
// keeps its own ogre-flavoured names, and this tree supplies the types and
// calls it makes, drawn through webgl2 instead of a desktop driver.

#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace Ogre {

typedef float Real;
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef int32_t int32;
typedef size_t usize;
typedef unsigned long ulong;
typedef unsigned int ResourceHandle;

typedef std::string String;
typedef std::vector<String> StringVector;
typedef std::shared_ptr<StringVector> StringVectorPtr;
typedef std::shared_ptr<const StringVector> ConstStringVectorPtr;
typedef std::pair<String, String> NameValuePair;
typedef std::map<String, String> NameValuePairList;
typedef std::vector<Real> RealVector;

class Vector2;
class Vector3;
class Vector4;
class Quaternion;
class Matrix3;
class Matrix4;
class Radian;
class Degree;
class Angle;
class ColourValue;
class Sphere;
class Plane;
class Ray;
class AxisAlignedBox;
class Plane;

class RenderSystem;
class RenderWindow;
class Viewport;
class SceneManager;
class SceneNode;
class Root;
class Camera;
class Light;
class Entity;
class SubEntity;
class SubMesh;
class Mesh;
class Material;
class Texture;
class MovableObject;
class RenderQueue;
class RenderTarget;
class RenderOperation;
class HardwareVertexBuffer;
class HardwareIndexBuffer;
class VertexData;
class IndexData;
class EdgeData;
class EdgeListBuilder;
class Overlay;
class OverlayElement;
class OverlayManager;
class TextureManager;
class MaterialManager;
class MeshManager;
class HardwareBufferManager;
class RenderQueueListener;
class RenderTargetListener;
class FrameListener;

/** the group every client asset lands in */
class ResourceGroupManager
{
public:
	static ResourceGroupManager& getSingleton(void);
	static ResourceGroupManager* getSingletonPtr(void);

	static const String DEFAULT_RESOURCE_GROUP_NAME;
	static const String INTERNAL_RESOURCE_GROUP_NAME;
	static const String AUTODETECT_RESOURCE_GROUP_NAME;

	void addResourceLocation(const String& name, const String& locType, const String& resGroup = DEFAULT_RESOURCE_GROUP_NAME,
		bool recursive = false, bool readOnly = true)
	{
		(void) name;
		(void) locType;
		(void) resGroup;
		(void) recursive;
		(void) readOnly;
	}

	void initialiseResourceGroup(const String& name) { (void) name; }
	void initialiseAllResourceGroups(void) {}
	void unloadUnreferencedResourcesInGroup(const String& name, bool reloadableOnly = false)
	{
		(void) name;
		(void) reloadableOnly;
	}
	void createResourceGroup(const String& name) { (void) name; }
	bool resourceGroupExists(const String& name) const
	{
		(void) name;
		return true;
	}
	StringVectorPtr listResourceNames(const String& name, bool dirs = false)
	{
		(void) name;
		(void) dirs;
		return nullptr;
	}
};
typedef std::vector<Plane> PlaneList;

class AllocatedObject
{
public:
	void* operator new(size_t sz) { return ::operator new(sz); }
	void* operator new[](size_t sz) { return ::operator new[](sz); }
	void operator delete(void* p) noexcept { ::operator delete(p); }
	void operator delete[](void* p) noexcept { ::operator delete[](p); }
};

class Exception : public std::exception
{
public:
	enum ExceptionCodes {
		ERR_INVALIDPARAMS = 4,
		ERR_ITEM_NOT_FOUND = 7,
		ERR_NOT_IMPLEMENTED = 20,
		ERR_RENDERSYSTEM_DEFINED = 102,
		ERR_DUPLICATE_ITEM = 2
	};

	Exception(int number, const String& description, const String& source)
		: mNumber(number), mDescription(description), mSource(source)
	{
		build();
	}

	virtual ~Exception() throw() {}

	const String& getDescription() const { return mDescription; }
	int getNumber() const { return mNumber; }
	const String& getSource() const { return mSource; }
	const String& getFullDescription() const { return mFullDescription; }

	const char* what() const noexcept override { return mFullDescription.c_str(); }

protected:
	int mNumber;
	String mDescription;
	String mSource;
	String mFullDescription;

	void build()
	{
		char buf[32];
		snprintf(buf, sizeof(buf), "%d", mNumber);
		mFullDescription = "(ERR " + String(buf) + ": " + mDescription + ") in " + mSource;
	}
};

#define OGRE_EXCEPT(num, desc, src) throw Exception(num, desc, src)

} // namespace Ogre

#endif
