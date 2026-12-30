// flags: o2
// cRZURL_008227E0::ParseServerAndPort: takes "//host:port" off the front of url. Class as in 0x00823A90.
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

class cRZURL_008227E0
{
public:
	enum tScheme_008227E0 { kUnknown = 0, kOther = 1, kHttp = 2, kHttps = 3, kFile = 4, kFtp = 5, kMailTo = 6, kNews = 7, kIrc = 8, kRelative = 9 };
	bool ParseServerAndPort(cRZString &url);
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

#pragma code_seg(".text$008227E0")
bool cRZURL_008227E0::ParseServerAndPort(cRZString &url)
{
	mHost.erase();
	mPort = 0;
	if (url.find("//") != 0)
		return true;
	url.erase(0, 2);
	cRZString::size_type length = url.size();
	if (mSchemeType == kFile)
		return true;
	cRZString::size_type colon = url.find(':', 0);
	cRZString::size_type slash = url.find('/', 0);
	if (slash >= colon && colon < length)
	{
		char digits[16];
		cRZString::size_type i = colon + 1;
		cRZString::size_type count = 0;
		while (i < length && isdigit(url[i]))
		{
			if (count < 15)
				digits[count] = url[i];
			++count;
			++i;
		}
		digits[count] = 0;
		if (digits[0])
			mPort = atoi(digits);
		mHost.assign(url.c_str(), url.c_str() + colon);
		url.erase(0, colon + count + 1);
		return true;
	}
	if (slash < length)
	{
		mHost.assign(url.c_str(), url.c_str() + slash);
		url.erase(0, slash);
		return true;
	}
	if (mSchemeType == kHttp || mSchemeType == kHttps)
	{
		cRZString::size_type end = url.find(';', 0);
		if (end < url.size())
		{
			mHost.assign(url.c_str(), end);
			url.erase(0, end);
		}
		if (mHost.size() == 0)
		{
			end = url.find('?', 0);
			if (end < url.size())
			{
				mHost.assign(url.c_str(), end);
				url.erase(0, end);
			}
		}
		if (mHost.size() == 0)
		{
			end = url.find('#', 0);
			if (end < url.size())
			{
				mHost.assign(url.c_str(), end);
				url.erase(0, end);
			}
		}
	}
	if (mHost.size() == 0)
	{
		mHost = url;
		url.erase();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
