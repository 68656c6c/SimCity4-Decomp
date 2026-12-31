// The window canvas cGZCanvasW32_0098C6F0 (vtables 0x00ADAD88 primary cIGZCanvas, 0x00ADAD6C cIGZCanvasW32,
// 0x00ADAD5C cIGZCanvasMessaging, 0x00ADAD4C cIGZMessageTarget, 0x00ADAD3C cIGZMessageTarget2,
// 0x00ADAD08 cRZSystemService, 0x00ADACF0 its cRZUnknown). Names from the Mac build / gzcom-dll.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <list>
#include <algorithm>
#include <vector>
#include "cRZRect.h"
#include "cRZString.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cIGZCanvasMessaging.h"
#include "cIGZCanvasW32.h"
#include "cFixedSizeAllocator.h"
#include "cRZSystemService.h"
#include "cIGZCanvas.h"
#include "cIGZCanvasMessage.h"
#include "cIGZKeyMessage.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZMouseMessage.h"

// Basic GZCOM types. Interface layouts follow the public gzcom-dll headers.

// cRZUnknown: the framework's reference-counted cIGZUnknown implementation
// (vtable 0x00ACE638). Constructor and destructor are out of line.

// Smart pointer that releases a GZCOM interface when it goes out of scope.

template <int N> struct F118Idx_0098C6F0 {};
template <int N> struct F118Fill_0098C6F0 : F118Fill_0098C6F0<N - 1> { virtual void f(F118Idx_0098C6F0<N>) = 0; };
template <> struct F118Fill_0098C6F0<0> {};

// ---- the message classes of dec MessagePool989960 (declared only) ----

class cCanvasMessage_0098C6F0 : public cIGZCanvasMessage
{
public:
	cCanvasMessage_0098C6F0();   // 0x00989CC0
	virtual ~cCanvasMessage_0098C6F0() {}
	void *operator new(size_t) { return sAllocator.Allocate(); }
	void operator delete(void *p) {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);
	virtual bool operator==(cIGZMessage2 const &other) const;
	virtual bool operator<(cIGZMessage2 const &other) const;
	virtual void Initialize(int32_t event);
	virtual int32_t EventType() const;
	static cFixedSizeAllocator sAllocator;   // 0x00B17AAC
protected:
	uint32_t refCount, type;
	int32_t event;
};
class cMouseMessage_0098C6F0 : public cIGZMouseMessage
{
public:
	cMouseMessage_0098C6F0();   // 0x00989B60
	virtual ~cMouseMessage_0098C6F0() {}
	void *operator new(size_t) { return sAllocator.Allocate(); }
	void operator delete(void *p) {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);
	virtual bool operator==(cIGZMessage2 const &other) const;
	virtual bool operator<(cIGZMessage2 const &other) const;
	virtual void Initialize(int32_t event, cRZPoint const &position, uint32_t keyFlags, int32_t wheelDelta);
	virtual int32_t EventType() const;
	virtual cRZPoint Position() const;
	virtual int32_t WheelDelta() const;
	virtual uint32_t KeyFlags() const;
	static cFixedSizeAllocator sAllocator;   // 0x00B17ABC
protected:
	uint32_t refCount, type;
	int32_t event;
	cRZPoint position;
	int32_t wheelDelta;
	uint32_t keyFlags;
};
class cKeyMessage_0098C6F0 : public cIGZKeyMessage
{
public:
	cKeyMessage_0098C6F0();   // 0x00989C10
	virtual ~cKeyMessage_0098C6F0() {}
	void *operator new(size_t) { return sAllocator.Allocate(); }
	void operator delete(void *p) {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);
	virtual bool operator==(cIGZMessage2 const &other) const;
	virtual bool operator<(cIGZMessage2 const &other) const;
	virtual void Initialize(int32_t event, uint32_t key, uint32_t keyFlags, uint32_t repeatCount);
	virtual int32_t EventType();
	virtual uint32_t Key();
	virtual uint32_t KeyFlags();
	virtual uint32_t RepeatCount();
	static cFixedSizeAllocator sAllocator;   // 0x00B17ACC
protected:
	uint32_t refCount, type;
	int32_t event;
	uint32_t key, keyFlags, repeatCount;
};

