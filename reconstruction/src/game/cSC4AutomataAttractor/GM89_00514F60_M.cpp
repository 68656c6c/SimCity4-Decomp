#include "cSC4AutomataController.h"

#pragma code_seg(".text$00514F60")
bool cSC4AutomataController::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 1:
	case 0x6a1857f8:
		*ppvObj = this;
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = (cIGZSerializable*)this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
