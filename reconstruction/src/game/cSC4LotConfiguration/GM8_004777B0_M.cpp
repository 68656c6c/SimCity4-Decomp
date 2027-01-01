#include "cSC4LotConfiguration.h"

#pragma code_seg(".text$004777B0")
bool cSC4LotConfiguration::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 1:
	case 0x68edbebc:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
