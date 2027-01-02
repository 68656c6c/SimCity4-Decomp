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
#include "cGZWinScrollbar2.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

// ---- f147: tab-strip window (iface at +0, cGZWin at +4; ctor 0x9D774A)
class cIGZSizedT : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};
class cISelT : public Fill<0x94 / 4>
{
public:
	virtual int m94(int a, int b) = 0;
	virtual void s98() = 0; virtual void s9c() = 0; virtual void sa0() = 0; virtual void sa4() = 0; virtual void sa8() = 0;
	virtual void sac() = 0; virtual void sb0() = 0; virtual void sb4() = 0; virtual void sb8() = 0; virtual void sbc() = 0;
	virtual int mC0(const char *a, unsigned b) = 0;
	virtual void sc4() = 0; virtual void sc8() = 0; virtual void scc() = 0;
	virtual void mD0(void *buf, cRZRect *r, const char *data, unsigned len, int a, uint32_t b, uint32_t c, int d) = 0;
};
class cObjMeasT : public cIGZUnknown { public: virtual void M3() = 0; virtual void M4() = 0; virtual const char *M5() = 0; virtual unsigned M6() = 0; virtual unsigned M7() = 0; };
class cIGZSvc673960T { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
    virtual cISelT *m24(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e) = 0; };
class cIGZNameLookupT { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
	virtual cIGZSizedT *m14(unsigned id) = 0;
	virtual void m18() = 0;
	virtual cIGZSizedT *m1c(unsigned id) = 0;
};

cIGZNameLookupT *GetNameTable();   // 0x00913C72

struct cEntryListT { void PushBackT(const cTabEntryP &e); void DtorT(); };   // 0x9D7712 is the list dtor
struct cAccListT { void DtorT(); };   // 0x96EDBC (list<cAccelItem*> base dtor)   // list<entry>::push_back, 0x009D7BFF (shared with other lists)
class cTabsP;

class cTabsP : public cIGZUnknown, public cGZWinFolderRow
{
public:
	bool QueryInterface(uint32_t iid, void **out);   // 0x009D6BDF
	void SetImage(cIGZSizedT *obj);        // 0x009D6C36
	void DrawTab(cTabEntryP *e, bool sel, bool first, bool last);   // 0x009D6F8A
	bool FitsP(cObjMeasT *obj);            // 0x009D736D
	bool DistributeP();                    // 0x009D73F8
	bool AddTabP(cIGZString *text, int32_t id);   // 0x009D7C19
	cTabsP *DelDtorP(uint32_t flags);      // 0x009D7B87
	int32_t TotalWidthP();                 // 0x009D71E4 (integrated as cTabsF31)
};

#pragma code_seg(".text$009D6BDF")
bool cTabsP::QueryInterface(uint32_t iid, void **out)
{
	if (iid != 0xA13351A3)
		return cGZWin::QueryInterface(iid, out);
	*out = this;
	((cIGZUnknown *)this)->AddRef();
	return true;
}

#pragma code_seg(".text$009D6C36")
void cTabsP::SetImage(cIGZSizedT *obj)
{
	if (obj != objImg)
	{
		if (obj)
			obj->AddRef();
		if (objImg)
			objImg->Release();
		objImg = obj;
		if (obj)
		{
			halfW = obj->GetWidth() >> 1;
			height = objImg->GetHeight();
		}
		else
		{
			halfW = 0;
			height = 0;
		}
	}
}

#pragma code_seg(".text$009D6E93")
bool cGZWinFolderRow::Init()
{
	cGZWin::Init();
	if (!objSel)
	{
		cRZSysServPtrGame<cIGZSvc673960T, 0x00673960, 0x20673960> svc;
		objSel = ((cIGZSvc673960T *)svc)->m24(9, 0xF, 0, 0, 1);
	}
	if (!objImg)
	{
		objImg = GetNameTable()->m1c(0xE8963EDF);
		if (objImg)
		{
			objImg->AddRef();
			halfW = objImg->GetWidth() >> 1;
			height = objImg->GetHeight();
		}
	}
	return true;
}

#pragma code_seg(".text$009D72DD")
bool cGZWinFolderRow::GZPaint()
{
	std::list<cTabEntryP>::iterator it = entries.begin();
	int32_t count = tabCount;
	int32_t i = 0;
	cTabEntryP *selected = 0;
	for (; it != entries.end(); ++it, i++)
	{
		if (i != selIndex)
			((cTabsP *)((char *)this - 4))->DrawTab(&*it, false, i == 0, i == count - 1);
		else
			selected = &*it;
	}
	if (selected)
		((cTabsP *)((char *)this - 4))->DrawTab(selected, true, selIndex == 0, selIndex == count - 1);
	return true;
}

