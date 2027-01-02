#include "cIGZMessage2.h"
#include "cSC4TractDeveloper.h"
#include "SC4MessageIDs.h"

#pragma code_seg(".text$007048E0")
bool cSC4TractDeveloper::DoMessage(cIGZMessage2 *message)
{
	bool result;
	switch (message->GetType())
	{
	case kSC4MessageSimNewMonth:
		result = true;
		break;
	case kSC4MessageSimNewYear:   // a new year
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
