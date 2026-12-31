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
struct cWords4_009C7803
{
	cWords4_009C7803() { w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; }
	uint16_t w[4];
};

class cIGZOptGrpFont_009C7803 : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11();
	virtual int32_t CharHeight();   // slot 12
};

class cIGZOptGrpService_009C7803 : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04();
	virtual cIGZOptGrpFont_009C7803 *GetFont(uint32_t id);   // slot 5
};
typedef cRZSysServPtrGame<cIGZOptGrpService_009C7803, 0x22C2EB1F, 0xC2C2EB0F> cOptGrpSvcPtr_009C7803;   // ctor 0x007B2480, dtor 0x007B24B0

#pragma code_seg(".text$009C7803")
bool cGZWinOptGrp::GZPaint()
{
	if (backBitmap)
	{
		member6C->BltTiled(backBitmap, *backBitmap->GetBufferArea(), rect24, 0, 0);
	}
	else if (flags & 4)
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(rect24);
	}
	if (flags & 8)
	{
		cRZRect r;
		r.left = rect24.left;
		r.top = rect24.top;
		r.right = rect24.right - 1;
		r.bottom = rect24.bottom - 1;
		member6C->SetColor(colorW0);
		member6C->Line(r.left, r.top, r.left, r.bottom);
		member6C->SetColor(colorW1);
		member6C->Line(r.left, r.top, r.right, r.top);
		member6C->SetColor(colorW2);
		member6C->Line(r.right, r.top, r.right, r.bottom);
		member6C->SetColor(colorW3);
		member6C->Line(r.left, r.bottom, r.right, r.bottom);
	}
	return true;
}
#pragma code_seg()
