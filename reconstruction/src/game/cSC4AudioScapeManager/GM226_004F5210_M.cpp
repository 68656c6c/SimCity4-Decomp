#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F5210")
bool cSC4AudioScapeManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid == 1)
	{
		*ppvObj = static_cast<cISC4AudioScapeManager *>(this);
		AddRef();
		return true;
	}
	if (riid == 0x29E39DB4)
	{
		*ppvObj = static_cast<cISC4AudioScapeManager *>(this);
		AddRef();
		return true;
	}
	if (riid == 0x287FB697)
	{
		*ppvObj = static_cast<cIGZSystemService *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
