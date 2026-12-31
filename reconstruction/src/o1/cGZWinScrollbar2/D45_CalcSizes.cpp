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
class cIGZSizedT : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};
class cObjMeasT : public cIGZUnknown { public: virtual void M3() = 0; virtual void M4() = 0; virtual const char *M5() = 0; virtual unsigned M6() = 0; virtual unsigned M7() = 0; };

class cTabsP;

class cTabsP : public cIGZUnknown, public cGZWinFolderRow
{
public:
	bool QIP(uint32_t iid, void **out);    // 0x009D6BDF
	void SetImage(cIGZSizedT *obj);        // 0x009D6C36
	void DrawTab(cTabEntryP *e, bool sel, bool first, bool last);   // 0x009D6F8A
	bool FitsP(cObjMeasT *obj);            // 0x009D736D
	bool DistributeP();                    // 0x009D73F8
	bool AddTabP(cIGZString *text, int32_t id);   // 0x009D7C19
	cTabsP *DelDtorP(uint32_t flags);      // 0x009D7B87
	int32_t TotalWidthP();                 // 0x009D71E4 (integrated as cTabsF31)
};

__declspec(selectany) extern const int kMinPadP = 4;

struct cIWSvc147;

// ---- f147: the scroll/slider-style window (cGZWin at +0, a second interface at +0xD8; see
// cAcc*F31 in GZWinTabs.cpp for its accessors; its draw routine is 0x9D86D9)
class cISndTargetR : public cIGZUnknown
{
public:
	virtual bool Forward(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
};
template <class T> struct cRefHandR
{
	cRefHandR() : p(0) {}
	~cRefHandR() { if (p) p->Release(); }
	cRefHandR &Assign(T *q);   // 0x005447B0
	T *p;
};
class cRW;

class cRI
{
public:
	virtual void ri0() = 0;
	bool SetPos147(int32_t v, bool notify);   // 0x009D7DE1
	int32_t pos;                  // +4
	int32_t lo;                   // +8
	int32_t hi;                   // +0xC
	int32_t a10;                  // +0x10
	int32_t a14;                  // +0x14
	int32_t a18;                  // +0x18
	cRefHandR<cISndTargetR> hF4;  // +0x1C
	cRefHandR<cISndTargetR> hF8;  // +0x20
	cRefHandR<cISndTargetR> hFC;  // +0x24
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

class cRW : public cGZWin, public cRI
{
public:
	cIGZWin *Target() { return notificationTarget; }
	bool QIR(uint32_t iid, void **out);                  // 0x009D7D6A
	bool DoMessageR(cGZMessage &m);                       // 0x009D7F1D
	bool ShutdownR();                                     // 0x009D8062
	static void __cdecl OnTimerR(cRW *w);                 // 0x009D7FDB
	void CalcSizes();                                     // 0x009D80AD
	void Relayout();                                      // 0x009D8343
	void SetAreaR(int32_t l, int32_t t, int32_t r, int32_t b);   // 0x009D8423
	int32_t HitPart(int32_t x, int32_t y);                // 0x009D85BC
	bool MouseDownR(int32_t x, int32_t y, uint32_t flags);   // 0x009D918A
	bool MouseUpR(int32_t x, int32_t y, uint32_t flags);     // 0x009D9303
	bool MouseMoveR(int32_t x, int32_t y, uint32_t flags);   // 0x009D934D
	bool InitR();                                           // 0x009D9537
	void DtorBodyR();                                       // 0x009D8004
	cRW *DelDtorR(uint32_t flags);                          // 0x009D951B
};

__forceinline void Cap147(int32_t &v, int32_t m) { if (v > m) v = m; }
__forceinline void Floor147(int32_t &v, int32_t m) { if (v < m) v = m; }

class cIImgR { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};

#pragma code_seg(".text$009D80AD")
void cRW::CalcSizes()
{
	flags50 &= ~1;
	f114 = 0;
	f118 = 0;
	if (!hF4.p && !hF8.p && !hFC.p)
	{
		border = 0x12;
		f10C = 4;
		if (!vertical)
		{
			f114 = 0x36;
			f118 = 0x12;
		}
		else
		{
			f114 = 0x12;
			f118 = 0x36;
		}
	}
	else if (!vertical)
	{
		if (hF4.p)
		{
			f118 = std::max(f118, (int32_t)(((cIImgR *)hF4.p)->GetHeight() >> 2));
			border = ((cIImgR *)hF4.p)->GetWidth() >> 1;
		}
		else
			border = 0;
		if (hF8.p)
		{
			f118 = std::max(f118, (int32_t)((cIImgR *)hF8.p)->GetHeight());
			f108 = ((cIImgR *)hF8.p)->GetWidth() >> 1;
			f104 = ((cIImgR *)hF8.p)->GetWidth() >> 2;
		}
		else
		{
			f108 = 0;
			f104 = 0;
		}
		if (hFC.p)
		{
			f118 = std::max(f118, (int32_t)(((cIImgR *)hFC.p)->GetHeight() >> 2));
			f110 = ((cIImgR *)hFC.p)->GetWidth() >> 1;
			f10C = ((cIImgR *)hFC.p)->GetWidth() >> 2;
		}
		else
		{
			f110 = 0;
			f10C = 0;
		}
		int32_t a2 = f10C * 2;
		int32_t b2 = f104 * 2;
		f114 = std::max(b2, a2) + border * 2;
	}
	else
	{
		if (hF4.p)
		{
			f114 = std::max(f114, (int32_t)(((cIImgR *)hF4.p)->GetWidth() >> 2));
			border = ((cIImgR *)hF4.p)->GetHeight() >> 1;
		}
		else
			border = 0;
		if (hF8.p)
		{
			f114 = std::max(f114, (int32_t)((cIImgR *)hF8.p)->GetWidth());
			f108 = ((cIImgR *)hF8.p)->GetHeight() >> 1;
			f104 = ((cIImgR *)hF8.p)->GetHeight() >> 2;
		}
		else
		{
			f108 = 0;
			f104 = 0;
		}
		if (hFC.p)
		{
			f114 = std::max(f114, (int32_t)(((cIImgR *)hFC.p)->GetWidth() >> 2));
			f110 = ((cIImgR *)hFC.p)->GetHeight() >> 1;
			f10C = ((cIImgR *)hFC.p)->GetHeight() >> 2;
		}
		else
		{
			f110 = 0;
			f10C = 0;
		}
		int32_t a2 = f10C * 2;
		int32_t b2 = f104 * 2;
		f118 = std::max(b2, a2) + border * 2;
	}
}


struct cRWObj { cRWObj(); char unknown_0x00[0x154]; };   // constructor 0x009D9445


#pragma code_seg()

