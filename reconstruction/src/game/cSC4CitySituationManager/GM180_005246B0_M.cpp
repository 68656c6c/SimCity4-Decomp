#include "cSC4CitySituationManager.h"

#pragma code_seg(".text$005246B0")
bool cSC4CitySituationManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x6bb1437a: *ppvObj = this; AddRef(); return true;
	case 1: *ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 0x452294aa: *ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 0xe98b2f57: *ppvObj = static_cast<cIGZMessageTarget *>(this); AddRef(); return true;
	case 0xe4fda3d4: *ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
