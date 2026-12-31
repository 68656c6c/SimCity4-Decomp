// flags: o1
#include "cRZLanguageUtility.h"

#pragma code_seg(".text$00927C2A")
bool cRZLanguageUtility::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid == 0x1054B7D5)
	{
		*ppvObj = static_cast<cIGZLanguageUtility *>(this);
		AddRef();
		return true;
	}
	else if (riid == 1)
	{
		*ppvObj = static_cast<cIGZUnknown *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora
