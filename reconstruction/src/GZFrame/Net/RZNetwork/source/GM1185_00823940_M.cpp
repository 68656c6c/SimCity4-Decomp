#include "cRZURL.h"

#pragma code_seg(".text$00823940")
const cRZString &cRZURL::GetParameters()
{
	if (!mParsed)
		ParseFullURL();
	return mParams;
}
#pragma code_seg()
