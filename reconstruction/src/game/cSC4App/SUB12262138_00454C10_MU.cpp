#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"

class cSLString_00454C10 : public cRZString
{
public:
	cSLString_00454C10(uint32_t group, uint32_t instance, int flags);   // 0x00603580

	int field_0x14;
	int field_0x18;
	int field_0x1c;
};
class cSC4AutoGamePause_00454C10
{
public:
	cSC4AutoGamePause_00454C10(bool pause_00454C10, bool hideUI, bool lockInput, bool restore);   // 0x005F9320
	~cSC4AutoGamePause_00454C10();                                                       // 0x005F9360

	bool state[4];
};
class cRZKeyboard_00454C10
{
public:
	static bool IsKeyDownNowStatic(uint32_t key);   // 0x00891AE4
};
bool SC4AskYesNo_00454C10(const cSLString_00454C10 &question_00454C10, const cSLString_00454C10 &title_00454C10, int flags, int parent);   // 0x0078DFF0

class cISC4App_00454C10
{
public:
	virtual void vfn_0x00_00454C10();
	virtual void vfn_0x04_00454C10();
	virtual void vfn_0x08_00454C10();
	virtual void vfn_0x0c_00454C10();
	virtual void vfn_0x10_00454C10();
	virtual void vfn_0x14_00454C10();
	virtual void vfn_0x18_00454C10();
	virtual void vfn_0x1c_00454C10();
	virtual bool RequestCloseCity(bool askFirst);   // 0x20
	virtual bool RequestSaveCity_00454C10(int reason, bool skipDialog);   // 0x24
	virtual void vfn_0x28_00454C10();
	virtual void vfn_0x2c_00454C10();
	virtual void vfn_0x30_00454C10();
	virtual void vfn_0x34_00454C10();
	virtual bool CloseCity_00454C10();   // 0x38
	char pad_0x04[0x50 - 0x04];
	void *city;   // 0x50
};
class cSC4App_00454C10 : public cISC4App_00454C10
{
public:
	virtual bool RequestCloseCity(bool askFirst);
};
#pragma code_seg(".text$00454C10")
// closes the city; asks for saving first, Alt held down skips the dialog
bool cSC4App_00454C10::RequestCloseCity(bool askFirst)
{
	cSC4AutoGamePause_00454C10 pause_00454C10(false, true, true, true);
	if (city)
	{
		if (askFirst)
		{
			cSLString_00454C10 question_00454C10(0x6a231eaa, 0x2a56cda8, 1);
			cSLString_00454C10 title_00454C10(0x6a231eaa, 0x2a56cd9b, 1);
			if (SC4AskYesNo_00454C10(question_00454C10, title_00454C10, 0, 0))
			{
				// a named bool: the binary stores the byte in a slot of its own (0x00454C91) and pushes it from there
				bool isAltDown = cRZKeyboard_00454C10::IsKeyDownNowStatic(0x12);
				if (RequestSaveCity_00454C10(1, isAltDown))
					return CloseCity_00454C10();
				return false;
			}
		}
		return CloseCity_00454C10();
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
