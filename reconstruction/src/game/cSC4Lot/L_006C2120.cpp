#include "cSC4Lot.h"

#pragma code_seg(".text$006C2120")
bool cSC4Lot::GetVerticesAreLocked() const
{
	return (mFlags & kFlagVerticesAreLocked) ? true : false;
}
#pragma code_seg()
