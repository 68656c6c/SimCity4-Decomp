#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$00649350")
bool cSC4PowerLineOccupant::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid == 0xc98f3b24)   // cISC4PowerLineOccupant
	{
		*ppvObj = this;
		AddRef();
		return true;
	}
	if (riid == 0xc9c05c5d)   // the class itself
	{
		*ppvObj = this;
		AddRef();
		return true;
	}
	if (riid == 0xa9764c8c)
	{
		*ppvObj = this;
		AddRef();
		return true;
	}
	return cSC4Occupant::QueryInterface(riid, ppvObj);
}
#pragma code_seg()