#pragma code_seg(".text$009D6F24")
bool cGZWinFolderRow::GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags)
{
	int32_t i = 0;
	for (std::list<cTabEntryP>::iterator it = entries.begin(); it != entries.end(); ++it, i++)
	{
		if (x >= it->a14 && x <= it->a1C)
		{
			selIndex = i;
			break;
		}
	}
	WindowToWindowCoordinates(parent, x, y);
	return SendMsg(parent, 7, x, y, flags);
}

__declspec(selectany) extern const int kMinPadP = 4;

#pragma code_seg(".text$009D736D")
bool cTabsP::FitsP(cObjMeasT *obj)
{
	int32_t w = GetW();
	int32_t width = objSel->mC0(obj->M5(), obj->M7());
	if (width >= w && tabCount == 0)
		return true;
	int32_t a = halfW >> 3;
	const int32_t &pad = std::max(kMinPadP, a);
	return TotalWidthP() + width + pad * 2 + 10 <= w;
}

#pragma code_seg(".text$009D73F8")
bool cTabsP::DistributeP()
{
	uint32_t total = TotalWidthP();
	std::list<cTabEntryP>::iterator it = entries.begin();
	while (total < (uint32_t)GetW())
	{
		if (it == entries.end())
			break;
		it->a1C++;
		++it;
		for (std::list<cTabEntryP>::iterator jt = it; jt != entries.end(); ++jt)
		{
			jt->a14++;
			jt->a1C++;
		}
		total++;
		if (it == entries.end())
			it = entries.begin();
	}
	return true;
}

#pragma code_seg(".text$009D7C19")
bool cTabsP::AddTabP(cIGZString *text, int32_t id)
{
	if (objSel)
	{
		cTabEntryP e;
		int32_t tw = TotalWidthP();
		const int32_t &pad = std::max(kMinPadP, (int32_t)(halfW >> 3));
		int32_t padv = pad;
		int32_t mw = objSel->mC0(text->ToChar(), text->Strlen()) + padv * 2 + 10;
		e.a20 = height;
		e.a14 = tw;
		e.a1C = mw + tw;
		e.a18 = 0;
		if (e.a1C <= GetW())
		{
			cIGZString &s = e.text;
			s = *text;
			e.id = id;
			((cEntryListT *)&entries)->PushBackT(e);
			tabCount++;
			return true;
		}
	}
	return false;
}


// ---- f147: the second window of the family (cTabsB in GZWinTabs.cpp; ctor 0x9D77CA)
class cIQ10 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0;
    virtual void m28(cIGZSizedT *obj) = 0; };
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
cIWSvc147 *GetSvc913d22();   // 0x00913D22

