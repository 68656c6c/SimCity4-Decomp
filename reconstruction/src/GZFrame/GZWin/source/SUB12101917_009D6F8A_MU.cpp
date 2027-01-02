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

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

template <int N> struct Idx_009D6F8A {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009D6F8A<N>) = 0; };
template <> struct Fill<0> {};

// ---- f147: tab-strip window (iface at +0, cGZWin at +4; ctor 0x9D774A)
class cIGZSizedT_009D6F8A : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};
class cISelT_009D6F8A : public Fill<0x94 / 4>
{
public:
	virtual int m94(int a, int b) = 0;
	virtual void s98_009D6F8A() = 0; virtual void s9c_009D6F8A() = 0; virtual void sa0_009D6F8A() = 0; virtual void sa4_009D6F8A() = 0; virtual void sa8_009D6F8A() = 0;
	virtual void sac_009D6F8A() = 0; virtual void sb0_009D6F8A() = 0; virtual void sb4_009D6F8A() = 0; virtual void sb8_009D6F8A() = 0; virtual void sbc_009D6F8A() = 0;
	virtual int mC0_009D6F8A(const char *a, unsigned b) = 0;
	virtual void sc4_009D6F8A() = 0; virtual void sc8_009D6F8A() = 0; virtual void scc_009D6F8A() = 0;
	virtual void mD0(void *buf, cRZRect *r, const char *data, unsigned len, int a, uint32_t b, uint32_t c, int d, int f) = 0;
};
class cObjMeasT_009D6F8A : public cIGZUnknown { public: virtual void M3_009D6F8A() = 0; virtual void M4_009D6F8A() = 0; virtual const char *M5_009D6F8A() = 0; virtual unsigned M6_009D6F8A() = 0; virtual unsigned M7_009D6F8A() = 0; };

struct cTabEntryP_009D6F8A
{
	cRZString text;     // +0
	cRZRect rect;       // +0x14
	int32_t id;         // +0x24
};

class cTabsP_009D6F8A;
class cGZWinFolderRow_009D6F8A : public cGZWin
{
public:
	bool Init_009D6F8A();                          // 0x009D6E93
	bool GZPaint_009D6F8A();                          // 0x009D72DD
	bool GZOnMouseDownL_009D6F8A(int32_t x, int32_t y, uint32_t flags);   // 0x009D6F24
	cIGZBuffer *objImg;                    // +0xD8
	uint32_t halfW;                        // +0xDC
	uint32_t height;                       // +0xE0
	std::list<cTabEntryP_009D6F8A> entries;         // +0xE4
	uint32_t gap;                          // +0xE8
	cISelT_009D6F8A *objSel;                   // +0xEC
	int32_t selIndex;                      // +0xF0
	int32_t tabCount;                      // +0xF4
};

class cTabsP_009D6F8A : public cIGZUnknown, public cGZWinFolderRow_009D6F8A
{
public:
	bool QIP_009D6F8A(uint32_t iid, void **out);    // 0x009D6BDF
	void SetImage_009D6F8A(cIGZSizedT_009D6F8A *obj);        // 0x009D6C36
	void DrawTab(cTabEntryP_009D6F8A *e, bool sel, bool first, bool last);   // 0x009D6F8A
	bool FitsP_009D6F8A(cObjMeasT_009D6F8A *obj);            // 0x009D736D
	bool DistributeP_009D6F8A();                    // 0x009D73F8
	bool AddTabP_009D6F8A(cIGZString *text, int32_t id);   // 0x009D7C19
	cTabsP_009D6F8A *DelDtorP_009D6F8A(uint32_t flags);      // 0x009D7B87
	int32_t TotalWidthP_009D6F8A();                 // 0x009D71E4 (integrated as cTabsF31)
};

__declspec(selectany) extern const int kMinPadP = 4;

struct cIWSvc147_009D6F8A;

#pragma code_seg(".text$009D6F8A")
void cTabsP_009D6F8A::DrawTab(cTabEntryP_009D6F8A *e, bool sel, bool first, bool last)
{
    int32_t offL = 0;
    int32_t offR = 0;
    int32_t a = halfW >> 3;
    int32_t pad = std::max(kMinPadP, a);
    if (sel)
    {
        if (!first)
            offL = -2;
        if (!last)
            offR += 2;
    }
    const cRZRect *er = &e->rect;
    cRZRect r1_009D6F8A(0, 0, pad, height);
    cRZRect r2_009D6F8A(offL + er->left, 0, er->left + pad + offL, height);
    if (sel)
    {
        r1_009D6F8A.left = halfW;
        r1_009D6F8A.right = halfW + pad;
    }
    r2_009D6F8A.Offset(rect24.left, rect24.top);
    member6C->Blt(objImg, r1_009D6F8A, r2_009D6F8A);
    r1_009D6F8A.left += pad;
    r1_009D6F8A.right += pad;
    r2_009D6F8A.Set(er->left + pad + offL, 0, offR - pad + e->rect.right, height);
    r2_009D6F8A.Offset(rect24.left, rect24.top);
    member6C->BltTiled(objImg, r1_009D6F8A, r2_009D6F8A, 0, 0);
    int32_t w = halfW - pad * 2;
    r1_009D6F8A.left += w;
    r1_009D6F8A.right += w;
    r2_009D6F8A.Set(e->rect.right - pad + offR, 0, e->rect.right + offR, height);
    r2_009D6F8A.Offset(rect24.left, rect24.top);
    member6C->Blt(objImg, r1_009D6F8A, r2_009D6F8A);
    if (objSel)
    {
        cRZRect r3 = *er;
        r3.top += (r3.bottom - r3.top - objSel->m94(0, 0)) / 2;
        r3.Offset(rect24.left, rect24.top);
        objSel->mD0(member68, &r3, e->text.data(), e->text.size(), 1, 0x8000000, 0x8000000, 0, 0);
    }
}
#pragma code_seg()
