#include "cSC4NeighborDeal.h"

#pragma code_seg(".text$006CE260")
bool cSC4NeighborDeal::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid != 1 && riid != 0x773fef1) {
		if (riid != 0xe4fda3d4) return false;
		*ppvObj = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	*ppvObj = this;
	AddRef();
	return true;
}
#pragma code_seg()
