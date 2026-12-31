#include "cRZURL.h"

#pragma code_seg(".text$00823780")
const cRZString &cRZURL::GetUsername()
{
	if (!mParsed)
		ParseFullURL();
	return mUsername;
}
#pragma code_seg()
