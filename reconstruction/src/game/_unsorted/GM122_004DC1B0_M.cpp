#include "cSC4ZoneManager.h"

#pragma code_seg(".text$004DC1B0")
bool cSC4ZoneManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x67652433:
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
