#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2CD0")
bool cSC4PollutionSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid)
	{
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 0x89c498be:
		*ppvObj = static_cast<cISC4PropRequester *>(this);
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	case 1:
	case 0x877181ec:
		*ppvObj = static_cast<cISC4PollutionSimulator *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
