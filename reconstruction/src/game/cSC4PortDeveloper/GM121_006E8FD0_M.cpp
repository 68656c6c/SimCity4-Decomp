#include "cSC4PortDeveloper.h"

#pragma code_seg(".text$006E8FD0")
bool cSC4PortDeveloper::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 1: case 0x4a2c4e69:
		*ppvObj = static_cast<cISC4PortDeveloper *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
