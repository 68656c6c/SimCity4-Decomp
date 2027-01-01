#include <string.h>
#include <string>

#include "cSLString.h"
#include "cSC4App.h"

class cSC4AutoGamePause
{
public:
	cSC4AutoGamePause(bool pause, bool hideUI, bool lockInput, bool restore);   // 0x005F9320
	~cSC4AutoGamePause();                                                       // 0x005F9360

	bool state[4];
};
class cRZKeyboard_00454C10
{
public:
	static bool IsKeyDownNowStatic(uint32_t key);   // 0x00891AE4
};
bool SC4AskYesNo_00454C10(const cSLString &question, const cSLString &title, int flags, int parent);   // 0x0078DFF0

#pragma code_seg(".text$00454C10")
// closes the city; asks for saving first, Alt held down skips the dialog
bool cSC4App::RequestCloseCity(bool askFirst)
{
	cSC4AutoGamePause pause(false, true, true, true);
	if (mCity)
	{
		if (askFirst)
		{
			cSLString question(0x6a231eaa, 0x2a56cda8, 1);
			cSLString title(0x6a231eaa, 0x2a56cd9b, 1);
			if (SC4AskYesNo_00454C10(question, title, 0, 0))
			{
				// a named bool: the binary stores the byte in a slot of its own (0x00454C91) and pushes it from there
				bool isAltDown = cRZKeyboard_00454C10::IsKeyDownNowStatic(0x12);
				if (RequestSaveCity(1, isAltDown))
					return CloseCity();
				return false;
			}
		}
		return CloseCity();
	}
	return false;
}
#pragma code_seg()
