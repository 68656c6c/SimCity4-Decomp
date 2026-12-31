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
#include "cIGZPieCanvas.h"
#include "cIGZWinPie.h"
#include "cPieRect.h"
#include "cGZWinPie.h"
#include "cIGZFont.h"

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

class cPieShape_009B5FB1_009B7DE9;
class cHtmlCell_009B5FB1_009B7DE9;
extern const float gFloatMin_009B5FB1_009B7DE9;   // 0x00A81054
extern const float gFloatUnset_009B5FB1_009B7DE9;   // 0x00B17C1C

#include <vector>
#pragma warning(disable: 4355)

// ---- the derived windows of the cGZWinPie family (names inferred). Each derives from
// cGZWinPie plus an abstract interface at +0x22C (its own QueryInterface/AddRef/Release,
// own methods, and some that mirror the virtuals of cGZWinPie).
struct cVec148_009B5FB1_009B7DE9 { cVec148_009B5FB1_009B7DE9() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVec148_009B5FB1_009B7DE9(); };   // 0x00419140
struct cVecS65EE_009B5FB1_009B7DE9 { cVecS65EE_009B5FB1_009B7DE9() : a(0), b(0), c(0) {} uint32_t a, b, c; ~cVecS65EE_009B5FB1_009B7DE9(); };   // 0x009965EE

struct cElemA_009B5FB1_009B7DE9
{
	uint8_t b0, b1;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemA_009B5FB1_009B7DE9 &operator=(const cElemA_009B5FB1_009B7DE9 &o);   // 0x009B974E
};

struct cElemC_009B5FB1_009B7DE9
{
	uint8_t b0;
	int32_t i4;
	int32_t i8;
	cRZString s;   // +0xC
	uint8_t b20;
	cElemC_009B5FB1_009B7DE9();   // 0x009B74F0
	cElemC_009B5FB1_009B7DE9 &operator=(const cElemC_009B5FB1_009B7DE9 &o);   // 0x009B97C6
};

struct cElemD_009B5FB1_009B7DE9
{
	int32_t i0, i4;
	cRZString s;   // +8
	cElemD_009B5FB1_009B7DE9();   // 0x009B750D
	cElemD_009B5FB1_009B7DE9 &operator=(const cElemD_009B5FB1_009B7DE9 &o);   // 0x009B97FB
};

// ---- 0x00ADE648
class cPieIfaceC1_009B5FB1_009B7DE9
{
public:
	cPieIfaceC1_009B5FB1_009B7DE9() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B5FB1_009B7DE9() = 0; virtual void C4_009B5FB1_009B7DE9() = 0; virtual void C5_009B5FB1_009B7DE9() = 0; virtual void C6_009B5FB1_009B7DE9() = 0;
	virtual void C7_009B5FB1_009B7DE9() = 0; virtual void C8_009B5FB1_009B7DE9() = 0; virtual void C9_009B5FB1_009B7DE9() = 0; virtual void C10_009B5FB1_009B7DE9() = 0;
	virtual void C11_009B5FB1_009B7DE9() = 0; virtual void C12_009B5FB1_009B7DE9() = 0; virtual void C13_009B5FB1_009B7DE9() = 0; virtual void C14_009B5FB1_009B7DE9() = 0;
	virtual void C15_009B5FB1_009B7DE9() = 0; virtual void C16_009B5FB1_009B7DE9() = 0; virtual void C17_009B5FB1_009B7DE9() = 0; virtual void C18_009B5FB1_009B7DE9() = 0;
	virtual void C19_009B5FB1_009B7DE9() = 0; virtual void C20_009B5FB1_009B7DE9() = 0; virtual void C21_009B5FB1_009B7DE9() = 0; virtual void C22_009B5FB1_009B7DE9() = 0;
	virtual void C23_009B5FB1_009B7DE9() = 0; virtual int32_t C24_009B5FB1_009B7DE9(uint32_t a, uint32_t b) = 0; virtual void C25_009B5FB1_009B7DE9() = 0; virtual void C26_009B5FB1_009B7DE9() = 0;
	virtual void C27_009B5FB1_009B7DE9() = 0; virtual void C28_009B5FB1_009B7DE9() = 0;
	virtual void Slot40_009B5FB1_009B7DE9() = 0;   // 29
	virtual void Refresh_009B5FB1_009B7DE9(cIGZPieCanvas *win) = 0;   // 30
	virtual void V157_009B7DE9(cIGZPieCanvas *c) = 0;   // 31
	virtual void C32_009B5FB1_009B7DE9() = 0; virtual void C33_009B5FB1_009B7DE9() = 0;
	virtual float V164_009B5FB1_009B7DE9(int32_t i) = 0;   // 34
	virtual float V165_009B5FB1_009B7DE9(int32_t i) = 0;   // 35
	virtual void C36_009B5FB1_009B7DE9() = 0; virtual int32_t C37_009B5FB1_009B7DE9() = 0;
	virtual cGZWin *Slot54_009B5FB1_009B7DE9() = 0;   // 38
	virtual cIGZWinPie *GetWinPie_009B5FB1_009B7DE9() = 0;   // 39
};

