#include "cRZURL.h"

#pragma code_seg(".text$008238D0")
const cRZString &cRZURL::GetAbsolutePath()
{
	if (!mParsed)
		ParseFullURL();
	return mPath;
}
#pragma code_seg()
