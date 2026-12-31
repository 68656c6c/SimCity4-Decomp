#include "cSC4Demolition.h"

#pragma code_seg(".text$004664B0")
bool cSC4Demolition::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 1:
	case 0x26dde2ea:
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
	default:
		return false;
	}
}
#pragma code_seg()
