#include "cSC4AuraSimulator.h"

#pragma code_seg(".text$0068B9C0")
bool cSC4AuraSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 1: case 0xc773e880:
		*ppvObj = static_cast<cISC4AuraSimulator *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
