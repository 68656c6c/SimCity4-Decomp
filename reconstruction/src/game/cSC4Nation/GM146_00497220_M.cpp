#include "cSC4Nation.h"

#pragma code_seg(".text$00497220")
bool cSC4Nation::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x89d2c366: *ppvObj = this; AddRef(); return true;
	case 0x452294aa: *ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 1: *ppvObj = this; AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
