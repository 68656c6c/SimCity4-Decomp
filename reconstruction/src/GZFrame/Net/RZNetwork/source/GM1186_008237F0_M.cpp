#include "cRZURL.h"

#pragma code_seg(".text$008237F0")
const cRZString &cRZURL::GetPassword()
{
	if (!mParsed)
		ParseFullURL();
	return mPassword;
}
#pragma code_seg()
