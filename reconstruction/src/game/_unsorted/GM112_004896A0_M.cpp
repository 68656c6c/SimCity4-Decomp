#include "cSC4LotConfigurationManager.h"

#pragma code_seg(".text$004896A0")
bool cSC4LotConfigurationManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid != 1 && riid != 0xc8edbec0) {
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
