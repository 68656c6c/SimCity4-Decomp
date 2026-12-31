// flags: o2
// cRZURL::ParseURLNews (also used for mailto): the whole rest of url is the path. Class as in 0x00823A90.
#include "cRZURL.h"

#pragma code_seg(".text$00822F30")
bool cRZURL::ParseURLNews(cRZString &url)
{
	mPath.erase();
	mParams.erase();
	mQuery.erase();
	mFragment.erase();
	mPath = url;
	url.erase();
	return mPath.size() != 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
