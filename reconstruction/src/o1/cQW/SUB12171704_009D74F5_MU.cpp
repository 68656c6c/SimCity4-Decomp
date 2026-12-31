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
class cIGZSizedT_009D74F5 : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};
class cObjMeasT_009D74F5 : public cIGZUnknown { public: virtual void M3_009D74F5() = 0; virtual void M4_009D74F5() = 0; virtual const char *M5_009D74F5() = 0; virtual unsigned M6_009D74F5() = 0; virtual unsigned M7_009D74F5() = 0; };

class cTabsP_009D74F5;

class cTabsP_009D74F5 : public cIGZUnknown, public cGZWinFolderRow
{
public:
	bool QIP_009D74F5(uint32_t iid, void **out);    // 0x009D6BDF
	void SetImage_009D74F5(cIGZSizedT_009D74F5 *obj);        // 0x009D6C36
	void DrawTab_009D74F5(cTabEntryP *e, bool sel, bool first, bool last);   // 0x009D6F8A
	bool FitsP_009D74F5(cObjMeasT_009D74F5 *obj);            // 0x009D736D
	bool DistributeP_009D74F5();                    // 0x009D73F8
	bool AddTabP_009D74F5(cIGZString *text, int32_t id);   // 0x009D7C19
	cTabsP_009D74F5 *DelDtorP_009D74F5(uint32_t flags);      // 0x009D7B87
	int32_t TotalWidthP_009D74F5();                 // 0x009D71E4 (integrated as cTabsF31)
};

__declspec(selectany) extern const int kMinPadP = 4;

class cIChildQ_009D74F5 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void m1c() = 0;
	virtual void s20_009D74F5() = 0;
	virtual bool m24_009D74F5(uint32_t a) = 0;
	virtual bool m28_009D74F5(uint32_t a) = 0;
	virtual bool m2c_009D74F5(uint32_t a) = 0;
	virtual bool m30_009D74F5(uint32_t a) = 0;
};
struct cChildQ_009D74F5 : public cIChildQ_009D74F5 { cGZWin w; };
struct cIWSvc147_009D74F5;
struct cPtrListT_009D74F5 { void RemoveT(cChildQ_009D74F5 *const &p); void PushFrontT(cChildQ_009D74F5 *const &p); };   // 0x92F4D7, 0x9D74D9

class cQW_009D74F5 : public cGZWin
{
public:
	bool InitQ_009D74F5();                          // 0x009D6CF6
	bool LayoutQ_009D74F5();                        // 0x009D7459
	bool GZOnMouseDownL_009D74F5(int32_t x, int32_t y, uint32_t flags);   // 0x009D74F5
	std::list<cTabEntryP> texts;           // +0xD8
	std::list<cChildQ_009D74F5 *> objs;             // +0xDC
	cIGZSizedT_009D74F5 *objE0;                     // +0xE0
	cIGZSizedT_009D74F5 *objImg;                    // +0xE4
	uint32_t halfW;                        // +0xE8
	uint32_t height;                       // +0xEC
	bool dirty;                            // +0xF0
	int32_t count;                         // +0xF4 (named gap/count below by use)
};

#pragma code_seg(".text$009D74F5")
bool cQW_009D74F5::GZOnMouseDownL_009D74F5(int32_t x, int32_t y, uint32_t flags)
{
	int32_t n = 0;
	if (y < (int32_t)(height - 4) * count + 4)
	{
		int32_t sel = count - (uint32_t)y / (height - 4) - 1;
		if (sel < 0)
			sel = 0;
		std::list<cChildQ_009D74F5 *>::iterator it = objs.begin();
		for (; it != objs.end(); ++it, n++)
		{
			if (n != sel)
				(*it)->m1c();
		}
		it = objs.begin();
		for (int32_t k = sel; k > 0; k--)
			++it;
		{
			cChildQ_009D74F5 *p = *it;
			((cPtrListT_009D74F5 *)&objs)->RemoveT(p);
			((cPtrListT_009D74F5 *)&objs)->PushFrontT(p);
		}
		SendMsg(notificationTarget, 3, 0xE87111BE, GetID(), 0);
		InvalidateSelfAndParents();
	}
	return false;
}
#pragma code_seg()
