#include "cSC4LandfillDeveloper.h"

#pragma code_seg(".text$006B8B20")
bool cSC4LandfillDeveloper::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 1: case 0x8a09d502:
		*ppvObj = static_cast<cISC4LandfillDeveloper *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
