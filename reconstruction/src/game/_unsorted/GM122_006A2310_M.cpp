#include "cSC4DemandSimulator.h"

#pragma code_seg(".text$006A2310")
bool cSC4DemandSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x47967e16:
	case 1:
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
	}
	return false;
}
#pragma code_seg()
