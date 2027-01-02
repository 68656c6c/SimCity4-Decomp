#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D5D20")
bool cSC4PathFinder::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid)
	{
	case 1:            // cIGZUnknown
	case 0xaa0db766:   // cISC4PathFinder
		*ppvObj = this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
