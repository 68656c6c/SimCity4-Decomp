// flags: o1
// cGZWinHTML::SetRelativeURL: loads the current URL with something added at its end.
#include "cGZWinHTML.h"

#pragma code_seg(".text$008FC2BD")
bool cGZWinHTML::SetRelativeURL(const cRZString &suffix)
{
	cRZString url;
	url = currentURL.GetFullURL();
	const std::string *added = &suffix;
	url.append(*added);
	return SetURL(url, false);
}
#pragma code_seg()
