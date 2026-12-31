#include "cSC4LineItem.h"

#pragma code_seg(".text$006A97D0")
bool cSC4LineItem::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 1: case 0xaa313c9f:
		*ppvObj = static_cast<cISC4LineItem *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
