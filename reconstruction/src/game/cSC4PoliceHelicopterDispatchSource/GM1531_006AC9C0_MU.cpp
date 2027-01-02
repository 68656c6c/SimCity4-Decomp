#include "cSC4FirePlaneDispatchSource.h"

extern cISC4DispatchManager *gDispatchManager_00B43D04;

#pragma code_seg(".text$006AC9C0")
bool cSC4FirePlaneDispatchSource::CanDispatch(float x, float z, bool *canDispatch)
{
	int32_t count = GetMaxPossibleDispatchCount();
	if (count > 0 && gDispatchManager_00B43D04)
	{
		uint32_t dispatched = gDispatchManager_00B43D04->GetDispatchCount(dispatchType);
		*canDispatch = !(dispatched < (uint32_t)count);
		return true;
	}
	return false;
}
#pragma code_seg()
