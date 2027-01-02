#include "cIGZMessage2.h"
#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$007048E0")
bool cSC4TractDeveloper::DoMessage(cIGZMessage2 *message)
{
	bool result;
	switch (message->GetType())
	{
	case 0x66956816:
		result = true;
		break;
	case 0x66956817:   // a new year
		if (++mYearsSinceStyleChange >= mYearsBetweenStyleChanges)
		{
			mYearsSinceStyleChange = 0;
			if (++mCurrentStyleIndex >= mActiveStyles.size())
				mCurrentStyleIndex = 0;
		}
		result = true;
		break;
	default:
		result = true;
	}
	return result;
}
#pragma code_seg()
