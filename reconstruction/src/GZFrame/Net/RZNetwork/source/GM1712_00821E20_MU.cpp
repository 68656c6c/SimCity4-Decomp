#include "cRZURL.h"

#pragma code_seg(".text$00821E20")
cRZURL &cRZURL::operator=(const cRZURL &src)
{
	if (&src != this)
	{
		mAllowRelative = src.mAllowRelative;
		mParsed = src.mParsed;
		mSchemeType = src.mSchemeType;
		mURL = src.mURL;
		mScheme = src.mScheme;
		mUsername = src.mUsername;
		mPassword = src.mPassword;
		mHost = src.mHost;
		mPath = src.mPath;
		mParams = src.mParams;
		mQuery = src.mQuery;
		mFragment = src.mFragment;
		mPort = src.mPort;
	}
	return *this;
}
#pragma code_seg()
