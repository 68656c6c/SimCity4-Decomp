#include "cSC4GrowthDeveloper.h"

#pragma code_seg(".text$006B37A0")
bool cSC4GrowthDeveloper::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe7cdd662:
	case 1:
		*ppvObj = this;
		AddRef();
		return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
