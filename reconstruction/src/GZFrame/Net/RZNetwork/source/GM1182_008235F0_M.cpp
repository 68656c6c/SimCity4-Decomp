#include "cRZURL.h"

#pragma code_seg(".text$008235F0")
bool cRZURL::IsURLRelative()
{
	if (!mParsed)
		ParseFullURL();
	return mSchemeType == kRelative;
}
#pragma code_seg()
