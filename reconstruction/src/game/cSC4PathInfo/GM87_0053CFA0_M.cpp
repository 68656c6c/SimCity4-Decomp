#include "cSC4PathInfo.h"
#pragma code_seg(".text$0053CFA0")
bool cSC4PathInfo::QueryInterface(uint32_t iid, void **outPtr)
{
	*outPtr = 0;
	if (iid != 0x456b8f1d) {
		if (iid != 0xa9667793) {
			*outPtr = 0;
			return false;
		}
		*outPtr = static_cast<cISC4PathInfo *>(this);
	} else
		*outPtr = static_cast<cIGZPersistResource *>(this);
	if (*outPtr == 0)
		return false;
	AddRef();
	return true;
}
#pragma code_seg()
