// flags: o2
// cRZURL_00822F30::ParseURLNews (also used for mailto): the whole rest of url is the path. Class as in 0x00823A90.
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

class cRZURL_00822F30
{
public:
	enum tScheme_00822F30 { kUnknown = 0, kOther = 1, kHttp = 2, kHttps = 3, kFile = 4, kFtp = 5, kMailTo = 6, kNews = 7, kIrc = 8, kRelative = 9 };
	bool ParseURLNews(cRZString &url);
private:
	bool mAllowRelative;	// 0x00
	bool mParsed;	// 0x01
	int mSchemeType;	// 0x04
	cRZString mURL;	// 0x08
	cRZString mScheme;	// 0x1c
	cRZString mUsername;	// 0x30
	cRZString mPassword;	// 0x44
	cRZString mHost;	// 0x58
	cRZString mPath;	// 0x6c
	cRZString mParams;	// 0x80
	cRZString mQuery;	// 0x94
	cRZString mFragment;	// 0xa8
	int mPort;	// 0xbc
};

#pragma code_seg(".text$00822F30")
bool cRZURL_00822F30::ParseURLNews(cRZString &url)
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
