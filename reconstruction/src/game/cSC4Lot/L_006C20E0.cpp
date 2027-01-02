#include "cSC4Lot.h"

#pragma code_seg(".text$006C20E0")
bool cSC4Lot::HasRoadAccess() const
{
	return HasOrganicRoadAccess(0);
}
#pragma code_seg()
