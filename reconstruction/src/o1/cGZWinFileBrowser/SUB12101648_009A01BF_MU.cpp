// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include <vector>
#include "cRZAutoRefCount.h"

#include <string>
#include "cIGZString.h"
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
#include "cIGZCOM.h"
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

#include <string>
#include <algorithm>
#include "cFileListColumn.h"
#include "cBrowserStringM.h"
#include "cGZWinFileBrowser.h"
#pragma warning(disable: 4716)

// ---- cGZWinFileBrowser (name from the Mac build symbols; interface ID
// 0x3AA52E64 = cIGZWinFileBrowser): a file-chooser window. Like cGZWinBtn the
// interface is the FIRST base (cIGZWinFileBrowser at +0, cGZWin at +4, own
// members from +0xDC). cGZWin overrides are compiled with `this` at +4; the
// interface side is named after the Mac symbols where the code agrees with
// them (inferred), else numbered by vtable slot.

// (a cRZString seen from outside: vptr, then the std::string's start/finish)
struct cRZStringView_009A01BF
{
	void *vptr;
	const char *start;
	const char *finish;
};

// (the interface's selection record, filled by slot 90)
struct cGZFileBrowserSelection_009A01BF
{
	uint32_t a;
	uint32_t b;
	cIGZString *c;
	cIGZString *d;
	cIGZString *e;
};

void __cdecl RZSTLFree_009A01BF(void *p);   // 0x0090CF63
struct cPtrVec_009A01BF
{
	uint32_t *start, *finish, *end;
	cPtrVec_009A01BF() : start(0), finish(0), end(0) {}
	~cPtrVec_009A01BF() { if (start) RZSTLFree_009A01BF(start); }
};
struct cControls_009A01BF
{
	__forceinline cControls_009A01BF() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3_009A01BF
{
	__forceinline cGutters3_009A01BF() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cStr20_009A01BF { uint8_t d[0x14]; };
struct cVec148_009A01BF { cVec148_009A01BF() : a(0), b(0), c(0) {} cStr20_009A01BF *a, *b, *c; ~cVec148_009A01BF(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count_009A01BF() const { return b - a; } };
struct cDriveEntry_009A01BF;
struct cBrowserEntryC_009A01BF
{
	cBrowserEntryC_009A01BF();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};
struct cFSV2_009A01BF : std::vector<std::vector<uint32_t> >
{
	void Resize1_009A01BF(size_t n);   // 0x009A5A8A
};
struct cU32Vec_009A01BF { uint32_t *s, *f, *e; uint32_t *Erase(uint32_t *it); /* 0x008D3333 */ void PushBack_009A01BF(const uint32_t &x); /* 0x008FF785 (framework copy of vector<uint32_t>::push_back) */ };

// (the window manager's slot 9: posts a message by type; used by EndDialog_009A01BF)
class cIGZWinMgrPost_009A01BF : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void PostTyped_009A01BF(uint32_t type, cIGZWin *win, uint32_t data) = 0;   // slot 9
};

// (controls: AsIGZWin sits at slot 3 for most, at slot 5 for the list controls)
class cIGZCtlA_009A01BF : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZCtlB_009A01BF : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // slot 5
};
class cIGZCtlBtn_009A01BF : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual bool SetBuffer_009A01BF(cIGZBuffer *image) = 0;   // slot 17
};
class cIGZStringN_009A01BF : public cIGZUnknown
{
public:
	virtual void FromCharN_009A01BF(const char *text, uint32_t length) = 0;   // slot 3
};

template <int N> struct Idx_009A01BF {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009A01BF<N>) = 0; };
template <> struct Fill<0> {};
struct cIGZProbe46_009A01BF : Fill<0xb8 / 4> { virtual void m46_009A01BF() = 0; };
struct cIGZProbe30_009A01BF : Fill<0x78 / 4> { virtual uint32_t m30_009A01BF() = 0; };
struct cIGZProbe5Win_009A01BF : Fill<0x14 / 4> { virtual cIGZUnknown *m5_009A01BF() = 0; };
struct cIGZProbeA8_009A01BF : Fill<0xa8 / 4> { virtual void ma8_009A01BF(uint32_t *a, uint32_t *b) = 0; };
struct cIGZProbe27_009A01BF : Fill<0x6c / 4> { virtual void m27_009A01BF(cIGZString *s, uint32_t i) = 0; };
cIGZCOM *GZCOM();   // 0x0090DDF1
struct cIGZNameLookup_009A01BF : Fill<0x14 / 4> { virtual cIGZFont *FindFont_009A01BF(uint32_t id) = 0; virtual void m6_009A01BF() = 0; virtual void *Find(uint32_t id) = 0; };   // slots 5 and 7
struct cIGZSurfBlit_009A01BF : Fill<0x74 / 4> { virtual void BlitFrom_009A01BF(void *src, cRZRect *srcRect, cRZRect *dstRect, uint32_t z) = 0; };   // slot 29
cIGZNameLookup_009A01BF *GetNameTable_009A01BF();   // 0x00913C72

struct cIGZSurfFill_009A01BF : Fill<0x48 / 4> { virtual void FillRect2_009A01BF(uint32_t color, cRZRect *rect) = 0; };   // slot 18
struct cIGZSurfLine_009A01BF : Fill<0x70 / 4> { virtual void Line2_009A01BF(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color, uint32_t z) = 0; };   // slot 28

#pragma code_seg(".text$009A01BF")
bool cGZWinFileBrowser::SetFileListLayout2(uint32_t *order, uint32_t count)
{
	for (int i = 0; i < 6; ++i)
	{
		columns[i].visible = 0;
		columns[i].order = -1;
	}
	uint32_t n = 0;
	for (; n < count; ++n)
	{
		uint32_t c = order[n];
		if (c <= 5)
		{
			columns[c].visible = 1;
			columns[c].order = n;
		}
	}
	columnCount = n;
	bool result = true;
	if (n == 0)
		result = false;
	if (!columns[1].visible)
		result = false;
	bool valid = result;
	result = true;
	layoutDirty = true;
	if (!valid)
	{
		columns[0].order = 0;
		columns[0].visible = 1;
		columns[1].visible = 1;
		columns[1].order = 1;
		columnCount = 2;
		result = false;
	}
	InvalidateSelfAndParents();
	return result;
}
#pragma code_seg()
// submitted: e5-a; model claude-fable-5-2
