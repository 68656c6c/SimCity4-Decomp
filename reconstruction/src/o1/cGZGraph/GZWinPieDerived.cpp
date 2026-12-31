// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include <float.h>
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
#include "cElemB.h"
#include "cGZWinPie.h"
#include "cIGZPieCanvas.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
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

#pragma warning(disable: 4716)

// ---- cGZWinPie (provisional name): the family of windows behind the vtables
// 0xADE188 / 0xADE648 / 0xADEA90 / 0xADEEC0 / 0xADF2E8. cGZWin first, with the
// interface cIGZWinPie (iid 0x02CF2351) at +0xD8. The interface methods are numbered
// by vtable slot; members are named by their offset from the interface.

class cPieShape;
class cHtmlCell;
extern const float gFloatMin;   // 0x00A81054
extern const float gFloatUnset;   // 0x00B17C1C

#include <vector>
#pragma warning(disable: 4355)

// ---- the derived windows of the cGZWinPie family (names inferred). Each derives from
// cGZWinPie plus an abstract interface at +0x22C (its own QueryInterface/AddRef/Release,
// own methods, and some that mirror the virtuals of cGZWinPie).
struct cVec148 { cVec148() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVec148(); };   // 0x00419140
struct cVecS65EE { cVecS65EE() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVecS65EE(); };   // 0x009965EE

struct cElemA
{
	uint8_t b0, b1;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemA &operator=(const cElemA &o);   // 0x009B974E
};

struct cElemC
{
	uint8_t b0;
	int32_t i4;
	int32_t i8;
	cRZString s;   // +0xC
	uint8_t b20;
	cElemC();   // 0x009B74F0
	cElemC &operator=(const cElemC &o);   // 0x009B97C6
};

struct cElemD
{
	int32_t i0, i4;
	cRZString s;   // +8
	cElemD();   // 0x009B750D
	cElemD &operator=(const cElemD &o);   // 0x009B97FB
};

// ---- 0x00ADE648
class cPieIfaceC1
{
public:
	cPieIfaceC1() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3() = 0; virtual void C4() = 0; virtual void C5() = 0; virtual void C6() = 0;
	virtual void C7() = 0; virtual void C8() = 0; virtual void C9() = 0; virtual void C10() = 0;
	virtual void C11() = 0; virtual void C12() = 0; virtual void C13() = 0; virtual void C14() = 0;
	virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0; virtual void C18() = 0;
	virtual void C19() = 0; virtual void C20() = 0; virtual void C21() = 0; virtual void C22() = 0;
	virtual void C23() = 0; virtual void C24() = 0; virtual void C25() = 0; virtual void C26() = 0;
	virtual void C27() = 0; virtual void C28() = 0;
	virtual void Slot40() = 0;   // 29
	virtual void Refresh(cIGZPieCanvas *win) = 0;   // 30
	virtual void V157(cIGZPieCanvas *c) = 0;   // 31
	virtual void C32() = 0; virtual void C33() = 0;
	virtual float V164(int32_t i) = 0;   // 34
	virtual float V165(int32_t i) = 0;   // 35
	virtual void C36() = 0; virtual void C37() = 0;
	virtual cGZWin *Slot54() = 0;   // 38
	virtual cIGZWinPie *GetWinPie() = 0;   // 39
};

class cPieWinBar : public cGZWinPie, public cPieIfaceC1
{
public:
	cPieWinBar();
	virtual ~cPieWinBar();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V155(cIGZPieCanvas *c, int32_t a);
	virtual void V156(cIGZPieCanvas *c, int32_t a);
	virtual void V157(cIGZPieCanvas *c);
	virtual float V164(int32_t i);
	virtual float V165(int32_t i);
	virtual void Refresh(cIGZPieCanvas *win);
	virtual void Slot40();
	virtual cGZWin *Slot54();
	virtual void C3(); virtual void C4(); virtual void C5(); virtual void C6();
	virtual void C7(); virtual void C8(); virtual void C9(); virtual void C10();
	virtual void C11(); virtual void C12(); virtual void C13(); virtual void C14();
	virtual void C15(); virtual void C16(); virtual void C17(); virtual void C18();
	virtual void C19(); virtual void C20(); virtual void C21(); virtual void C22();
	virtual void C23(); virtual void C24(); virtual void C25(); virtual void C26();
	virtual void C27(); virtual void C28();
	virtual void C32(); virtual void C33();
	virtual void C36(); virtual void C37();
	virtual cIGZWinPie *GetWinPie() { return this; }
	int32_t mode;
	int32_t flag;
	std::vector<std::vector<float> > rows;   // +0x238
	std::vector<cElemB> elems;   // +0x244
	cVec148 v250;   // +0x250
	float f25c, f260, f264;
};

