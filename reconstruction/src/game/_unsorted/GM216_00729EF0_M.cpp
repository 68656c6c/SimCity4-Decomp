#include "cSC4ZoneDeveloper.h"

#pragma code_seg(".text$00729EF0")
bool cSC4ZoneDeveloper::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 0x681905bd:
		*ppvObj = static_cast<cISC4LotManager *>(this); AddRef(); return true;
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 1: case 0xe818ed2b:
		*ppvObj = static_cast<cISC4ZoneDeveloper *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
