#ifndef OGRE_SHAREDPTR_H
#define OGRE_SHAREDPTR_H

#include "OgrePrerequisites.h"

namespace Ogre {

/** the named smart pointer ogre code passes around; same methods, std guts */
template <typename T>
class SharedPtr
{
public:
	SharedPtr() {}
	SharedPtr(T* pointer) : mPointer(pointer) {}
	SharedPtr(const SharedPtr& other) : mPointer(other.mPointer) {}

	template <typename U>
	SharedPtr(const SharedPtr<U>& other) : mPointer(other.mPointer)
	{
	}

	SharedPtr& operator=(const SharedPtr& other)
	{
		mPointer = other.mPointer;
		return *this;
	}

	SharedPtr& operator=(T* pointer)
	{
		mPointer = pointer;
		return *this;
	}

	T* getPointer() const { return mPointer.get(); }
	T* get() const { return mPointer.get(); }
	T* operator->() const { return mPointer.get(); }
	T& operator*() const { return *mPointer; }
	bool isNull() const { return !mPointer; }
	void setNull() { mPointer.reset(); }
	long useCount() const { return mPointer.use_count(); }

	bool operator==(const SharedPtr& other) const { return mPointer == other.mPointer; }
	bool operator!=(const SharedPtr& other) const { return mPointer != other.mPointer; }
	bool operator==(std::nullptr_t) const { return !mPointer; }
	bool operator!=(std::nullptr_t) const { return (bool) mPointer; }

private:
	template <typename U>
	friend class SharedPtr;

	std::shared_ptr<T> mPointer;
};

} // namespace Ogre

#endif
