#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "cSLString.h"
#include "cSC4App.h"

namespace nSC4UI
{
	void GenericNotificationDialog(const cIGZString &text, const cIGZString &caption);   // 0x0078DD80
}

#pragma code_seg(".text$00456910")
bool cSC4App::RequestLoadCity()
{
	bool loaded = false;
	if (mCity)
		RequestCloseCity(true);
	if (!mCity)
	{
		cRZString path;
		if (DoLoadCityUI(path))
		{
			loaded = LoadCity(path, 0);
			if (!loaded)
			{
				cSLString text(0x6a231eaa, 0xca56ce8c, true);
				cSLString caption(0x6a231eaa, 0x4a56cea6, true);
				nSC4UI::GenericNotificationDialog(text, caption);
			}
		}
	}
	return loaded;
}
#pragma code_seg()
