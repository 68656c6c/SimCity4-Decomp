#include "cRZURL.h"

#pragma code_seg(".text$00823710")
const cRZString &cRZURL::GetScheme()
{
	if (!mParsed)
		ParseFullURL();
	return mScheme;
}
#pragma code_seg()
