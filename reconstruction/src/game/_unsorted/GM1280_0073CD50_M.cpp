#include "cSTESurfaceWater.h"

#pragma code_seg(".text$0073CD50")
bool cSTESurfaceWater::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 1:
	case 0xab8da759:
		*ppvObj = this;
		AddRef();
		return true;
	case 0xffffffff:
		return false;
	}
	return false;
}
#pragma code_seg()
