#include "cRZURL.h"

#pragma code_seg(".text$00823A20")
const cRZString &cRZURL::GetFragment()
{
	if (!mParsed)
		ParseFullURL();
	return mFragment;
}
#pragma code_seg()
