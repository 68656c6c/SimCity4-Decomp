#include "cSC4FirePlaneDispatchSource.h"

#pragma code_seg(".text$006DF760")
bool cSC4FirePlaneDispatchSource::CanHandleDispatchType(uint32_t type)
{
	bool canHandle = type == dispatchType;
	return canHandle;
}
#pragma code_seg()
