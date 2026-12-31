#include "cRZURL.h"

#pragma code_seg(".text$008231B0")
bool cRZURL::ParseURL(cRZString &url)
{
	bool parsed = false;
	mSchemeType = kUnknown;
	mScheme.erase();
	mUsername.erase();
	mPassword.erase();
	mHost.erase();
	mPath.erase();
	mParams.erase();
	mQuery.erase();
	mFragment.erase();
	mPort = 0;
	ParseScheme(url);
	if (mSchemeType == kHttp || mSchemeType == kHttps)
	{
		ParseUsernameAndPassword(url);
		ParseServerAndPort(url);
		parsed = ParseURLHTTP(url);
	}
	else if (mSchemeType == kFile)
	{
		ParseServerAndPort(url);
		parsed = ParseURLFILE(url);
	}
	else if (mSchemeType == kFtp)
	{
		ParseUsernameAndPassword(url);
		ParseServerAndPort(url);
		parsed = ParseURLFTP(url);
	}
	else if (mSchemeType == kMailTo)
		parsed = ParseURLMailTo(url);
	else if (mSchemeType == kNews)
		parsed = ParseURLNews(url);
	else if (mSchemeType == kIrc)
	{
		ParseUsernameAndPassword(url);
		ParseServerAndPort(url);
		parsed = ParseURLHTTP(url);
	}
	else if (mSchemeType == kRelative)
	{
		ParseServerAndPort(url);
		parsed = ParseURLHTTP(url);
	}
	else if (mSchemeType == kOther)
		parsed = ParseURLUnknown(url);
	mParsed = parsed;
	return parsed;
}
#pragma code_seg()
