#include "cSC4AutomataScriptSystem.h"

#pragma code_seg(".text$0051C2E0")
bool cSC4AutomataScriptSystem::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x8a1b6647: *ppvObj = this; AddRef(); return true;
	case 1: *ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 0x452294aa: *ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 0xe98b2f57: *ppvObj = static_cast<cIGZMessageTarget *>(this); AddRef(); return true;
	case 0xe4fda3d4: *ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
