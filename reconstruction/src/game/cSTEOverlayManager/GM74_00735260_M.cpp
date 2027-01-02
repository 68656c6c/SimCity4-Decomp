#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00735260")
bool cSTEOverlayManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid != 0x895d6544)
		return cRZUnknown::QueryInterface(riid, ppvObj);
	*ppvObj = static_cast<cISTEOverlayManager *>(this);
	AddRef();
	return true;
}
#pragma code_seg()
