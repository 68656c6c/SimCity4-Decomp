#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EABC0")
bool cSC4PowerSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 1:
	case 0xe9e7bff5:
		*ppvObj = this; AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