// ---- services the canvas talks to (slot numbers only) ----
struct F118Rect_0098C6F0 { int l, t, r, b; };
class cIGZWinProcFilterW32 : public cIGZUnknown
{
public:
	virtual LRESULT FilterMessage(HWND h, UINT msg, WPARAM wp, LPARAM lp, bool *handled) = 0;
};
class cIGZVariant;

struct F118Gfx_0098C6F0 : cIGZUnknown   // returned by 0x00913C1A
{
	virtual void s3_0098C6F0() = 0; virtual void s4_0098C6F0() = 0; virtual void s5_0098C6F0() = 0; virtual void s6_0098C6F0() = 0; virtual void s7_0098C6F0() = 0;
	virtual void s8_0098C6F0() = 0; virtual void s9_0098C6F0() = 0; virtual void s10_0098C6F0() = 0; virtual void s11_0098C6F0() = 0;
	virtual uint8_t s12_0098C6F0() = 0;
	virtual void s13_0098C6F0() = 0; virtual void s14_0098C6F0() = 0; virtual void s15_0098C6F0() = 0;
	virtual F118Rect_0098C6F0 *GetRect_0098C6F0(F118Rect_0098C6F0 *out) = 0;   // slot 16
};
struct F118SvcA_0098C6F0 : cIGZUnknown {};
struct F118Mode_0098C6F0 { uint32_t d0, width, height, d3; uint8_t pad_0098C6F0[0x10]; uint8_t b20; uint8_t pad2[3]; };
struct F118Desc_0098C6F0 { uint32_t flags; uint32_t d1, d2, d3, d4; };
template <int N> struct F118Pad_0098C6F0 : F118Pad_0098C6F0<N - 1> { virtual void pad_0098C6F0(F118Idx_0098C6F0<N>) = 0; };
template <> struct F118Pad_0098C6F0<0> : cIGZUnknown {};
struct F118Disp_0098C6F0 : F118Pad_0098C6F0<47>   // slots 3..49
{
	virtual int Slot50() = 0;
	virtual void p51_0098C6F0() = 0; virtual void p52_0098C6F0() = 0; virtual void p53_0098C6F0() = 0; virtual void p54_0098C6F0() = 0; virtual void p55_0098C6F0() = 0;
	virtual void p56_0098C6F0() = 0; virtual void p57_0098C6F0() = 0; virtual void p58_0098C6F0() = 0; virtual void p59_0098C6F0() = 0; virtual void p60_0098C6F0() = 0;
	virtual void p61_0098C6F0() = 0; virtual void p62_0098C6F0() = 0;
	virtual int Count_0098C6F0() = 0;   // 63
	virtual void p64_0098C6F0() = 0;
	virtual void GetMode_0098C6F0(int i, F118Mode_0098C6F0 *out) = 0;   // 65
	virtual void SetMode_0098C6F0(int i, WNDPROC proc, int zero, int value) = 0;   // 66
	virtual void p67_0098C6F0() = 0;
};
struct F118WinMgr_0098C6F0 : cIGZUnknown
{
	virtual F118Disp_0098C6F0 *GetDisplay_0098C6F0() = 0;   // 3
	virtual void s4_0098C6F0() = 0; virtual void s5_0098C6F0() = 0; virtual void s6_0098C6F0() = 0; virtual void s7_0098C6F0() = 0; virtual void s8_0098C6F0() = 0;
	virtual void s9_0098C6F0() = 0; virtual void s10_0098C6F0() = 0; virtual void s11_0098C6F0() = 0; virtual void s12_0098C6F0() = 0; virtual void s13_0098C6F0() = 0;
	virtual void s14_0098C6F0() = 0;
	virtual void Slot15(F118Desc_0098C6F0 *d) = 0;
	virtual void s16_0098C6F0() = 0; virtual void s17_0098C6F0() = 0; virtual void s18_0098C6F0() = 0; virtual void s19_0098C6F0() = 0; virtual void s20_0098C6F0() = 0;
	virtual void s21_0098C6F0() = 0; virtual void s22_0098C6F0() = 0;
	virtual int Slot23() = 0;
};
struct F118SvcB_0098C6F0 : cIGZUnknown   // message queue (slot 3 posts a message)
{
	virtual void Post_0098C6F0(cIGZUnknown *msg) = 0;
};
struct F118Framework_0098C6F0 : cIGZUnknown
{
	virtual void s3_0098C6F0() = 0; virtual void s4_0098C6F0() = 0;
	virtual bool GetSystemService_0098C6F0(uint32_t srvid, uint32_t iid, void **out) = 0;   // slot 5
};
uint32_t __cdecl ModifiersFromKeyState_0098C6F0(uint32_t flags);   // 0x0098B6E0
int F118GetCodePage_0098C6F0();                                   // 0x00940DA8
int F118CharLen_0098C6F0(int ch, int codePage);                   // 0x009108ED
void F118Convert_0098C6F0(cRZString *src, int codePage, cRZString *dst);   // 0x00911466
F118Framework_0098C6F0 *F118GetFramework_0098C6F0();   // 0x008793EC
F118Gfx_0098C6F0 *F118GetGfx_0098C6F0();               // 0x00913C1A
struct F118TmpA_0098C6F0 { F118SvcA_0098C6F0 *p; ~F118TmpA_0098C6F0(); };   // dtor 0x004D7B60
struct F118TmpB_0098C6F0 { F118SvcB_0098C6F0 *p; ~F118TmpB_0098C6F0(); };   // dtor 0x004495C0

