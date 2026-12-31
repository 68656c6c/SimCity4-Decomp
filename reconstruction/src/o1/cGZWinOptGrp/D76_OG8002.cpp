// flags: o1
// NEAR MISS (f184): Helper8002 0x9C8002 -- structure matches; local slot order (y0 at -8 vs -0xc) and edi/ebx swap (limit vs reverse_iterator) differ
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

class cIGZChildText : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();
	virtual void SetText(cIGZString *text);   // slot 4
	virtual void Slot5(uint32_t a, uint32_t b);
	virtual void U06(); virtual void Slot7(uint32_t a, uint32_t b); virtual void U08(); virtual void U09();
	virtual void SetColor(uint32_t color);   // slot 10
	virtual void U11(); virtual void U12(); virtual void U13(); virtual void U14();
	virtual void U15(); virtual void Slot16(uint32_t a); virtual void U17();
	virtual void SetFont(cIGZUnknown *font);   // slot 18
};

class cIGZOptBtn184 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // slot 3
};

#pragma code_seg(".text$009C8002")
bool cGZWinOptGrp::on_layout(int32_t a, int32_t b)
{
	int32_t y;
	int32_t y0 = gutterY;
	if (flags & 1)
	{
		cIGZChildText *t = 0;
		GetChildAs(0x2E3A3E5, 0x212CDC1F, (void **)&t);
		if (t)
		{
			t->Slot5(0, 0);
			t->AsIGZWin()->GZWinMoveTo(gutterX, gutterY);
			y0 = gutterY + y0 + t->AsIGZWin()->GetH();
			t->Release();
		}
	}
	if (unkE4 != 1)
	{
		int32_t maxW = 0;
		int32_t x = gutterX;
		y = y0;
		int32_t limit = b - gutterY;
		cGZWinChildList *cl = LockChildren();
		std::list<cIGZWin *>::reverse_iterator rit = cl->children.rbegin();
		std::list<cIGZWin *>::reverse_iterator rlast = cl->children.rend();
		cIGZOptBtn184 *c;
		while (rit != rlast)
		{
			if ((*rit)->QueryInterface(0x8810, (void **)&c))
			{
				cIGZWin *w = c->AsIGZWin();
				if (w->GetH() + y > limit)
				{
					x += gutterX + maxW;
					y = y0;
				}
				int32_t ww = w->GetW();
				if (ww > maxW)
					maxW = ww;
				w->GZWinMoveTo(x, y);
				y += w->GetH();
				c->Release();
				c = 0;
			}
			++rit;
		}
		UnlockChildren(cl);
	}
	return true;
}

#pragma code_seg()
