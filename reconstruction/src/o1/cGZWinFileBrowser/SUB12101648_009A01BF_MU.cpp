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
