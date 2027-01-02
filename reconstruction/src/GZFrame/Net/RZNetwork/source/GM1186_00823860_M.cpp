#include "cRZURL.h"

#pragma code_seg(".text$00823860")
const cRZString &cRZURL::GetServer()
{
	if (!mParsed)
		ParseFullURL();
	return mHost;
}
#pragma code_seg()
