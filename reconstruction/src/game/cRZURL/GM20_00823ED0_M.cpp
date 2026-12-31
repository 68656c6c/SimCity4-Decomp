#include "cRZURL.h"

#pragma code_seg(".text$00823ED0")
bool cRZURL::ChangeURL(const cRZString &url, cRZURL *base)
{
	if (base)
	{
		const cRZString *full = &base->mURL;
		if (full->size() != 0)
			return ChangeURL(url, full);
	}
	return ChangeURL(url, static_cast<const cRZString *>(0));
}
#pragma code_seg()
