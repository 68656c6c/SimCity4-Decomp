#include "cSC43DRender.h"

#pragma code_seg(".text$007C1890")
bool cSC43DRender::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 1:
	case 0x681bd529:
	case 0xe9c622d8:
		*ppvObj = this;
		AddRef();
		return true;
	case 0x452294aa:
		*ppvObj = (cIGZMessageTarget2*)this;
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = (cIGZSerializable*)this;
		AddRef();
		return true;
	default:
		return false;
	}
	AddRef();
	return true;
}
#pragma code_seg()
