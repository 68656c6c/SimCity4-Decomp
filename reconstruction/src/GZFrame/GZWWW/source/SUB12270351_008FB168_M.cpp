// flags: o1
// cGZWinHTML::SetURL.
#include "cGZWinHTML.h"
#include "cIGZWWWSystem.h"

#pragma code_seg(".text$008FB168")
// Starts loading a document. Unless "reload" is set, nothing is done when the URL is the current one.
bool cGZWinHTML::SetURL(cRZURL &url, bool reload)
{
	bool sameURL = false;
	bool useCache = true;
	if (!IsInitialized() || !webSystem)
		return false;
	if (url.GetFullURL().size() == 0)
		return false;
	if (!reload && currentURL.GetFullURL() == url.GetFullURL())
		return true;
	if (currentURL.GetFullURL() == url.GetFullURL())
	{
		sameURL = true;
		useCache = false;
		newURL = currentURL;
	}
	else
		newURL.ChangeURL(url.GetFullURL(), &baseURL);
	if (documentState == kLoading)
	{
		if (sameURL)
			return true;
		CancelCurrentLoadRequest();
	}
	documentState = kLoading;
	cGZMessage started;
	started.type = kMessageStateChanged;
	started.data2 = 1;
	started.data3 = 0;
	started.data1 = reinterpret_cast<uint32_t>(this);
	SendMsg(notificationTarget, started);
	if (!webSystem->LoadDocument(newURL, this, 0, 0, useCache))
	{
		documentState = kNotLoaded;
		cGZMessage failed;
		failed.type = kMessageStateChanged;
		failed.data2 = 0;
		failed.data3 = 1;
		failed.data1 = reinterpret_cast<uint32_t>(this);
		SendMsg(notificationTarget, failed);
	}
	return true;
}
#pragma code_seg()
