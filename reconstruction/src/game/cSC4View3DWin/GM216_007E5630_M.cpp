#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E5630")
bool cSC4View3DWin::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x22ba0121:
		*ppvObj = static_cast<cGZWin *>(this); AddRef(); return true;
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 0xc6ae7085:
		*ppvObj = static_cast<cIGZWinMessageFilter *>(this); AddRef(); return true;
	case 1: case 0xfa47b3f9:
		*ppvObj = static_cast<cISC4View3DWin *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
