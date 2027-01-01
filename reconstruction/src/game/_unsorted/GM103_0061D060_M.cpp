#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061D060")
bool cSC4NetworkOccupantWithPreBuiltModel::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid == 0x49c1a034) {
		*ppvObj = this;
		AddRef();
		return true;
	}
	return cSC4NetworkOccupant::QueryInterface(riid, ppvObj);
}
#pragma code_seg()