// ---- 0x00ADEA90
class cPieIfaceC2
{
public:
	cPieIfaceC2() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3() = 0; virtual void C4() = 0; virtual void C5() = 0; virtual void C6() = 0;
	virtual void C7() = 0; virtual void C8() = 0; virtual void C9() = 0; virtual void C10() = 0;
	virtual void C11() = 0; virtual void C12() = 0; virtual void C13() = 0; virtual void C14() = 0;
	virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0; virtual void C18() = 0;
	virtual void C19() = 0; virtual void C20() = 0; virtual void C21() = 0;
	virtual void V172(cRZRect *rect) = 0;   // 22
	virtual void V174(int32_t i, float *out) = 0;   // 23
	virtual void V175(int32_t i, float *out) = 0;   // 24
	virtual float V164(int32_t i) = 0;   // 25
	virtual float V165(int32_t i) = 0;   // 26
	virtual void Refresh(cIGZPieCanvas *win) = 0;   // 27
	virtual void V157(cIGZPieCanvas *c) = 0;   // 28
	virtual void V151() = 0;   // 29
	virtual void C30() = 0;
	virtual cGZWin *Slot54() = 0;   // 31
	virtual cIGZWinPie *GetWinPie() = 0;   // 32
};

class cPieWinB2 : public cGZWinPie, public cPieIfaceC2
{
public:
	cPieWinB2();
	virtual ~cPieWinB2();
	bool ShutdownB2();   // 0x009B625F (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151();
	virtual void V157(cIGZPieCanvas *c);
	virtual float V164(int32_t i);
	virtual float V165(int32_t i);
	virtual void V172(cRZRect *rect);
	virtual void V174(int32_t i, float *out);
	virtual void V175(int32_t i, float *out);
	virtual void Refresh(cIGZPieCanvas *win);
	virtual cGZWin *Slot54();
	virtual void C3(); virtual void C4(); virtual void C5(); virtual void C6();
	virtual void C7(); virtual void C8(); virtual void C9(); virtual void C10();
	virtual void C11(); virtual void C12(); virtual void C13(); virtual void C14();
	virtual void C15(); virtual void C16(); virtual void C17(); virtual void C18();
	virtual void C19(); virtual void C20(); virtual void C21();
	virtual void C30();
	virtual cIGZWinPie *GetWinPie();
	uint8_t flag230;
	cVecS65EE strs;   // +0x234
	std::vector<cElemC> elems;   // +0x240
	int32_t i24c;
	int32_t i250;
};

// ---- 0x00ADEEC0
class cPieIfaceC3
{
public:
	cPieIfaceC3() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Init() = 0;   // 3
	virtual bool Shutdown() = 0;   // 4
	virtual void C5() = 0; virtual void C6() = 0; virtual void C7() = 0; virtual void C8() = 0;
	virtual void C9() = 0; virtual void C10() = 0;
	virtual void Refresh(cIGZPieCanvas *win) = 0;   // 11
	virtual void V157(cIGZPieCanvas *c) = 0;   // 12
	virtual void SetRect08(const cRZRect *rect) = 0;   // 13
	virtual void C14() = 0; virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0;
	virtual void C18() = 0; virtual void C19() = 0; virtual void C20() = 0; virtual void C21() = 0;
	virtual void C22() = 0; virtual void C23() = 0; virtual void C24() = 0; virtual void C25() = 0;
	virtual void C26() = 0; virtual void C27() = 0; virtual void C28() = 0;
	virtual cGZWin *Slot54() = 0;   // 29
	virtual cIGZWinPie *GetWinPie() = 0;   // 30
};

class cPieWinC3 : public cGZWinPie, public cPieIfaceC3
{
public:
	cPieWinC3();
	virtual ~cPieWinC3();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151();
	virtual void V157(cIGZPieCanvas *c);
	virtual void SetRect08(const cRZRect *rect);
	virtual void Refresh(cIGZPieCanvas *win);
	virtual cGZWin *Slot54();
	virtual void C5(); virtual void C6(); virtual void C7(); virtual void C8();
	virtual void C9(); virtual void C10();
	virtual void C14(); virtual void C15(); virtual void C16(); virtual void C17();
	virtual void C18(); virtual void C19(); virtual void C20(); virtual void C21();
	virtual void C22(); virtual void C23(); virtual void C24(); virtual void C25();
	virtual void C26(); virtual void C27(); virtual void C28();
	virtual cIGZWinPie *GetWinPie();
	int32_t i230;
	bool b234;
	std::vector<int32_t> v238;
	int32_t i244;
	std::vector<cElemD> elems;   // +0x248
	float f254;
	int32_t i258;
	int32_t i25c;
	int32_t i260, i264;
	cRZRect r268;
	cRZRect z278;
	int32_t i288;
};

