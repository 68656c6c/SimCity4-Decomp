#include "cRZURL.h"

#pragma code_seg(".text$008239B0")
const cRZString &cRZURL::GetQuery()
{
	if (!mParsed)
		ParseFullURL();
	return mQuery;
}
#pragma code_seg()
