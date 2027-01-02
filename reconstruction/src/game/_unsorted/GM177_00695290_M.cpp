#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695290")
bool cSC4BuildingDevelopmentSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 0x1:
	case 0x7813eae:
		*ppvObj = static_cast<cISC4BuildingDevelopmentSimulator *>(this);
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	case 0xe98b2f57:
		*ppvObj = static_cast<cIGZMessageTarget *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
