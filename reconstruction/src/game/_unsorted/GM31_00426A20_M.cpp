#include "cSC4MySim.h"

#pragma code_seg(".text$00426A20")
bool cSC4MySim::EnterUDriveIt()
{
	if (CanUDriveIt())
		return mDispatch->EnterUDriveIt();
	return false;
}
#pragma code_seg()
