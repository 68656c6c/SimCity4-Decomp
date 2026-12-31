// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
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
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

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
struct cRZStringView_009A0A17
{
	void *vptr;
	const char *start;
	const char *finish;
};

void __cdecl RZSTLFree_009A0A17(void *p);   // 0x0090CF63
struct cPtrVec_009A0A17
{
	uint32_t *start, *finish, *end;
	cPtrVec_009A0A17() : start(0), finish(0), end(0) {}
	~cPtrVec_009A0A17() { if (start) RZSTLFree_009A0A17(start); }
};
struct cControls_009A0A17
{
	__forceinline cControls_009A0A17() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3_009A0A17
{
	__forceinline cGutters3_009A0A17() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cStr20_009A0A17 { uint8_t d[0x14]; };
struct cVec148_009A0A17 { cVec148_009A0A17() : a(0), b(0), c(0) {} cStr20_009A0A17 *a, *b, *c; ~cVec148_009A0A17(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count_009A0A17() const { return b - a; } };
struct cBrowserEntryC_009A0A17
{
	cBrowserEntryC_009A0A17();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};

template <int N> struct Idx_009A0A17 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009A0A17<N>) = 0; };
template <> struct Fill<0> {};
#pragma code_seg(".text$009A0A17")
bool cGZWinFileBrowser::GZPaint()
{
	if (bgOpaque)
	{
		cRZRect area = rect24;
		if (bgImage)
			member6C->BltTiled(bgImage, *bgImage->GetBufferArea(), area, 0, 0);
		else
		{
			member6C->SetColor(bgColor);
			cRZRect fill(area.left, area.top, area.right, area.bottom);
			member6C->Fill(fill);
		}
	}
	if (layoutDirty)
	{
		Slot92();
		Slot95();
		layoutDirty = false;
	}
	return true;
}
#pragma code_seg()
