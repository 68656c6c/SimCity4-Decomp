#include "cRZURL.h"

#pragma code_seg(".text$00822FC0")
bool cRZURL::ParseURLUnknown(cRZString &url)
{
	mPath = url;
	url.erase();
	return true;
}
#pragma code_seg()
