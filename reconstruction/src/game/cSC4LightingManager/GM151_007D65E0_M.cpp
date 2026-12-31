#include "cSC4LightingManager.h"

#pragma code_seg(".text$007D65E0")
bool cSC4LightingManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 1: *ppvObj = static_cast<cISC4LightingManager *>(this); AddRef(); return true;
	case 0x452294aa: *ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 0x681bd52a: *ppvObj = static_cast<cISC4LightingManager *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
