#include "cRZURL.h"
#pragma code_seg(".text$008226D0")
bool cRZURL::ParseUsernameAndPassword(cRZString &url)
{
	mUsername.erase();
	mPassword.erase();
	if (url.find("//") == 0)
	{
		cRZString::size_type at = url.find('@', 0);
		if (at < url.size())
		{
			mUsername.assign(url.c_str(), at);
			url.erase(0, at + 1);
			cRZString::size_type colon = mUsername.find(':', 0);
			if (colon < mUsername.size())
			{
				mPassword.assign(mUsername.c_str() + colon + 1, mUsername.size() - colon - 1);
				mUsername.erase(colon, mUsername.size() - colon);
			}
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
