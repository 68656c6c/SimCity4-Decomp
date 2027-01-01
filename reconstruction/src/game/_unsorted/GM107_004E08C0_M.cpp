#include "cWinSC4App.h"

#pragma code_seg(".text$004E08C0")
bool cWinSC4App::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x452294aa)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZMessageTarget2 *>(this);
	AddRef();
	return true;
}
#pragma code_seg()
