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
struct cRZStringView_009A1163
{
	void *vptr;
	const char *start;
	const char *finish;
};

// (the interface's selection record, filled by slot 90)
struct cGZFileBrowserSelection_009A1163
{
	uint32_t a;
	uint32_t b;
	cIGZString *c;
	cIGZString *d;
	cIGZString *e;
};

void __cdecl RZSTLFree_009A1163(void *p);   // 0x0090CF63
struct cPtrVec_009A1163
{
	uint32_t *start, *finish, *end;
	cPtrVec_009A1163() : start(0), finish(0), end(0) {}
	~cPtrVec_009A1163() { if (start) RZSTLFree_009A1163(start); }
};
struct cControls_009A1163
{
	__forceinline cControls_009A1163() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3_009A1163
{
	__forceinline cGutters3_009A1163() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cStr20_009A1163 { uint8_t d[0x14]; };
struct cVec148_009A1163 { cVec148_009A1163() : a(0), b(0), c(0) {} cStr20_009A1163 *a, *b, *c; ~cVec148_009A1163(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count_009A1163() const { return b - a; } };
struct cDriveEntry_009A1163;
struct cBrowserEntryC_009A1163
{
	cBrowserEntryC_009A1163();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};
struct cFSV2_009A1163 : std::vector<std::vector<uint32_t> >
{
	void Resize1_009A1163(size_t n);   // 0x009A5A8A
};
struct cU32Vec_009A1163 { uint32_t *s, *f, *e; uint32_t *Erase(uint32_t *it); /* 0x008D3333 */ void PushBack_009A1163(const uint32_t &x); /* 0x008FF785 (framework copy of vector<uint32_t>::push_back) */ };

// (the window manager's slot 9: posts a message by type; used by EndDialog_009A1163)
class cIGZWinMgrPost_009A1163 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void PostTyped_009A1163(uint32_t type, cIGZWin *win, uint32_t data) = 0;   // slot 9
};

// (controls: AsIGZWin sits at slot 3 for most, at slot 5 for the list controls)
class cIGZCtlA_009A1163 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZCtlB_009A1163 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // slot 5
};
class cIGZCtlBtn_009A1163 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual bool SetBuffer_009A1163(cIGZBuffer *image) = 0;   // slot 17
};
class cIGZStringN_009A1163 : public cIGZUnknown
{
public:
	virtual void FromCharN_009A1163(const char *text, uint32_t length) = 0;   // slot 3
};

template <int N> struct Idx_009A1163 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009A1163<N>) = 0; };
template <> struct Fill<0> {};
struct cIGZProbe46_009A1163 : Fill<0xb8 / 4> { virtual void m46_009A1163() = 0; };
struct cIGZProbe30_009A1163 : Fill<0x78 / 4> { virtual uint32_t m30_009A1163() = 0; };
struct cIGZProbe5Win_009A1163 : Fill<0x14 / 4> { virtual cIGZUnknown *m5_009A1163() = 0; };
struct cIGZProbeA8_009A1163 : Fill<0xa8 / 4> { virtual void ma8_009A1163(uint32_t *a, uint32_t *b) = 0; };
struct cIGZProbe27_009A1163 : Fill<0x6c / 4> { virtual void m27_009A1163(cIGZString *s, uint32_t i) = 0; };
cIGZCOM *GZCOM();   // 0x0090DDF1
struct cIGZNameLookup_009A1163 : Fill<0x14 / 4> { virtual cIGZFont *FindFont_009A1163(uint32_t id) = 0; virtual void m6_009A1163() = 0; virtual void *Find(uint32_t id) = 0; };   // slots 5 and 7
struct cIGZSurfBlit_009A1163 : Fill<0x74 / 4> { virtual void BlitFrom_009A1163(void *src, cRZRect *srcRect, cRZRect *dstRect, uint32_t z) = 0; };   // slot 29
cIGZNameLookup_009A1163 *GetNameTable_009A1163();   // 0x00913C72

struct cIGZSurfFill_009A1163 : Fill<0x48 / 4> { virtual void FillRect2(uint32_t color, cRZRect *rect) = 0; };   // slot 18
struct cIGZSurfLine_009A1163 : Fill<0x70 / 4> { virtual void Line2_009A1163(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color, uint32_t z) = 0; };   // slot 28

