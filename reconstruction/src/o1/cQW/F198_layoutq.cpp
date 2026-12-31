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

class cIQ12 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void m30() = 0; };
class cIChildQ { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void m1c() = 0;
	virtual void s20() = 0;
	virtual bool m24(uint32_t a) = 0;
	virtual bool m28(uint32_t a) = 0;
	virtual bool m2c(uint32_t a) = 0;
	virtual bool m30(uint32_t a) = 0;
};
struct cChildQ : public cIChildQ { cGZWin w; };
struct cIWSvc147;

class cQW : public cGZWin
{
public:
	bool InitQ();                          // 0x009D6CF6
	bool GZPaint_009D7459();                        // 0x009D7459
	bool OnClickQ(int32_t x, int32_t y, uint32_t flags);   // 0x009D74F5
	std::list<cTabEntryP> texts;           // +0xD8
	std::list<cChildQ *> objs;             // +0xDC
	cIGZSizedT *objE0;                     // +0xE0
	cIGZSizedT *objImg;                    // +0xE4
	uint32_t halfW;                        // +0xE8
	uint32_t height;                       // +0xEC
	bool dirty;                            // +0xF0
	int32_t count;                         // +0xF4 (named gap/count below by use)
};

#pragma code_seg(".text$009D7459")
bool cQW::GZPaint_009D7459()
{
	if (dirty)
		((cIQ12 *)((char *)this - 4))->m30();
	int32_t i = 0;
	for (std::list<cChildQ *>::reverse_iterator it = objs.rbegin(); it != objs.rend(); ++it, i++)
	{
		cChildQ *c = *it;
		c->w.GZWinMoveTo(0, (height - 4) * i);
		c->w.GZPaint();
	}
	return true;
}

#pragma code_seg()
