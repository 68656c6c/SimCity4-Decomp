#include "cSC4AutomataManager.h"

#pragma code_seg(".text$00505480")
bool cSC4AutomataManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x98f9bf4:
		*ppvObj = this;
		AddRef();
		return true;
	case 1:
		*ppvObj = static_cast<cIGZMessageTarget *>(this);
		AddRef();
		return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