struct cIGZSurfFill19_009A1163 : Fill<0x4c / 4> { virtual void FillRect4_009A1163(uint32_t color, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t z) = 0; };   // slot 19
#define SURF (*reinterpret_cast<cIGZBuffer **>(out))
#define LN_009A1163(a, b, c, d, col) reinterpret_cast<cIGZSurfLine_009A1163 *>(SURF)->Line2_009A1163(a, b, c, d, col, 1)
#define FR_009A1163(col, a, b, c, d) reinterpret_cast<cIGZSurfFill19_009A1163 *>(SURF)->FillRect4_009A1163(col, a, b, c, d, 0)
#pragma code_seg(".text$009A1163")
bool cGZWinFileBrowser::CreateDefaultImage(uint32_t index, cIGZUnknown **out)
{
    bool result = false;
    if (!GZCOM()->GetClassObject(0xC470D325, 0x20732180, (void **)out))
    {
        cIGZGraphicSystem *gs = RZGetGraphicSystem();
        if (gs)
        {
            gs->CreateBuffer(reinterpret_cast<cIGZBuffer **>(out));
        }
    }
    if (SURF)
    {
        if (SURF->Init(0x54, 0x16, cGZBufferColorType(3)))
        {
            uint32_t gray = MakeFillColor(0x7D, 0x7D, 0x7D);
            uint32_t light = MakeFillColor(0xAA, 0xAA, 0xAA);
            uint32_t key = MakeFillColor(0xFF, 0, 0xFF);
            uint32_t white = MakeFillColor(0xFF, 0xFF, 0xFF);
            uint32_t dark = MakeFillColor(0x64, 0x64, 0x64);
            cRZRect r(0, 0, 0x54, 0x16);
            if (SURF->Lock(0x8001))
            {
                reinterpret_cast<cIGZSurfFill_009A1163 *>(SURF)->FillRect2(key, &r);
                SURF->Unlock(0x8001);
            }
            SURF->SetTransparency(key);
            if (SURF->Lock(0x8004))
            {
                LN_009A1163(0x3F, 0, 0x3F, 0x14, white);
                LN_009A1163(0x40, 0, 0x52, 0, white);
                LN_009A1163(0x3F, 0x15, 0x53, 0x15, dark);
                LN_009A1163(0x53, 0, 0x53, 0x14, dark);
                SURF->Unlock(0x8004);
            }
            switch (index)
            {
                case 2:
                {
                    if (SURF->Lock(0x8001))
                    {
                        FR_009A1163(light, 4, 7, 0x11, 0x10);
                        SURF->Unlock(0x8001);
                    }
                    if (SURF->Lock(0x8004))
                    {
                        LN_009A1163(3, 6, 0x10, 6, gray);
                        LN_009A1163(3, 6, 3, 0x10, gray);
                        LN_009A1163(3, 0x10, 0x11, 0x10, gray);
                        LN_009A1163(0x11, 7, 0x11, 0x10, gray);
                        LN_009A1163(8, 8, 8, 0xD, gray);
                        LN_009A1163(9, 0xD, 0xD, 0xD, gray);
                        LN_009A1163(7, 9, 9, 9, gray);
                        LN_009A1163(6, 0xA, 0xA, 0xA, gray);
                        LN_009A1163(5, 5, 9, 5, light);
                        LN_009A1163(4, 5, 4, 6, gray);
                        LN_009A1163(0xA, 5, 0xA, 6, gray);
                        LN_009A1163(5, 4, 9, 4, gray);
                        SURF->Unlock(0x8004);
                    }
                    uint32_t black = MakeFillColor(0, 0, 0);
                    uint32_t yellow = MakeFillColor(0xFF, 0xF8, 0x90);
                    int32_t x = 4;
                    for (int n = 4; n; --n)
                    {
                        x += 0x15;
                        if (SURF->Lock(0x8001))
                        {
                            FR_009A1163(yellow, x, 7, x + 0xD, 0x10);
                            SURF->Unlock(0x8001);
                        }
                        if (SURF->Lock(0x8004))
                        {
                            LN_009A1163(x - 1, 6, x + 0xC, 6, black);
                            LN_009A1163(x - 1, 6, x - 1, 0x10, black);
                            LN_009A1163(x - 1, 0x10, x + 0xD, 0x10, black);
                            LN_009A1163(x + 0xD, 7, x + 0xD, 0x10, black);
                            LN_009A1163(x + 4, 8, x + 4, 0xD, black);
                            LN_009A1163(x + 5, 0xD, x + 9, 0xD, black);
                            LN_009A1163(x + 3, 9, x + 5, 9, black);
                            LN_009A1163(x + 2, 0xA, x + 6, 0xA, black);
                            LN_009A1163(x + 1, 5, x + 5, 5, yellow);
                            LN_009A1163(x, 5, x, 6, black);
                            LN_009A1163(x + 6, 5, x + 6, 6, black);
                            LN_009A1163(x + 1, 4, x + 5, 4, black);
                            SURF->Unlock(0x8004);
                        }
                    }
                }
                break;
                case 3:
                {
                    if (SURF->Lock(0x8001))
                    {
                        FR_009A1163(light, 4, 9, 0xE, 0x10);
                        SURF->Unlock(0x8001);
                    }
                    if (SURF->Lock(0x8004))
                    {
                        LN_009A1163(3, 8, 0xD, 8, gray);
                        LN_009A1163(3, 9, 3, 0x10, gray);
                        LN_009A1163(4, 0x10, 0xE, 0x10, gray);
                        LN_009A1163(0xE, 9, 0xE, 0xF, gray);
                        LN_009A1163(5, 7, 8, 7, light);
                        LN_009A1163(4, 7, 4, 8, gray);
                        LN_009A1163(5, 6, 8, 6, gray);
                        LN_009A1163(9, 7, 9, 8, gray);
                        LN_009A1163(0xD, 7, 0xB, 5, gray);
                        LN_009A1163(0xE, 6, 0xE, 6, gray);
                        LN_009A1163(0xE, 4, 0xE, 4, gray);
                        LN_009A1163(0xE, 2, 0xE, 2, gray);
                        LN_009A1163(0xF, 7, 0x11, 5, gray);
                        LN_009A1163(0x10, 8, 0x10, 8, gray);
                        LN_009A1163(0x12, 8, 0x12, 8, gray);
                        LN_009A1163(0xF, 9, 0x11, 0xB, gray);
                        SURF->Unlock(0x8004);
                    }
                    uint32_t black = MakeFillColor(0, 0, 0);
                    uint32_t yellow = MakeFillColor(0xFF, 0xF8, 0x90);
                    int32_t x = 3;
                    for (int n = 4; n; n--)
                    {
                        x += 0x15;
                        if (SURF->Lock(0x8001))
                        {
                            FR_009A1163(yellow, x + 1, 9, x + 0xB, 0x10);
                            SURF->Unlock(0x8001);
                        }
                        if (SURF->Lock(0x8004))
                        {
                            LN_009A1163(x, 8, x + 0xA, 8, black);
                            LN_009A1163(x, 9, x, 0x10, black);
                            LN_009A1163(x + 1, 0x10, x + 0xB, 0x10, black);
                            LN_009A1163(x + 0xB, 9, x + 0xB, 0xF, black);
                            LN_009A1163(x + 2, 7, x + 5, 7, yellow);
                            LN_009A1163(x + 1, 7, x + 1, 8, black);
                            LN_009A1163(x + 2, 6, x + 5, 6, black);
                            LN_009A1163(x + 6, 7, x + 6, 8, black);
                            LN_009A1163(x + 0xA, 7, x + 8, 5, black);
                            LN_009A1163(x + 0xB, 6, x + 0xB, 6, black);
                            LN_009A1163(x + 0xB, 4, x + 0xB, 4, black);
                            LN_009A1163(x + 0xB, 2, x + 0xB, 2, black);
                            LN_009A1163(x + 0xC, 7, x + 0xE, 5, black);
                            LN_009A1163(x + 0xD, 8, x + 0xD, 8, black);
                            LN_009A1163(x + 0xF, 8, x + 0xF, 8, black);
                            LN_009A1163(x + 0xC, 9, x + 0xE, 0xB, black);
                            SURF->Unlock(0x8004);
                        }
                    }
                }
                break;
            }
            result = true;
        }
        else
        {
            SURF->Release();
            SURF = 0;
        }
    }
    return result;
}
#pragma code_seg()

// submitted: ploppable-llama; model claude-opus-5-5
