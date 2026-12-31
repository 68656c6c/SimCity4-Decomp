#include "cSC4OccupantFilter.h"

#pragma code_seg(".text$005E95D0")
bool cSC4OccupantFilter::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid != 1 && riid != 0x46a80026) {
		if (riid != 0xe4fda3d4)
			return false;
		*ppvObj = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	*ppvObj = this;
	AddRef();
	return true;
}
#pragma code_seg()
