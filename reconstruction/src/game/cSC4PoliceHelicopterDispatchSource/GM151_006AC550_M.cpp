#include "cSC4FirePlaneDispatchSource.h"

#pragma code_seg(".text$006AC550")
bool cSC4FirePlaneDispatchSource::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0xc9c00435)
	{
		*outPtr = static_cast<cISC4DispatchSource *>(this);
		AddRef();
		return true;
	}
	if (iid == 0x452294aa)
	{
		*outPtr = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	}
	if (iid == 0xe4fda3d4)
	{
		*outPtr = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
