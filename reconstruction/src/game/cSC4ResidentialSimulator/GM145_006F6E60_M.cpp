#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F6E60")
bool cSC4ResidentialSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 1:
	case 0x77ac1ee:
		*ppvObj = static_cast<cISC4ResidentialSimulator *>(this);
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
	default:
		return false;
	}
}
#pragma code_seg()