class cPieWinBar_009B5FB1_009B7DE9 : public cGZWinPie, public cPieIfaceC1_009B5FB1_009B7DE9
{
public:
	cPieWinBar_009B5FB1_009B7DE9();
	virtual ~cPieWinBar_009B5FB1_009B7DE9();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V155(cIGZPieCanvas *c, int32_t a);
	virtual void V156(cIGZPieCanvas *c, int32_t a);
	virtual void V157_009B7DE9(cIGZPieCanvas *c);
	virtual float V164_009B5FB1_009B7DE9(int32_t i);
	virtual float V165_009B5FB1_009B7DE9(int32_t i);
	virtual void Refresh_009B5FB1_009B7DE9(cIGZPieCanvas *win);
	virtual void Slot40_009B5FB1_009B7DE9();
	virtual cGZWin *Slot54_009B5FB1_009B7DE9();
	virtual void C3_009B5FB1_009B7DE9(); virtual void C4_009B5FB1_009B7DE9(); virtual void C5_009B5FB1_009B7DE9(); virtual void C6_009B5FB1_009B7DE9();
	virtual void C7_009B5FB1_009B7DE9(); virtual void C8_009B5FB1_009B7DE9(); virtual void C9_009B5FB1_009B7DE9(); virtual void C10_009B5FB1_009B7DE9();
	virtual void C11_009B5FB1_009B7DE9(); virtual void C12_009B5FB1_009B7DE9(); virtual void C13_009B5FB1_009B7DE9(); virtual void C14_009B5FB1_009B7DE9();
	virtual void C15_009B5FB1_009B7DE9(); virtual void C16_009B5FB1_009B7DE9(); virtual void C17_009B5FB1_009B7DE9(); virtual void C18_009B5FB1_009B7DE9();
	virtual void C19_009B5FB1_009B7DE9(); virtual void C20_009B5FB1_009B7DE9(); virtual void C21_009B5FB1_009B7DE9(); virtual void C22_009B5FB1_009B7DE9();
	virtual void C23_009B5FB1_009B7DE9(); virtual int32_t C24_009B5FB1_009B7DE9(uint32_t a, uint32_t b); virtual void C25_009B5FB1_009B7DE9(); virtual void C26_009B5FB1_009B7DE9();
	virtual void C27_009B5FB1_009B7DE9(); virtual void C28_009B5FB1_009B7DE9();
	virtual void C32_009B5FB1_009B7DE9(); virtual void C33_009B5FB1_009B7DE9();
	virtual void C36_009B5FB1_009B7DE9(); virtual int32_t C37_009B5FB1_009B7DE9();
	virtual cIGZWinPie *GetWinPie_009B5FB1_009B7DE9() { return this; }
	int32_t mode;
	int32_t flag;
	std::vector<std::vector<float> > rows;   // +0x238
	std::vector<cElemB> elems;   // +0x244
	cVec148_009B5FB1_009B7DE9 v250;   // +0x250
	float f25c, f260, f264;
};

