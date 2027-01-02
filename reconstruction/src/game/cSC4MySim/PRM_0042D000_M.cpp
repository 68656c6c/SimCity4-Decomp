#include "cSC4MySim.h"
#include "cSLString.h"

#pragma code_seg(".text$0042D000")
// From the second generation on a number follows the name, up to the tenth as a text.
cRZString *cSC4MySim::GetPersonalName() const
{
	cSC4MySim *sim = const_cast<cSC4MySim *>(this);
	if (mGeneration <= 1)
		return &sim->mPersonalName;
	if (!mNameWithGeneration)
	{
		sim->mNameWithGeneration = new cRZString;
		if (mGeneration <= 10)
		{
			cSLString number(0xea231e96, mGeneration + 0x6a56248e, true);
			if (number.size() != 0)
			{
				*sim->mNameWithGeneration = mPersonalName;
				sim->mNameWithGeneration->push_back(' ');
				sim->mNameWithGeneration->append(number.begin(), number.end());
				return mNameWithGeneration;
			}
		}
		sim->mNameWithGeneration->Sprintf("%s %d", mPersonalName.c_str(), mGeneration);
		return mNameWithGeneration;
	}
	return mNameWithGeneration;
}
#pragma code_seg()
