#include "cSC4Lot.h"

#pragma code_seg(".text$006BF190")
bool cSC4Lot::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid)
	{
	case 0xe818fced:   // cISC4Lot
		*ppvObj = this;
		AddRef();
		return true;
	case 0xe4fda3d4:   // cIGZSerializable
		*ppvObj = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	case 1:   // cIGZUnknown
		*ppvObj = this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
