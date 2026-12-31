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

void __cdecl RZSTLFree_009A32AB(void *p);   // 0x0090CF63
struct cPtrVec_009A32AB
{
	uint32_t *start, *finish, *end;
	cPtrVec_009A32AB() : start(0), finish(0), end(0) {}
	~cPtrVec_009A32AB() { if (start) RZSTLFree_009A32AB(start); }
};
struct cControls_009A32AB
{
	__forceinline cControls_009A32AB() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3_009A32AB
{
	__forceinline cGutters3_009A32AB() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cStr20_009A32AB { uint8_t d[0x14]; };
struct cVec148_009A32AB { cVec148_009A32AB() : a(0), b(0), c(0) {} cStr20_009A32AB *a, *b, *c; ~cVec148_009A32AB(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count_009A32AB() const { return b - a; } };
struct cBrowserEntryC_009A32AB
{
	cBrowserEntryC_009A32AB();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};

#pragma code_seg()
struct cDriveEntryF_009A32AB
{
	cRZString name;
	uint32_t type;
	uint32_t icon;
	uint32_t extra;
};
struct cStdStrOps2_009A32AB
{
	void *Assign(const char *first, const char *last);   // 0x0044D3A0
	void PushBack(char c);   // 0x00417A70
};
struct cListNodeF_009A32AB
{
	cListNodeF_009A32AB *next, *prev;
	cDriveEntryF_009A32AB *data;
};
struct cF121L2_009A32AB
{
	cListNodeF_009A32AB *node;
	cListNodeF_009A32AB *begin() const { return node->next; }
	cListNodeF_009A32AB *end() const { return node; }
	bool empty() const { return node->next == node; }
	bool empty2_009A32AB() const { return begin() == end(); }
};
#pragma code_seg(".text$009A32AB")
void cGZWinFileBrowser::SelectFirstDrive()
{
	if (!reinterpret_cast<cF121L2_009A32AB *>(&list158)->empty())
	{
		cF121L2_009A32AB *l = reinterpret_cast<cF121L2_009A32AB *>(&list158);
		for (cListNodeF_009A32AB *n = l->begin(); n != l->end(); n = n->next)
		{
			cDriveEntryF_009A32AB *d = n->data;
			if (d->type == 0 && d->name.size() >= 2)
			{
				cStdStrOps2_009A32AB *s = reinterpret_cast<cStdStrOps2_009A32AB *>(reinterpret_cast<char *>(&string184) + 4);
				s->Assign(d->name.data(), d->name.data() + 2);
				s->PushBack(0x5C);
				return;
			}
		}
	}
	reinterpret_cast<cIGZString *>(&string184)->FromChar("c:\\");
}
#pragma code_seg()
