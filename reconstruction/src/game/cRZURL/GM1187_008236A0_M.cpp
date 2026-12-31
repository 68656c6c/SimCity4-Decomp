#include "cRZURL.h"

#pragma code_seg(".text$008236A0")
int cRZURL::GetURLType()
{
	if (!mParsed)
		ParseFullURL();
	return mSchemeType;
}
#pragma code_seg()
