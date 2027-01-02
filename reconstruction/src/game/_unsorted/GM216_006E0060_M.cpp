#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E0060")
bool cSC4PoliceSimulator::QueryInterface(uint32_t iid, void **outPtr)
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
	case 0x67659895:
		*outPtr = static_cast<cISC4PoliceSimulator *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
