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

// (the value slots used here; each type has GetVal(), GetVal(&) and SetVal)
class cIGZVariant : public cIGZUnknown
{
public:
	virtual void Slot03() = 0; virtual void Slot04() = 0; virtual void Slot05() = 0;
	virtual void Slot06() = 0; virtual void Slot07() = 0; virtual void Slot08() = 0;
	virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
	virtual void Slot12() = 0; virtual void Slot13() = 0;
	virtual void SetValUint8(uint8_t value) = 0;     // slot 14
	virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
	virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
	virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
	virtual void Slot24() = 0; virtual void Slot25() = 0;
	virtual void SetValUint32(uint32_t value) = 0;   // slot 26
	virtual void Slot27() = 0; virtual void Slot28() = 0;
	virtual void SetValSint32(int32_t value) = 0;    // slot 29
};

class cRZVariant : public cIGZVariant
{
public:
	cRZVariant();   // 0x009166D4
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
	virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
	virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
	virtual void Slot12(); virtual void Slot13();
	virtual void SetValUint8(uint8_t value);
	virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
	virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
	virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
	virtual void Slot24(); virtual void Slot25();
	virtual void SetValUint32(uint32_t value);
	virtual void Slot27(); virtual void Slot28();
	virtual void SetValSint32(int32_t value);
private:
	uint8_t data[0x14 - 4];
};

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};

// (cRZSysServPtr, under a name of its own as elsewhere: these calls go to the
// game-code copies of its constructors and of its destructor, 0x004495C0)
template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame();
	~cRZSysServPtrGame();
	operator T*() const { return srv; }
protected:
	T *srv;
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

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
class cIGZSvc673960T : public Fill<0x24 / 4> { public: virtual cISelT *m24(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e) = 0; };
class cIGZNameLookupT : public Fill<0x14 / 4>
{
public:
	virtual cIGZSizedT *m14(unsigned id) = 0;
	virtual void m18() = 0;
	virtual cIGZSizedT *m1c(unsigned id) = 0;
};

cIGZNameLookupT *GetNameTable();   // 0x00913C72

struct cTabEntryP
{
	cRZString text;     // +0
	int32_t a14;
	int32_t a18;
	int32_t a1C;
	int32_t a20;
	int32_t id;         // +0x24
};

struct cEntryListT { void PushBackT(const cTabEntryP &e); void DtorT(); };   // 0x9D7712 is the list dtor
struct cAccListT { void DtorT(); };   // 0x96EDBC (list<cAccelItem*> base dtor)   // list<entry>::push_back, 0x009D7BFF (shared with other lists)
class cTabsP;
class cTabsW : public cGZWin
{
public:
	bool InitP();                          // 0x009D6E93
	bool PlotP();                          // 0x009D72DD
	bool MouseDownP(int32_t x, int32_t y, uint32_t flags);   // 0x009D6F24
	cIGZSizedT *objImg;                    // +0xD8
	uint32_t halfW;                        // +0xDC
	uint32_t height;                       // +0xE0
	std::list<cTabEntryP> entries;         // +0xE4
	uint32_t gap;                          // +0xE8
	cISelT *objSel;                   // +0xEC
	int32_t selIndex;                      // +0xF0
	int32_t tabCount;                      // +0xF4
};

class cTabsP : public cIGZUnknown, public cTabsW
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

// ---- f147: the second window of the family (cTabsB in GZWinTabs.cpp; ctor 0x9D77CA)
class cIQ10 : public Fill<0x28 / 4> { public: virtual void m28(cIGZSizedT *obj) = 0; };
class cIQ12 : public Fill<0x30 / 4> { public: virtual void m30() = 0; };
class cIChildQ : public Fill<7>
{
public:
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
struct cPtrListT { void RemoveT(cChildQ *const &p); void PushFrontT(cChildQ *const &p); };   // 0x92F4D7, 0x9D74D9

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

class cQP : public cIGZUnknown, public cQW
{
public:
	bool CallFirst9(uint32_t a);           // 0x009D725D
	bool RemoveBy30(uint32_t a);           // 0x009D75BB
	bool RemoveBy2C(uint32_t a);           // 0x009D762C
	bool AddText(cIGZString *text, int32_t id);   // 0x009D7D14
	void DtorBodyQ();                      // 0x009D7BD5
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
