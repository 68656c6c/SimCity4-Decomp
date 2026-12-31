#include "cSC4FlammabilitySimulator.h"

#pragma code_seg(".text$006AE390")
bool cSC4FlammabilitySimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 1: case 0x48f41617:
		*ppvObj = static_cast<cISC4FlammabilitySimulator *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