// ---- 0x00ADEA90
class cPieIfaceC2_009B5FB1_009B7DE9
{
public:
	cPieIfaceC2_009B5FB1_009B7DE9() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B5FB1_009B7DE9() = 0; virtual void C4_009B5FB1_009B7DE9() = 0; virtual void C5_009B5FB1_009B7DE9() = 0; virtual void C6_009B5FB1_009B7DE9() = 0;
	virtual void C7_009B5FB1_009B7DE9() = 0; virtual void C8_009B5FB1_009B7DE9() = 0; virtual void C9_009B5FB1_009B7DE9() = 0; virtual void C10_009B5FB1_009B7DE9() = 0;
	virtual void C11_009B5FB1_009B7DE9() = 0; virtual void C12_009B5FB1_009B7DE9() = 0; virtual void C13_009B5FB1_009B7DE9() = 0; virtual void C14_009B5FB1_009B7DE9() = 0;
	virtual void C15_009B5FB1_009B7DE9() = 0; virtual void C16_009B5FB1_009B7DE9() = 0; virtual void C17_009B5FB1_009B7DE9() = 0; virtual void C18_009B5FB1_009B7DE9() = 0;
	virtual void C19_009B5FB1_009B7DE9() = 0; virtual void C20_009B5FB1_009B7DE9() = 0; virtual void C21_009B5FB1_009B7DE9() = 0;
	virtual void V172_009B5FB1_009B7DE9(cRZRect *rect) = 0;   // 22
	virtual void V174_009B5FB1_009B7DE9(int32_t i, float *out) = 0;   // 23
	virtual void V175_009B5FB1_009B7DE9(int32_t i, float *out) = 0;   // 24
	virtual float V164_009B5FB1_009B7DE9(int32_t i) = 0;   // 25
	virtual float V165_009B5FB1_009B7DE9(int32_t i) = 0;   // 26
	virtual void Refresh_009B5FB1_009B7DE9(cIGZPieCanvas *win) = 0;   // 27
	virtual void V157_009B7DE9(cIGZPieCanvas *c) = 0;   // 28
	virtual void V151() = 0;   // 29
	virtual void C30_009B5FB1_009B7DE9(cIGZPieCanvas *c, int32_t *pt, int32_t row) = 0;
	virtual cGZWin *Slot54_009B5FB1_009B7DE9() = 0;   // 31
	virtual cIGZWinPie *GetWinPie_009B5FB1_009B7DE9() = 0;   // 32
};

class cPieWinB2_009B5FB1_009B7DE9 : public cGZWinPie, public cPieIfaceC2_009B5FB1_009B7DE9
{
public:
	cPieWinB2_009B5FB1_009B7DE9();
	virtual ~cPieWinB2_009B5FB1_009B7DE9();
	bool ShutdownB2_009B5FB1_009B7DE9();   // 0x009B625F (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151();
	virtual void V157_009B7DE9(cIGZPieCanvas *c);
	virtual float V164_009B5FB1_009B7DE9(int32_t i);
	virtual float V165_009B5FB1_009B7DE9(int32_t i);
	virtual void V172_009B5FB1_009B7DE9(cRZRect *rect);
	virtual void V174_009B5FB1_009B7DE9(int32_t i, float *out);
	virtual void V175_009B5FB1_009B7DE9(int32_t i, float *out);
	virtual void Refresh_009B5FB1_009B7DE9(cIGZPieCanvas *win);
	virtual cGZWin *Slot54_009B5FB1_009B7DE9();
	virtual void C3_009B5FB1_009B7DE9(); virtual void C4_009B5FB1_009B7DE9(); virtual void C5_009B5FB1_009B7DE9(); virtual void C6_009B5FB1_009B7DE9();
	virtual void C7_009B5FB1_009B7DE9(); virtual void C8_009B5FB1_009B7DE9(); virtual void C9_009B5FB1_009B7DE9(); virtual void C10_009B5FB1_009B7DE9();
	virtual void C11_009B5FB1_009B7DE9(); virtual void C12_009B5FB1_009B7DE9(); virtual void C13_009B5FB1_009B7DE9(); virtual void C14_009B5FB1_009B7DE9();
	virtual void C15_009B5FB1_009B7DE9(); virtual void C16_009B5FB1_009B7DE9(); virtual void C17_009B5FB1_009B7DE9(); virtual void C18_009B5FB1_009B7DE9();
	virtual void C19_009B5FB1_009B7DE9(); virtual void C20_009B5FB1_009B7DE9(); virtual void C21_009B5FB1_009B7DE9();
	virtual void C30_009B5FB1_009B7DE9(cIGZPieCanvas *c, int32_t *pt, int32_t row);
	virtual cIGZWinPie *GetWinPie_009B5FB1_009B7DE9();
	uint8_t flag230;
	cVecS65EE_009B5FB1_009B7DE9 strs;   // +0x234
	std::vector<cElemC_009B5FB1_009B7DE9> elems;   // +0x240
	int32_t i24c;
	int32_t i250;
};

