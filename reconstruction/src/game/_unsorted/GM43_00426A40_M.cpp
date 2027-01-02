#include "cSC4MySim.h"

#pragma code_seg(".text$00426A40")
bool cSC4MySim::ExitUDriveIt()
{
	if (mState)
		return mDispatch->ExitUDriveIt();
	return false;
}
#pragma code_seg()
