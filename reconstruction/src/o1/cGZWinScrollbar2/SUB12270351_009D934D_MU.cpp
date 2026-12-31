// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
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
#include "cGZWinFolderRow.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// ---- f147: tab-strip window (iface at +0, cGZWin at +4; ctor 0x9D774A)
class cIGZSizedT_009D934D : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};
class cObjMeasT_009D934D : public cIGZUnknown { public: virtual void M3_009D934D() = 0; virtual void M4_009D934D() = 0; virtual const char *M5_009D934D() = 0; virtual unsigned M6_009D934D() = 0; virtual unsigned M7_009D934D() = 0; };

class cTabsP_009D934D;

class cTabsP_009D934D : public cIGZUnknown, public cGZWinFolderRow
{
public:
	bool QIP_009D934D(uint32_t iid, void **out);    // 0x009D6BDF
	void SetImage_009D934D(cIGZSizedT_009D934D *obj);        // 0x009D6C36
	void DrawTab_009D934D(cTabEntryP *e, bool sel, bool first, bool last);   // 0x009D6F8A
	bool FitsP_009D934D(cObjMeasT_009D934D *obj);            // 0x009D736D
	bool DistributeP_009D934D();                    // 0x009D73F8
	bool AddTabP_009D934D(cIGZString *text, int32_t id);   // 0x009D7C19
	cTabsP_009D934D *DelDtorP_009D934D(uint32_t flags);      // 0x009D7B87
	int32_t TotalWidthP_009D934D();                 // 0x009D71E4 (integrated as cTabsF31)
};

__declspec(selectany) extern const int kMinPadP = 4;

struct cIWSvc147_009D934D;

// ---- f147: the scroll/slider-style window (cGZWin at +0, a second interface at +0xD8; see
// cAcc*F31 in GZWinTabs.cpp for its accessors; its draw routine is 0x9D86D9)
class cISndTargetR_009D934D : public cIGZUnknown
{
public:
	virtual bool Forward(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
};
template <class T> struct cRefHandR_009D934D
{
	cRefHandR_009D934D() : p(0) {}
	~cRefHandR_009D934D() { if (p) p->Release(); }
	cRefHandR_009D934D &Assign(T *q);   // 0x005447B0
	T *p;
};
class cRW_009D934D;
class cRIcall_009D934D {  public:virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0;
	virtual void *m0c_009D934D() = 0;
	virtual void s10_009D934D() = 0; virtual void s14_009D934D() = 0;
	virtual bool m18(int32_t v, bool notify) = 0;
};

class cRI_009D934D
{
public:
	virtual void ri0_009D934D() = 0;
	bool SetPos147_009D934D(int32_t v, bool notify);   // 0x009D7DE1
	int32_t pos;                  // +4
	int32_t lo;                   // +8
	int32_t hi;                   // +0xC
	int32_t a10;                  // +0x10
	int32_t a14;                  // +0x14
	int32_t a18;                  // +0x18
	cRefHandR_009D934D<cISndTargetR_009D934D> hF4;  // +0x1C
	cRefHandR_009D934D<cISndTargetR_009D934D> hF8;  // +0x20
	cRefHandR_009D934D<cISndTargetR_009D934D> hFC;  // +0x24
	int32_t border;               // +0x28 (R+0x100)
	int32_t f104;                 // +0x2C
	int32_t f108;                 // +0x30
	int32_t f10C;                 // +0x34
	int32_t f110;                 // +0x38
	int32_t f114;                 // +0x3C
	int32_t f118;                 // +0x40
	int32_t thumbPos;             // +0x44 (R+0x11C)
	int32_t thumbSize;            // +0x48
	int32_t f124;                 // +0x4C
	uint8_t flags50;              // +0x50
	uint8_t vertical;             // +0x51
	uint8_t dir;                  // +0x52 (R+0x12A)
	uint8_t kind;                 // +0x53
};

class cRW_009D934D : public cGZWin, public cRI_009D934D
{
public:
	cIGZWin *Target_009D934D() { return notificationTarget; }
	bool QIR_009D934D(uint32_t iid, void **out);                  // 0x009D7D6A
	bool DoMessageR_009D934D(cGZMessage &m);                       // 0x009D7F1D
	bool ShutdownR_009D934D();                                     // 0x009D8062
	static void __cdecl OnTimerR_009D934D(cRW_009D934D *w);                 // 0x009D7FDB
	void CalcSizes_009D934D();                                     // 0x009D80AD
	void Relayout();                                      // 0x009D8343
	void SetAreaR_009D934D(int32_t l, int32_t t, int32_t r, int32_t b);   // 0x009D8423
	int32_t HitPart_009D934D(int32_t x, int32_t y);                // 0x009D85BC
	bool MouseDownR_009D934D(int32_t x, int32_t y, uint32_t flags);   // 0x009D918A
	bool MouseUpR_009D934D(int32_t x, int32_t y, uint32_t flags);     // 0x009D9303
	bool GZOnMouseMove_009D934D(int32_t x, int32_t y, uint32_t flags);   // 0x009D934D
	bool InitR_009D934D();                                           // 0x009D9537
	void DtorBodyR_009D934D();                                       // 0x009D8004
	cRW_009D934D *DelDtorR_009D934D(uint32_t flags);                          // 0x009D951B
};
#pragma code_seg(".text$009D934D")
bool cRW_009D934D::GZOnMouseMove_009D934D(int32_t x, int32_t y, uint32_t flags)
{
	if (IsMouseCaptured())
	{
		switch (kind)
		{
		case 1:
		case 2:
		case 3:
		case 4:
			{
				int32_t part = HitPart_009D934D(x, y);
				if (dir != part)
				{
					dir = (uint8_t)part;
					InvalidateSelfAndParents();
				}
				break;
			}
		case 5:
			{
				if (thumbSize <= 0)
					return false;
				int32_t range = hi - lo;
				if (range < 0)
					range = 0;
				range -= a10;
				if (range < 0)
					range = 0;
				int32_t moved, length;
				if (!vertical)
				{
					moved = x - f124;
					const cRZRect *a = &area;   // (as in Relayout, 0x009D8343)
					length = a->right - border * 2 - a->left;
				}
				else
				{
					moved = y - f124;
					length = area.bottom - border * 2 - area.top;
				}
				int32_t travel = length - thumbSize;
				if (travel > 0)
					((cRIcall_009D934D *)(cRI_009D934D *)this)->m18(moved * range / travel, true);
				else
					((cRIcall_009D934D *)(cRI_009D934D *)this)->m18(0, true);
				break;
			}
		}
	}
	else
	{
		int32_t part = HitPart_009D934D(x, y);
		if (dir != part)
		{
			dir = (uint8_t)part;
			InvalidateSelfAndParents();
		}
	}
	return false;
}
#pragma code_seg()