// ---- 0x00ADF2E8 (its thunks and the later slots live in game code at 0x0076B6xx)
class cPieIfaceC4
{
public:
	cPieIfaceC4() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3() = 0;
	virtual void C4() = 0;
	virtual void C5() = 0;
	virtual void C6() = 0;
	virtual void C7() = 0;
	virtual void C8() = 0;
	virtual void C9() = 0;
	virtual void C10() = 0;
	virtual void C11() = 0;
	virtual void C12() = 0;
	virtual void C13() = 0;
	virtual void C14() = 0;
	virtual void C15() = 0;
	virtual void C16() = 0;
	virtual void C17() = 0;
	virtual void C18() = 0;
	virtual void C19() = 0;
	virtual void C20() = 0;
	virtual void C21() = 0;
	virtual void C22() = 0;
	virtual void C23() = 0;
	virtual void C24() = 0;
	virtual float V164(int32_t i) = 0;   // 25
	virtual float V165(int32_t i) = 0;   // 26
	virtual void Refresh(cIGZPieCanvas *win) = 0;   // 27
	virtual void V157(cIGZPieCanvas *c) = 0;   // 28
	virtual void V151() = 0;   // 29
	virtual void C30() = 0; virtual void C31() = 0; virtual void C32() = 0;
	virtual cGZWin *Slot54() = 0;   // 33
	virtual cIGZWinPie *GetWinPie() = 0;   // 34
};

class cPieWinD4 : public cGZWinPie, public cPieIfaceC4
{
public:
	cPieWinD4();
	virtual ~cPieWinD4();
	bool ShutdownD4();   // 0x009B5E8B (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151();
	virtual void V155(cIGZPieCanvas *c, int32_t a);
	virtual void V156(cIGZPieCanvas *c, int32_t a);
	virtual void V157(cIGZPieCanvas *c);
	virtual float V164(int32_t i);
	virtual float V165(int32_t i);
	virtual void Refresh(cIGZPieCanvas *win);
	virtual bool Slot43(cIGZPieCanvas *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void C3();
	virtual void C4();
	virtual void C5();
	virtual void C6();
	virtual void C7();
	virtual void C8();
	virtual void C9();
	virtual void C10();
	virtual void C11();
	virtual void C12();
	virtual void C13();
	virtual void C14();
	virtual void C15();
	virtual void C16();
	virtual void C17();
	virtual void C18();
	virtual void C19();
	virtual void C20();
	virtual void C21();
	virtual void C22();
	virtual void C23();
	virtual void C24();
	virtual void C30(); virtual void C31(); virtual void C32();
	virtual cGZWin *Slot54() { return this; }
	virtual cIGZWinPie *GetWinPie() { return this; }
	int32_t mode;   // +0x230
	std::vector<std::vector<float> > rows;   // +0x234
	std::vector<cElemA> elems;   // +0x240
	cVec148 v24c;
	int32_t i258;
	int32_t i25c;
};

#pragma code_seg(".text$009B9DED")
cPieWinBar::cPieWinBar() : mode(0), flag(0)
{
	f25c = 1.0f;
	f260 = 1.0f;
	f264 = 0.75f;
	if (flag == 0)
	{
		flags75[0] = false;
		flags75[1] = true;
		flags79[0] = false;
		flags79[1] = true;
	}
	else
	{
		flags75[0] = true;
		flags75[1] = false;
		flags79[0] = true;
		flags79[1] = false;
	}
	flags7D[0] = true;
}

#pragma code_seg(".text$009B9F20")
cPieWinBar::~cPieWinBar()
{
	cGZWinPie::Shutdown();
}

#pragma code_seg(".text$009BA033")
cPieWinB2::cPieWinB2() : flag230(1), i24c(0), i250(0x80000000)
{
	flags7D[1] = true;
	flags7D[0] = true;
}

#pragma code_seg(".text$009BA112")
cPieWinB2::~cPieWinB2()
{
	ShutdownB2();
}

#pragma code_seg(".text$009BA216")
cPieWinC3::cPieWinC3() : i230(0), b234(true), i244(0), f254(0.0f), i258(0), i260(0), i264(0)
{
	i25c = 0x80000000;
	r268.Set(0x7fffffff, 0x7fffffff, 0x80000000, 0x80000000);
	z278.Set(0, 0, 0, 0);
	i288 = 0;
	b74 = false;
	flags7D[0] = false;
	flags7D[1] = false;
	for (int32_t i = 0; i < 2; i++)
	{
		flags75[i] = false;
		flags77[i] = false;
		flags79[i] = false;
		flags7B[i] = false;
	}
}

#pragma code_seg(".text$009BA349")
cPieWinC3::~cPieWinC3()
{
	Shutdown();
}

#pragma code_seg(".text$009BA988")
cPieWinD4::cPieWinD4() : mode(0), i258(0), i25c(0x80000000)
{
	if (mode == 0)
	{
		flags75[0] = false;
		flags75[1] = true;
		flags79[0] = false;
		flags79[1] = true;
	}
	else
	{
		flags75[0] = true;
		flags75[1] = false;
		flags79[0] = true;
		flags79[1] = false;
	}
}

#pragma code_seg(".text$009BAA36")
cPieWinD4::~cPieWinD4()
{
	ShutdownD4();
}
#pragma code_seg()
