#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006AFC90")
bool cSC4FloraSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 1:
	case 0x06c66177:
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
	default:
		return false;
	}
}
#pragma code_seg()
