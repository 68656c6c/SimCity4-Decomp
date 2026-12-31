#include "cSC4TrafficSimulator.h"

#pragma code_seg(".text$0070D7E0")
bool cSC4TrafficSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 1:
	case 0x68027f37:
		*ppvObj = this; AddRef(); return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
