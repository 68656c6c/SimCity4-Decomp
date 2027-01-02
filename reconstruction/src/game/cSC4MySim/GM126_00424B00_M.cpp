#include "cSC4MySim.h"

#pragma code_seg(".text$00424B00")
bool cSC4MySim::QueryInterface(uint32_t iid, void **outPtr)
{
	*outPtr = 0;
	switch (iid)
	{
	case 0x0a1da42f:
		*outPtr = static_cast<cISC4MySim *>(this);
		AddRef();
		return true;
	case 0x8bc01ffe:
		*outPtr = this;
		AddRef();
		return true;
	}
	return cSC4Advisor::QueryInterface(iid, outPtr);
}
#pragma code_seg()