class cIGZMessageServer2;

class cGZCanvasW32_0098C6F0 : public cIGZCanvas, public cIGZCanvasW32, public cIGZCanvasMessaging,
	public cIGZMessageTarget, public cIGZMessageTarget2, public cRZSystemService
{
public:
	cGZCanvasW32_0098C6F0();   // 0x0098C7B0
	virtual ~cGZCanvasW32_0098C6F0();   // 0x0098CC60

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	// cIGZCanvas
	virtual bool Init(const cRZRect &area);
	virtual bool Init(uint32_t unknown1, uint32_t width, uint32_t height);
	virtual bool IsInitialized();
	virtual bool Shutdown();
	virtual bool Uninitialize();
	virtual bool Restore();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual cRZRect GetArea() const;
	virtual void ShowWindow();
	virtual void HideWindow();
	virtual void SetCaption(const cIGZString &caption);
	virtual void Paint();
	virtual void ForceFullSystemRedraw();
	virtual int32_t LastCursorPositionX();
	virtual int32_t LastCursorPositionY();
	virtual bool FlushInputMessageQueue();
	virtual bool PostSystemMessage(cIGZVariant *variant);
	virtual void *GetSystemCanvasIdentifier();
	// the canvas's own
	virtual uint32_t FinalRelease_0098C6F0();
	virtual void CenterWindowInRect(bool flag);
	virtual int32_t GetW();
	virtual int32_t GetH();
	virtual int32_t GetL();
	virtual int32_t GetT();
	virtual int32_t GetR();
	virtual int32_t GetB();
	virtual bool GetInputGenerationEnabled_0098C6F0(uint32_t which);
	virtual void SetInputGenerationEnabled_0098C6F0(uint32_t which, bool enabled);
	// cIGZCanvasW32
	virtual cIGZCanvas *AsIGZCanvas();
	virtual void *Handle();
	virtual void *Class();
	virtual bool AddWinProcFilter(cIGZWinProcFilterW32 *filter, bool add);
	// cIGZCanvasMessaging
	virtual cIGZMessageServer2 *MessageServer() const;
	// message targets
	virtual bool DoMessage(cGZMessage &message);
	virtual bool DoMessage(cIGZMessage2 *message);
	// cRZSystemService
	virtual bool Init();

	static LRESULT CALLBACK StaticWindowProc_0098C6F0(HWND h, UINT msg, WPARAM wp, LPARAM lp);   // 0x0098D9B0
	bool InitWindow_0098C6F0(bool create);
	void SetAreaFromRect_0098C6F0(const F118Rect_0098C6F0 *r);                           // 0x0098B870
	void OnPaint_0098C6F0(HWND h, HDC dc);                                       // 0x0098C500
	void OnClose_0098C6F0(HWND h);                                               // 0x0098C590
	void OnExitSizeMove_0098C6F0(HWND h);                                        // 0x0098C5E0
	void OnKeyDown_0098C6F0(HWND h, uint32_t vk, uint32_t repeat, uint32_t flags);   // 0x0098C400
	void OnKeyUp_0098C6F0(HWND h, uint32_t vk, uint32_t repeat, uint32_t flags);     // 0x0098C480
	void OnActivate_0098C6F0(HWND h, uint32_t state, HWND other, int minimized);     // 0x0098C630
	void OnMouseMove_0098C6F0(HWND h, int x, int y, uint32_t keys);                  // 0x0098BE50
	void OnWheel_0098C6F0(HWND h, int x, int y, int wparam);                         // 0x0098BF20
	void OnButtonA_0098C6F0(HWND h, int a2, int x, int y, uint32_t keys);            // 0x0098C080
	void OnButtonB_0098C6F0(HWND h, int a2, int x, int y, uint32_t keys);            // 0x0098C160
	void OnButtonC_0098C6F0(HWND h, int x, int y, uint32_t keys);                    // 0x0098C240
	void OnButtonD_0098C6F0(HWND h, int x, int y, uint32_t keys);                    // 0x0098C320                     // 0x0098D9C0
	void OnChar_0098C6F0(HWND h, int ch, uint32_t repeat, uint32_t flags);   // 0x0098D080
	LRESULT WindowProc_0098C6F0(HWND h, UINT msg, WPARAM wp, uint32_t lp);        // 0x0098D230

	uint32_t refCount;                 // +0x30
	bool initialized;                  // +0x34
	bool flag35, flag36;               // +0x35
	char *caption;                     // +0x38
	int cursorX, cursorY;              // +0x3C
	uint32_t wheelMsg;                 // +0x44
	HWND hwnd;                         // +0x48
	int areaL, areaT, areaR, areaB;    // +0x4C
	int mode5c;                        // +0x5C
	int disable60, disable64;          // +0x60
	cRZString name68;                  // +0x68
	int i7c;                           // +0x7C
	cRZString name80;                  // +0x80
	int codePage;                      // +0x94
	cRZAutoRefCount<F118Gfx_0098C6F0> gfx;                   // +0x98
	cRZAutoRefCount<F118SvcA_0098C6F0> svcA;                 // +0x9C
	cRZAutoRefCount<F118SvcB_0098C6F0> svcB;                 // +0xA0
	cRZAutoRefCount<cIGZCanvasMessage> canvasMsg;   // +0xA4
	cRZAutoRefCount<cIGZMouseMessage> mouseMsg;     // +0xA8
	cRZAutoRefCount<cIGZKeyMessage> keyMsg;         // +0xAC
	std::list< cRZAutoRefCount<cIGZWinProcFilterW32> > filters;   // +0xB0

	static cGZCanvasW32_0098C6F0 *sInstance;   // 0x00BABF90
};

#pragma code_seg(".text$0098C6F0")
bool cGZCanvasW32_0098C6F0::AddWinProcFilter(cIGZWinProcFilterW32 *filter, bool add)
{
	typedef std::list< cRZAutoRefCount<cIGZWinProcFilterW32> > tFilterList_0098C6F0;
	if (filter)
	{
		tFilterList_0098C6F0::iterator it;
		for (it = filters.begin(); it != filters.end(); ++it)
		{
			if (*it == filter)
				break;
		}
		if (add)
		{
			if (it == filters.end())
			{
				filters.push_front(filter);
				return true;
			}
		}
		else if (it != filters.end())
		{
			filters.erase(it);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
