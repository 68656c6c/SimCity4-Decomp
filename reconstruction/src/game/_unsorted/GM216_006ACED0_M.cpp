#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006ACED0")
bool cSC4FireProtectionSimulator::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0x452294aa:
		*outPtr = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 0xc9c00435:
		*outPtr = static_cast<cISC4DispatchSource *>(this);
		AddRef();
		return true;
	case 0xe4fda3d4:
		*outPtr = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	case 1:
	case 0x88f54c7b:
		*outPtr = static_cast<cISC4FireProtectionSimulator *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