// ---- 0x00ADEEC0
class cPieIfaceC3_009B5FB1_009B7DE9
{
public:
	cPieIfaceC3_009B5FB1_009B7DE9() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Init() = 0;   // 3
	virtual bool Shutdown() = 0;   // 4
	virtual void C5_009B5FB1_009B7DE9() = 0; virtual void C6_009B5FB1_009B7DE9() = 0; virtual void C7_009B5FB1_009B7DE9() = 0; virtual void C8_009B5FB1_009B7DE9() = 0;
	virtual void C9_009B5FB1_009B7DE9() = 0; virtual void C10_009B5FB1_009B7DE9() = 0;
	virtual void Refresh_009B5FB1_009B7DE9(cIGZPieCanvas *win) = 0;   // 11
	virtual void V157_009B7DE9(cIGZPieCanvas *c) = 0;   // 12
	virtual void SetRect08_009B5FB1_009B7DE9(const cRZRect *rect) = 0;   // 13
	virtual void C14_009B5FB1_009B7DE9() = 0; virtual void C15_009B5FB1_009B7DE9() = 0; virtual void C16_009B5FB1_009B7DE9() = 0; virtual void C17_009B5FB1_009B7DE9() = 0;
	virtual void C18_009B5FB1_009B7DE9() = 0; virtual void C19_009B5FB1_009B7DE9() = 0; virtual void C20_009B5FB1_009B7DE9() = 0; virtual void C21_009B5FB1_009B7DE9() = 0;
	virtual void C22_009B5FB1_009B7DE9() = 0; virtual void C23_009B5FB1_009B7DE9() = 0; virtual void C24_009B5FB1_009B7DE9() = 0; virtual void C25_009B5FB1_009B7DE9() = 0;
	virtual void C26_009B5FB1_009B7DE9() = 0; virtual void C27_009B5FB1_009B7DE9() = 0; virtual void C28_009B5FB1_009B7DE9() = 0;
	virtual cGZWin *Slot54_009B5FB1_009B7DE9() = 0;   // 29
	virtual cIGZWinPie *GetWinPie_009B5FB1_009B7DE9() = 0;   // 30
};

class cPieWinC3_009B5FB1_009B7DE9 : public cGZWinPie, public cPieIfaceC3_009B5FB1_009B7DE9
{
public:
	cPieWinC3_009B5FB1_009B7DE9();
	virtual ~cPieWinC3_009B5FB1_009B7DE9();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151();
	virtual void V157_009B7DE9(cIGZPieCanvas *c);
	virtual void SetRect08_009B5FB1_009B7DE9(const cRZRect *rect);
	virtual void Refresh_009B5FB1_009B7DE9(cIGZPieCanvas *win);
	virtual cGZWin *Slot54_009B5FB1_009B7DE9();
	virtual void C5_009B5FB1_009B7DE9(); virtual void C6_009B5FB1_009B7DE9(); virtual void C7_009B5FB1_009B7DE9(); virtual void C8_009B5FB1_009B7DE9();
	virtual void C9_009B5FB1_009B7DE9(); virtual void C10_009B5FB1_009B7DE9();
	virtual void C14_009B5FB1_009B7DE9(); virtual void C15_009B5FB1_009B7DE9(); virtual void C16_009B5FB1_009B7DE9(); virtual void C17_009B5FB1_009B7DE9();
	virtual void C18_009B5FB1_009B7DE9(); virtual void C19_009B5FB1_009B7DE9(); virtual void C20_009B5FB1_009B7DE9(); virtual void C21_009B5FB1_009B7DE9();
	virtual void C22_009B5FB1_009B7DE9(); virtual void C23_009B5FB1_009B7DE9(); virtual void C24_009B5FB1_009B7DE9(); virtual void C25_009B5FB1_009B7DE9();
	virtual void C26_009B5FB1_009B7DE9(); virtual void C27_009B5FB1_009B7DE9(); virtual void C28_009B5FB1_009B7DE9();
	virtual cIGZWinPie *GetWinPie_009B5FB1_009B7DE9();
	int32_t i230;
	bool b234;
	std::vector<int32_t> v238;
	int32_t i244;
	std::vector<cElemD_009B5FB1_009B7DE9> elems;   // +0x248
	float f254;
	int32_t i258;
	int32_t i25c;
	int32_t i260, i264;
	cRZRect r268;
	cRZRect z278;
	int32_t i288;
};

