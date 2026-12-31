#include "cSC4OccupantManager.h"

#pragma code_seg(".text$0049D910")
bool cSC4OccupantManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xc6bb8334:
	case 1:
		*ppvObj = this;
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
