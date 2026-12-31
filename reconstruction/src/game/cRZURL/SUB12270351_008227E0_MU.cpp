// flags: o2
// cRZURL::ParseServerAndPort: takes "//host:port" off the front of url. Class as in 0x00823A90.
#include "cRZURL.h"

#pragma code_seg(".text$008227E0")
bool cRZURL::ParseServerAndPort(cRZString &url)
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