// ---- 0x00ADF2E8 (its thunks and the later slots live in game code at 0x0076B6xx)
class cPieIfaceC4_009B5FB1_009B7DE9
{
public:
	cPieIfaceC4_009B5FB1_009B7DE9() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3_009B5FB1_009B7DE9() = 0;
	virtual void C4_009B5FB1_009B7DE9(cIGZUnknown *o, int32_t v) = 0;
	virtual void C5_009B5FB1_009B7DE9() = 0;
	virtual void C6_009B5FB1_009B7DE9() = 0;
	virtual void C7_009B5FB1_009B7DE9() = 0;
	virtual void C8_009B5FB1_009B7DE9() = 0;
	virtual void C9_009B5FB1_009B7DE9() = 0;
	virtual void C10_009B5FB1_009B7DE9() = 0;
	virtual void C11_009B5FB1_009B7DE9() = 0;
	virtual void C12_009B5FB1_009B7DE9() = 0;
	virtual void C13_009B5FB1_009B7DE9() = 0;
	virtual void C14_009B5FB1_009B7DE9() = 0;
	virtual void C15_009B5FB1_009B7DE9() = 0;
	virtual void C16_009B5FB1_009B7DE9() = 0;
	virtual void C17_009B5FB1_009B7DE9() = 0;
	virtual void C18_009B5FB1_009B7DE9() = 0;
	virtual void C19_009B5FB1_009B7DE9() = 0;
	virtual void C20_009B5FB1_009B7DE9() = 0;
	virtual void C21_009B5FB1_009B7DE9() = 0;
	virtual void C22_009B5FB1_009B7DE9() = 0;
	virtual void C23_009B5FB1_009B7DE9() = 0;
	virtual void C24_009B5FB1_009B7DE9() = 0;
	virtual float V164_009B5FB1_009B7DE9(int32_t i) = 0;   // 25
	virtual float V165_009B5FB1_009B7DE9(int32_t i) = 0;   // 26
	virtual void Refresh_009B5FB1_009B7DE9(cIGZPieCanvas *win) = 0;   // 27
	virtual void V157_009B7DE9(cIGZPieCanvas *c) = 0;   // 28
	virtual void V151() = 0;   // 29
	virtual int32_t C30_009B5FB1_009B7DE9(int32_t i) = 0; virtual void C31_009B5FB1_009B7DE9(cIGZPieCanvas *c, int32_t *pts, int32_t i) = 0; virtual void C32_009B5FB1_009B7DE9(cIGZPieCanvas *c, int32_t *pts, int32_t i) = 0;
	virtual cGZWin *Slot54_009B5FB1_009B7DE9() = 0;   // 33
	virtual cIGZWinPie *GetWinPie_009B5FB1_009B7DE9() = 0;   // 34
};

