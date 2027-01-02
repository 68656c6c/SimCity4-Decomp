// flags: o1
// The factory of cGZWinGen (CLSID 0x4386D516). It returns the interface cIGZWinGen (0x5386D516), which stands at +0xD8.
#include "cGZWinGen.h"

#pragma code_seg(".text$0099B74D")
cIGZUnknown *CreateClass4386D516()
{
	return static_cast<cIGZWinGen *>(new cGZWinGen);
}
#pragma code_seg()
