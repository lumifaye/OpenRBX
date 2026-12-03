#ifndef OGRE_TECHNIQUE_H
#define OGRE_TECHNIQUE_H

#include "OgrePass.h"
#include "OgrePrerequisites.h"

namespace Ogre {

class Technique
{
public:
	Technique() { mPasses.push_back(new Pass(this)); }

	~Technique()
	{
		for (size_t i = 0; i < mPasses.size(); i++) {
			delete mPasses[i];
		}
	}

	unsigned short getNumPasses(void) const { return (unsigned short) mPasses.size(); }

	Pass* getPass(unsigned short index)
	{
		if (index >= mPasses.size()) {
			return nullptr;
		}
		return mPasses[index];
	}

	const Pass* getPass(unsigned short index) const
	{
		if (index >= mPasses.size()) {
			return nullptr;
		}
		return mPasses[index];
	}

	Pass* createPass()
	{
		Pass* pass = new Pass(this);
		pass->mIndex = (unsigned short) mPasses.size();
		mPasses.push_back(pass);
		return pass;
	}

	void removePass(unsigned short index)
	{
		if (index < mPasses.size()) {
			delete mPasses[index];
			mPasses.erase(mPasses.begin() + index);
		}
	}

	void removeAllPasses()
	{
		for (size_t i = 0; i < mPasses.size(); i++) {
			delete mPasses[i];
		}
		mPasses.clear();
	}

private:
	std::vector<Pass*> mPasses;
};

} // namespace Ogre

#endif