class cPieWinD4_009B5FB1_009B7DE9 : public cGZWinPie, public cPieIfaceC4_009B5FB1_009B7DE9
{
public:
	cPieWinD4_009B5FB1_009B7DE9();
	virtual ~cPieWinD4_009B5FB1_009B7DE9();
	bool ShutdownD4_009B5FB1_009B7DE9();   // 0x009B5E8B (the same function as the Shutdown slot)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void V151();
	virtual void V155(cIGZPieCanvas *c, int32_t a);
	virtual void V156(cIGZPieCanvas *c, int32_t a);
	virtual void V157_009B7DE9(cIGZPieCanvas *c);
	virtual float V164_009B5FB1_009B7DE9(int32_t i);
	virtual float V165_009B5FB1_009B7DE9(int32_t i);
	virtual void Refresh_009B5FB1_009B7DE9(cIGZPieCanvas *win);
	virtual bool Slot43(cIGZPieCanvas *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void C3_009B5FB1_009B7DE9();
	virtual void C4_009B5FB1_009B7DE9(cIGZUnknown *o, int32_t v);
	virtual void C5_009B5FB1_009B7DE9();
	virtual void C6_009B5FB1_009B7DE9();
	virtual void C7_009B5FB1_009B7DE9();
	virtual void C8_009B5FB1_009B7DE9();
	virtual void C9_009B5FB1_009B7DE9();
	virtual void C10_009B5FB1_009B7DE9();
	virtual void C11_009B5FB1_009B7DE9();
	virtual void C12_009B5FB1_009B7DE9();
	virtual void C13_009B5FB1_009B7DE9();
	virtual void C14_009B5FB1_009B7DE9();
	virtual void C15_009B5FB1_009B7DE9();
	virtual void C16_009B5FB1_009B7DE9();
	virtual void C17_009B5FB1_009B7DE9();
	virtual void C18_009B5FB1_009B7DE9();
	virtual void C19_009B5FB1_009B7DE9();
	virtual void C20_009B5FB1_009B7DE9();
	virtual void C21_009B5FB1_009B7DE9();
	virtual void C22_009B5FB1_009B7DE9();
	virtual void C23_009B5FB1_009B7DE9();
	virtual void C24_009B5FB1_009B7DE9();
	virtual int32_t C30_009B5FB1_009B7DE9(int32_t i); virtual void C31_009B5FB1_009B7DE9(cIGZPieCanvas *c, int32_t *pts, int32_t i); virtual void C32_009B5FB1_009B7DE9(cIGZPieCanvas *c, int32_t *pts, int32_t i);
	virtual cGZWin *Slot54_009B5FB1_009B7DE9() { return this; }
	virtual cIGZWinPie *GetWinPie_009B5FB1_009B7DE9() { return this; }
	int32_t mode;   // +0x230
	std::vector<std::vector<float> > rows;   // +0x234
	std::vector<cElemA_009B5FB1_009B7DE9> elems;   // +0x240
	cVec148_009B5FB1_009B7DE9 v24c;
	class cIGZPieLegend_009B5FB1_009B7DE9 *legend;   // +0x258
	int32_t i25c;
};
extern void __cdecl RZSTLFree_009B5FB1_009B7DE9(void *p);   // 0x0090CF63

struct cPieFontKey_009B5FB1_009B7DE9
{
	cPieFontKey_009B5FB1_009B7DE9(const char *s);   // 0x00408480
	~cPieFontKey_009B5FB1_009B7DE9()
	{
		*(void **)this = (void *)0x00A80810;
		if (buf)
			RZSTLFree_009B5FB1_009B7DE9(buf);
	}
	void *vptr;
	void *buf;
	uint32_t w[3];
};

// (the font service: slot 11 loads a font by name)
class cIGZPieFontSvc_009B5FB1_009B7DE9 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual cIGZUnknown *Load(const cPieFontKey_009B5FB1_009B7DE9 &name, int32_t a, int32_t size, int32_t b, int32_t c) = 0;   // 11
};
cIGZPieFontSvc_009B5FB1_009B7DE9 *RZGetPieFontSvc_009B5FB1_009B7DE9();   // 0x00913D22

#pragma code_seg()

class cIGZPieLegend_009B5FB1_009B7DE9 : public cIGZUnknown
{
public:
	virtual void U03() = 0; virtual void U04() = 0; virtual void U05() = 0; virtual void U06() = 0;
	virtual void U07() = 0; virtual void U08() = 0; virtual void U09() = 0; virtual void U10() = 0;
	virtual void U11() = 0; virtual void U12() = 0; virtual void U13() = 0; virtual void U14() = 0;
	virtual void U15() = 0; virtual void U16() = 0; virtual void U17() = 0; virtual void U18() = 0;
	virtual void U19() = 0; virtual void U20() = 0; virtual void U21() = 0; virtual void U22() = 0;
	virtual void U23() = 0; virtual void U24() = 0; virtual void U25() = 0; virtual void U26() = 0;
	virtual void U27() = 0; virtual void U28() = 0; virtual void U29() = 0; virtual void U30() = 0;
	virtual void U31() = 0; virtual void U32() = 0; virtual void U33() = 0; virtual void U34() = 0;
	virtual void U35_009B5FB1_009B7DE9() = 0; virtual void U36_009B5FB1_009B7DE9() = 0; virtual void U37_009B5FB1_009B7DE9() = 0; virtual void U38_009B5FB1_009B7DE9() = 0;
	virtual void U39_009B5FB1_009B7DE9() = 0; virtual void U40_009B5FB1_009B7DE9() = 0; virtual void U41_009B5FB1_009B7DE9() = 0; virtual void U42_009B5FB1_009B7DE9() = 0;
	virtual void U43_009B5FB1_009B7DE9() = 0; virtual void U44_009B5FB1_009B7DE9() = 0; virtual void U45_009B5FB1_009B7DE9() = 0; virtual void U46_009B5FB1_009B7DE9() = 0;
	virtual void U47_009B5FB1_009B7DE9() = 0; virtual void U48_009B5FB1_009B7DE9() = 0; virtual void U49_009B5FB1_009B7DE9() = 0; virtual void U50_009B5FB1_009B7DE9() = 0;
	virtual void U51_009B5FB1_009B7DE9() = 0; virtual void U52_009B5FB1_009B7DE9() = 0; virtual void U53_009B5FB1_009B7DE9() = 0; virtual void U54_009B5FB1_009B7DE9() = 0;
	virtual bool BeginDraw_009B7DE9(cIGZPieCanvas *c) = 0;   // 55
	virtual void EndDraw_009B7DE9(cIGZPieCanvas *c) = 0;     // 56
};


