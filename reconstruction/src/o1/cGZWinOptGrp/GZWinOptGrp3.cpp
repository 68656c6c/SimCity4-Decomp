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
	virtual void U03(); virtual void U04(); virtual void Slot05(int32_t a, bool b); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11();
	virtual int32_t CharHeight();   // slot 12
};

class cIGZOptGrpService : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04();
	virtual cIGZOptGrpFont *GetFont(uint32_t id);   // slot 5
	virtual void U06(); virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10(); virtual void U11();
	virtual void U12(); virtual void U13(); virtual void U14(); virtual void U15(); virtual void U16(); virtual void U17();
	virtual void U18(); virtual void U19(); virtual void U20(); virtual void U21(); virtual void U22(); virtual void U23();
	virtual void U24(); virtual void U25();
	virtual bool Create26(uint32_t a, uint32_t b, void **out);   // slot 26
};
typedef cRZSysServPtrGame<cIGZOptGrpService, 0x22C2EB1F, 0xC2C2EB0F> cOptGrpSvcPtr;   // ctor 0x007B2480, dtor 0x007B24B0

bool __cdecl OptGrpEnumCb7543(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x009C7543

class cIGZOptGrpChild70 : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void Slot05(int32_t a, bool b); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11(); virtual void U12(); virtual void U13(); virtual void U14();
	virtual void U15(); virtual void U16(); virtual void U17(); virtual void U18();
	virtual void U19(); virtual void U20(); virtual void U21(); virtual void U22();
	virtual void SetStateColor(int32_t index, uint32_t color);   // slot 23
	virtual void U24(); virtual void U25();
	virtual void ClearStateColor(int32_t index);   // slot 26
};

#pragma code_seg(".text$009C7288")
bool cGZWinOptGrp::SetValue(uint32_t id)
{
	cIGZOptGrpChild70 *obj = 0;
	if (GetChildAs(unkF8, 0x8810, (void **)&obj))
	{
		obj->Slot05(1, false);
		obj->Release();
	}
	obj = 0;
	bool ok = GetChildAs(id, 0x8810, (void **)&obj);
	if (ok)
	{
		unkF8 = id;
		obj->Slot05(1, true);
		obj->Release();
		PostMsg(notificationTarget, 3, 0x88710F1C, GetID(), unkF8);
		ok = true;
	}
	return ok;
}

#pragma code_seg(".text$009C7543")
bool __cdecl OptGrpEnumCb7543(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	cIGZWinOptGrp *grp = 0;
	if (!parent->QueryInterface(0xA1336CC0, (void **)&grp))
		return false;
	cIGZOptGrpChild70 *child = (cIGZOptGrpChild70 *)object;
	int32_t *colors = (int32_t *)context;
	if (grp->GetOptGrpFlag(0x1000000))
	{
		child->SetStateColor(0, colors[2]);
		child->SetStateColor(1, colors[2]);
	}
	else
	{
		child->ClearStateColor(0);
		child->ClearStateColor(1);
	}
	if (grp->GetOptGrpFlag(0x2000000))
	{
		child->SetStateColor(2, colors[3]);
		child->SetStateColor(3, colors[3]);
	}
	else
	{
		child->ClearStateColor(2);
		child->ClearStateColor(3);
	}
	if (grp->GetOptGrpFlag(0x4000000))
	{
		child->SetStateColor(4, colors[4]);
		child->SetStateColor(5, colors[4]);
	}
	else
	{
		child->ClearStateColor(4);
		child->ClearStateColor(5);
	}
	grp->Release();
	return true;
}
#pragma code_seg()