class cQW : public cGZWin
{
public:
	bool Init_009D6CF6();                          // 0x009D6CF6
	bool LayoutQ();                        // 0x009D7459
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

class cQP : public cIGZUnknown, public cQW
{
public:
	bool CallFirst9(uint32_t a);           // 0x009D725D
	bool RemoveBy30(uint32_t a);           // 0x009D75BB
	bool RemoveBy2C(uint32_t a);           // 0x009D762C
	bool AddText(cIGZString *text, int32_t id);   // 0x009D7D14
	void DtorBodyQ();                      // 0x009D7BD5
};

#pragma code_seg(".text$009D6CF6")
bool cQW::Init_009D6CF6()
{
	cGZWin::Init();
	if (!objE0)
	{
		if (GetSvc913d22())
		{
			cIGZNameLookupT *nt = GetNameTable();
			if (nt)
				((cIQ10 *)((char *)this - 4))->m28(nt->m14(0x68963C4C));
		}
	}
	if (!objImg)
	{
		cIGZNameLookupT *nt = GetNameTable();
		if (nt)
		{
			objImg = nt->m1c(0xE8963EDF);
			if (objImg)
			{
				objImg->AddRef();
				halfW = objImg->GetWidth() >> 1;
				height = objImg->GetHeight();
			}
		}
	}
	if (dirty)
		((cIQ12 *)((char *)this - 4))->m30();
	return true;
}

#pragma code_seg(".text$009D725D")
bool cQP::CallFirst9(uint32_t a)
{
	if (!objs.empty())
		return objs.front()->m24(a);
	return false;
}


#pragma code_seg(".text$009D7D14")
bool cQP::AddText(cIGZString *text, int32_t id)
{
	cTabEntryP e;
	cIGZString &s = e.text;
	s = *text;
	e.id = id;
	((cEntryListT *)&texts)->PushBackT(e);
	dirty = true;
	return true;
}


// ---- cGZWinScrollbar2 (cGZWinScrollbar2.h)
#pragma code_seg(".text$009D7D6A")
bool cGZWinScrollbar2::QueryInterface(uint32_t iid, void **out)
{
	if (iid != 0x4B42DA53)
		return cGZWin::QueryInterface(iid, out);
	*out = static_cast<cIGZWinScrollbar2 *>(this);
	AddRef();
	return true;
}



#pragma code_seg(".text$009D7F1D")
bool cGZWinScrollbar2::DoMessage(cGZMessage &m)
{
	int32_t span = pageSize - pageOverlap;
	bool one = true;
	if (span < 1)
		span = 1;
	if (m.type == kMessageRepeat)
	{
		int32_t step;
		switch (pressedPart)
		{
		case 1:
			if (hoverPart == 1)
				SetValue(value - lineSize, true);
			break;
		case 2:
			if (hoverPart == 2)
				SetValue(value - span, true);
			break;
		case 3:
			if (hoverPart == 3)
				SetValue(value + span, true);
			break;
		case 4:
			if (hoverPart == 4)
				SetValue(lineSize + value, true);
			break;
		}
		return one;
	}
	return cGZWin::DoMessage(m);
}

#pragma code_seg(".text$009D7FDB")
void __cdecl cGZWinScrollbar2::TimerCallback(void *window)
{
	cGZWinScrollbar2 *bar = static_cast<cGZWinScrollbar2 *>(window);
	bar->repeatTimer.SetPeriod(0x46);
	bar->PostMsg(bar, kMessageRepeat, 0, 0, 0);
}

#pragma code_seg(".text$009D8062")
bool cGZWinScrollbar2::Shutdown()
{
	cRZCallbackTimer *timer = &repeatTimer;
	timer->Stop();
	timer->SetCallbackFunction(0, this);
	arrowImage = 0;
	trackImage = 0;
	thumbImage = 0;
	return cGZWin::Shutdown();
}


#pragma code_seg(".text$009D8423")
void cGZWinScrollbar2::SetArea(int32_t l, int32_t t, int32_t r, int32_t b)
{
	if (layoutFlags & 1)
		CalcImageSizes();
	if (!vertical)
	{
		if (fixedHeight)
			cGZWin::SetArea(l, t, r, t + fixedHeight);
		else
			cGZWin::SetArea(l, t, r, b);
	}
	else
	{
		if (fixedWidth)
			cGZWin::SetArea(l, t, l + fixedWidth, b);
		else
			cGZWin::SetArea(l, t, r, b);
	}
	layoutFlags |= 2;
}


#pragma code_seg(".text$009D918A")
bool cGZWinScrollbar2::GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags)
{
	int32_t part = PickPart(x, y);
	int32_t step = pageSize - pageOverlap;
	if (step < 1)
		step = 1;
	if (GZSetCapture())
	{
		switch (part)
		{
		case 1:
			SetValue(value - lineSize, true);
			repeatTimer.StartPeriodic(0x12C, AsIGZWin());
			break;
		case 2:
			SetValue(value - step, true);
			repeatTimer.StartPeriodic(0x12C, AsIGZWin());
			break;
		case 3:
			SetValue(value + step, true);
			repeatTimer.StartPeriodic(0x12C, AsIGZWin());
			break;
		case 4:
			SetValue(lineSize + value, true);
			repeatTimer.StartPeriodic(0x12C, AsIGZWin());
			break;
		case 5:
			if (!vertical)
				dragOffset = x - thumbPosition;
			else
				dragOffset = y - thumbPosition;
			break;
		}
		pressedPart = (uint8_t)part;
		InvalidateSelfAndParents();
	}
	return false;
}

#pragma code_seg(".text$009D9303")
bool cGZWinScrollbar2::GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags)
{
	if (GZAmCapturing())
	{
		GZReleaseCapture();
		pressedPart = 0;
		hoverPart = (uint8_t)PickPart(x, y);
		InvalidateSelfAndParents();
		repeatTimer.Stop();
	}
	return false;
}


#pragma code_seg(".text$009D9537")
bool cGZWinScrollbar2::Init()
{
	if (!IsInitialized())
	{
		repeatTimer.SetCallbackFunction(TimerCallback, this);
		cIGZWinCtrlMgr *controls = RZGetWinCtrlMgr();
		if (!arrowImage.p && !trackImage.p)
		{
			arrowImage = controls->SystemBMP(vertical == 1 ? 0x0BD7935F : 0x4BD79360);
			trackImage = controls->SystemBMP(vertical == 1 ? 0xCBD79361 : 0x8BD79361);
			thumbImage = controls->SystemBMP(vertical == 1 ? 0x4BD79362 : 0x0BD79363);
		}
		CalcImageSizes();
	}
	return cGZWin::Init();
}


