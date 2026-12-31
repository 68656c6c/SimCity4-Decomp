#include "cSC4NetworkManager.h"

#pragma code_seg(".text$00610750")
bool cSC4NetworkManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 1: case 0xa9764c8c:
		*ppvObj = static_cast<cISC4NetworkManager *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
