#include "cSC4LotDeveloper.h"

#pragma code_seg(".text$006C3B80")
bool cSC4LotDeveloper::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x4818e5d2:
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
