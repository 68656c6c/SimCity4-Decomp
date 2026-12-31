#include "cSC4NeighborsSimulator.h"

#pragma code_seg(".text$006CDF00")
bool cSC4NeighborsSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 1:
	case 0x773fef0:
		*ppvObj = this;
		AddRef();
		return true;
	case 0x452294aa:
		*ppvObj = (cIGZMessageTarget2*)this;
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = (cIGZSerializable*)this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
