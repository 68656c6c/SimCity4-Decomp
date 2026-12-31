#include "cSC4RegionalCity.h"

#pragma code_seg(".text$004A74E0")
bool cSC4RegionalCity::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 1: case 0x69d2be1d:
		*ppvObj = static_cast<cISC4RegionalCity *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
