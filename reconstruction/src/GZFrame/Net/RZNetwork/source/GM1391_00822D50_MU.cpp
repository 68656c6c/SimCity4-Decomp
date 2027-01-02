#include "cRZURL.h"

#pragma code_seg(".text$00822D50")
bool cRZURL::ParseURLFILE(cRZString &url)
{
	if (mHost == "localhost")
		mHost.erase();
	mParams.erase();
	mQuery.erase();
	mFragment.erase();
	mPath = url;
	url.erase();
	return true;
}
#pragma code_seg()