// ---- f147: the three message listeners embedded in the window manager (at +0x1BC, +0x1C4
// and +0x1CC; constructor 0x9DAE9F). Each holds the manager at +4.
class cMsgPtS : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void s7() = 0; virtual void s8() = 0;
	virtual uint32_t m24() = 0;
	virtual const cRZPoint *m28(cRZPoint *tmp) = 0;
	virtual uint32_t m2c() = 0;
	virtual uint32_t m30() = 0;
};
class cMsgKeyS : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void s7() = 0; virtual void s8() = 0;
	virtual uint32_t m24() = 0;
	virtual uint32_t m28() = 0;
	virtual uint32_t m2c() = 0;
	virtual uint32_t m30() = 0;
};
class cIWmMgr147 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0;
	virtual void m44(cGZMessage *m) = 0;
	virtual void m48(cGZMessage *m) = 0;
};
class cListenerPt147
{
public:
	virtual bool DoMessage(cMsgPtS *m);     // 0x009DAC8A
	cIWmMgr147 *mgr;                        // +4
};
class cListenerKey147
{
public:
	virtual bool DoMessage(cMsgKeyS *m);    // 0x009DAD22
	cIWmMgr147 *mgr;                        // +4
};

#pragma code_seg(".text$009DAC8A")
bool cListenerPt147::DoMessage(cMsgPtS *m)
{
	if (m->QueryInterface(0x1A0C615F, (void **)&m))
	{
		cGZMessage rec = { 0, 0, 0, 0 };
		cRZPoint p;
		rec.type = m->m24();
		rec.data1 = m->m28(&p)->x;
		rec.data2 = m->m28(&p)->y;
		rec.data3 = ((uint16_t)m->m30() << 16) | (uint16_t)m->m2c();
		mgr->m44(&rec);
		m->Release();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DAD22")
bool cListenerKey147::DoMessage(cMsgKeyS *m)
{
	if (m->QueryInterface(0x1A104742, (void **)&m))
	{
		cGZMessage rec = { 0, 0, 0, 0 };
		rec.type = m->m24();
		rec.data1 = m->m28();
		rec.data2 = m->m2c();
		rec.data3 = m->m30();
		mgr->m48(&rec);
		m->Release();
		return true;
	}
	return false;
}

class cObjRectS : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0;
	virtual const cRZRect *m28(cRZRect *tmp) = 0;
};
class cIWmX147 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0;
    virtual cObjRectS *m6c() = 0; };
class cMsgActS : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void s7() = 0; virtual void s8() = 0;
	virtual uint32_t m24() = 0;
};
class cListenerAct147
{
public:
	virtual bool DoMessage(cMsgActS *m);    // 0x009DABAA
	cIGZWinMgr *mgr;                        // +4
};

#pragma code_seg(".text$009DABAA")
bool cListenerAct147::DoMessage(cMsgActS *m)
{
	cGZMessage rec;
	cRZRect t1, t2;
	if (m->QueryInterface(0xDA1062FA, (void **)&m))
	{
		uint32_t t = m->m24();
		switch (t)
		{
		case 0:
		case 5:
		case 7:
			{
				cObjRectS *o = ((cIWmX147 *)mgr)->m6c();
				if (o)
				{
					cIGZWin *w = mgr->GetMainWindow();
					cRZRect t1, t2;
					const cRZRect *a = o->m28(&t1);
					const cRZRect *b = o->m28(&t2);
					w->SetArea(0, 0, b->right - b->left, a->bottom - a->top);
				}
			}
			break;
		case 4:
			mgr->Plot();
			break;
		case 3:
			mgr->GZSetCapture(0);
		case 2:
			{
				rec.type = 0x4348B111;
				rec.data1 = (t == 2);
				rec.data2 = 0;
				rec.data3 = 0;
				mgr->PostMessageToTarget(0, rec);
			}
			break;
		}
		m->Release();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D7B87")
cTabsP *cTabsP::DelDtorP(uint32_t flags)
{
	((cEntryListT *)&entries)->DtorT();
	cGZWin *g = this;
	g->cGZWin::~cGZWin();
	if (flags & 1)
		operator delete(this);
	return this;
}

#pragma code_seg(".text$009D7BD5")
void cQP::DtorBodyQ()
{
	((cAccListT *)&objs)->DtorT();
	((cEntryListT *)&texts)->DtorT();
	cGZWin *g = this;
	g->cGZWin::~cGZWin();
}

#pragma code_seg(".text$009D960B")
cIGZUnknown *CreateClass4B42DA5D()
{
	return static_cast<cIGZWin *>(new cGZWinScrollbar2);
}

#pragma code_seg()
