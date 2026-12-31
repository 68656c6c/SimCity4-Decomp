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
struct cRZStringView_009A32AB
{
	void *vptr;
	const char *start;
	const char *finish;
};

// (the interface's selection record, filled by slot 90)
struct cGZFileBrowserSelection_009A32AB
{
	uint32_t a;
	uint32_t b;
	cIGZString *c;
	cIGZString *d;
	cIGZString *e;
};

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
struct cFSV2_009A32AB : std::vector<std::vector<uint32_t> >
{
	void Resize1_009A32AB(size_t n);   // 0x009A5A8A
};
struct cU32Vec_009A32AB { uint32_t *s, *f, *e; uint32_t *Erase(uint32_t *it); /* 0x008D3333 */ void PushBack(const uint32_t &x); /* 0x008FF785 (framework copy of vector<uint32_t>::push_back) */ };

// (the window manager's slot 9: posts a message by type; used by EndDialog_009A32AB)
class cIGZWinMgrPost_009A32AB : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void PostTyped_009A32AB(uint32_t type, cIGZWin *win, uint32_t data) = 0;   // slot 9
};

// (controls: AsIGZWin sits at slot 3 for most, at slot 5 for the list controls)
class cIGZCtlA_009A32AB : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZCtlB_009A32AB : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // slot 5
};
class cIGZCtlBtn_009A32AB : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual bool SetBuffer_009A32AB(cIGZBuffer *image) = 0;   // slot 17
};
class cIGZStringN_009A32AB : public cIGZUnknown
{
public:
	virtual void FromCharN_009A32AB(const char *text, uint32_t length) = 0;   // slot 3
};

template <int N> struct Idx_009A32AB {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009A32AB<N>) = 0; };
template <> struct Fill<0> {};
struct cIGZProbe46_009A32AB : Fill<0xb8 / 4> { virtual void m46_009A32AB() = 0; };
struct cIGZProbe30_009A32AB : Fill<0x78 / 4> { virtual uint32_t m30_009A32AB() = 0; };
struct cIGZProbe5Win_009A32AB : Fill<0x14 / 4> { virtual cIGZUnknown *m5_009A32AB() = 0; };
struct cIGZProbeA8_009A32AB : Fill<0xa8 / 4> { virtual void ma8_009A32AB(uint32_t *a, uint32_t *b) = 0; };
struct cIGZProbe27_009A32AB : Fill<0x6c / 4> { virtual void m27_009A32AB(cIGZString *s, uint32_t i) = 0; };
cIGZCOM *GZCOM();   // 0x0090DDF1
struct cIGZNameLookup_009A32AB : Fill<0x1c / 4> { virtual void *Find(uint32_t id) = 0; };   // slot 7
struct cIGZSurfBlit_009A32AB : Fill<0x74 / 4> { virtual void BlitFrom_009A32AB(void *src, cRZRect *srcRect, cRZRect *dstRect, uint32_t z) = 0; };   // slot 29
cIGZNameLookup_009A32AB *GetNameTable_009A32AB();   // 0x00913C72

struct cIGZSurfFill_009A32AB : Fill<0x48 / 4> { virtual void FillRect2_009A32AB(uint32_t color, cRZRect *rect) = 0; };   // slot 18
struct cIGZSurfLine_009A32AB : Fill<0x70 / 4> { virtual void Line2_009A32AB(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color, uint32_t z) = 0; };   // slot 28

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
// submitted: noratheexplora
