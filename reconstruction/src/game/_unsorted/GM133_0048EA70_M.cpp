#include "cSC4ModelMaker.h"

#pragma code_seg(".text$0048EA70")
bool cSC4ModelMaker::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid)
	{
	case 1:
	case 0x452294aa:
	case 0xa9c741b3:
		*ppvObj = this;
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
