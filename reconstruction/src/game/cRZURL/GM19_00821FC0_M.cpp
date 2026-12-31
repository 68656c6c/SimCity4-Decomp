#include "cRZURL.h"

#pragma code_seg(".text$00821FC0")
void cRZURL::SetFullURL(const cRZString &url, bool parseAgain)
{
	if (parseAgain)
		mParsed = false;
	mURL = url;
}
#pragma code_seg()
