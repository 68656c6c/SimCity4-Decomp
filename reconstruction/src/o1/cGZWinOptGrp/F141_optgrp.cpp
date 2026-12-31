// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cIGZWinOptGrp.h"
#include "cGZWinOptGrp.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

// ---- cGZWinOptGrp (name from the registry: "GZWinOptGrp" = class 0xA1336CC1,
// interface id 0xA1336CC0 at +0xD8; names inferred). A container window that
// lays its children out in rows, with images and colours per state.
struct cWords4
{
	cWords4() { w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; }
	uint16_t w[4];
};

class cIGZOptGrpFont : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11();
	virtual int32_t CharHeight();   // slot 12
};

class cIGZOptGrpService : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04();
	virtual cIGZOptGrpFont *GetFont(uint32_t id);   // slot 5
};
typedef cRZSysServPtrGame<cIGZOptGrpService, 0x22C2EB1F, 0xC2C2EB0F> cOptGrpSvcPtr;   // ctor 0x007B2480, dtor 0x007B24B0

#pragma code_seg(".text$009C74FE")
bool cGZWinOptGrp::ClearFontColor(int32_t index)
{
	if (index >= 0)
	{
		if (index > 1)
		{
			if (index <= 4 && buttonFont)
				goto doit_c;
		}
		else if (labelFont)
		{
			SetFontColor(index, ((cIGZOptGrpFont *)labelFont)->CharHeight());
			return true;
		}
	}
	return false;
doit_c:
	SetFontColor(index, ((cIGZOptGrpFont *)buttonFont)->CharHeight());
	return true;
}

#pragma code_seg(".text$009C817E")
bool cGZWinOptGrp::Init()
{
	if (IsInitialized())
		return true;
	if (!check_btn_font())
		return false;
	if (!check_label_font())
		return false;
	if ((flags & 1) && !create_main_caption())
		return false;
	if (unkE4 == 0)
		AutoSize();
	else
		on_layout(GetW(), GetH());
	return cGZWin::Init();
}
#pragma code_seg()