// (the axis-label font: GetStringWidth and DrawTextParagraph as in cIGZFont)

// (a cRZString local: out-of-line ctor, inline dtor)
struct cGraphLabel_009B7DE9_009B7DE9
{
	cGraphLabel_009B7DE9_009B7DE9();   // 0x00578390
	~cGraphLabel_009B7DE9_009B7DE9()
	{
		*(void **)this = (void *)0x00A80810;
		if (begin)
			RZSTLFree_009B5FB1_009B7DE9(begin);
	}
	cIGZString &Sprintf(const char *fmt, ...);   // 0x0090F574
	uint32_t Size() const { return end - begin; }
	void *vptr;
	char *begin;
	char *end;
	uint32_t w[2];
};

#pragma code_seg(".text$009B7DE9")
void cGZWinPie::V156(cIGZPieCanvas *c, int32_t a)
{
	cGraphLabel_009B7DE9_009B7DE9 label;
	char fmt[5] = "%._f";
	uint32_t background = 0x8000000;
	cRZRect rc;
	float v;
	if ((a & 1) && flags7D[0] && obj12C[0])
	{
		int32_t h = ((cIGZFont *)obj12C[0])->CharHeight(0, 0);
		rc.top = iA8[0] + rect08.bottom + 2;
		rc.bottom = rc.top + h + 2;
		for (v = f84[0]; f94[0] * 0.25f + f8C[0] >= v; v += f94[0])
		{
			fmt[2] = bA4[0] + '0';
			label.Sprintf(fmt, (double)v);
			int32_t w = ((cIGZFont *)obj12C[0])->GetStringWidth(label.begin, label.Size());
			int32_t x = V160(0, v, 0);
			if (mBC == 0)
			{
				rc.left = x;
				rc.right = x + w + 2;
			}
			else if (mBC == 1)
			{
				int32_t half = w / 2;
				rc.left = x - half - 1;
				rc.right = half + x + 1;
			}
			else
			{
				rc.left = x - w - 2;
				rc.right = x;
			}
			if (i134[0] == (int32_t)0x80000000)
				((cIGZFont *)obj12C[0])->DrawTextParagraph(c, rc, label.begin, label.Size(), mBC, background, background, 0, 0);
			else
				((cIGZFont *)obj12C[0])->DrawTextParagraph(c, rc, label.begin, label.Size(), mBC, i134[0], background, 0, 0);
		}
	}
	if ((a & 2) && flags7D[1] && obj12C[1])
	{
		int32_t h = ((cIGZFont *)obj12C[1])->CharHeight(0, 0);
		rc.right = rect08.left - iA8[1] - 2;
		for (v = f84[1]; f94[1] * 0.01f + f8C[1] >= v; v += f94[1])
		{
			fmt[2] = bA4[1] + '0';
			label.Sprintf(fmt, (double)v);
			int32_t w = ((cIGZFont *)obj12C[1])->GetStringWidth(label.begin, label.Size());
			rc.left = rc.right - w;
			int32_t y = V160(1, v, 0);
			rc.top = y - h / 2;
			rc.bottom = h / 2 + y + 2;
			if (i134[1] == (int32_t)0x80000000)
				((cIGZFont *)obj12C[1])->DrawTextParagraph(c, rc, label.begin, label.Size(), mC0, background, background, 0, 0);
			else
				((cIGZFont *)obj12C[1])->DrawTextParagraph(c, rc, label.begin, label.Size(), mC0, i134[1], background, 0, 0);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
