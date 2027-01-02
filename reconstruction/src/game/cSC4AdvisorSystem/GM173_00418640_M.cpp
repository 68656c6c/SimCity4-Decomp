#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00418640")
bool cSC4AdvisorSystem::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid) {
	case 0xE4FDA3D4:
		*outPtr = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	case 0x452294AA:
		*outPtr = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 0xE98B2F57:
		*outPtr = static_cast<cIGZMessageTarget *>(this);
		AddRef();
		return true;
	case 0x4A0DD617:
		*outPtr = static_cast<cISC4AdvisorSystem *>(this);
		AddRef();
		return true;
	}
	return cRZUnknown::QueryInterface(iid, outPtr);
}
#pragma code_seg()
