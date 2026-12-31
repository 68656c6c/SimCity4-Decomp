#include "cSC4BudgetSimulator.h"

#pragma code_seg(".text$0068FC80")
bool cSC4BudgetSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x6772bd23:
	case 1:
		*ppvObj = this;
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
