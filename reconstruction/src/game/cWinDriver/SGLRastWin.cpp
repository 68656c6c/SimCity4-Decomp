// Software rasterizer: window-owning driver object, shutdown helpers (names inferred).
#include <string.h>
typedef unsigned char u8;
typedef unsigned int u32;
typedef int i32;

extern "C" __declspec(dllimport) int __stdcall KillTimer(void *hwnd, u32 id);
extern "C" __declspec(dllimport) u32 __stdcall SetTimer(void *hwnd, u32 id, u32 ms, void *proc);
extern "C" __declspec(dllimport) void *__stdcall GetModuleHandleA(const char *name);
extern "C" __declspec(dllimport) int __stdcall UnregisterClassA(const char *name, void *inst);

extern const char *gWndClassName;   // 0x00B16108

struct cRunner   // object at +0x37c
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
	virtual void Stop();   // slot 4
};

struct cDevice   // object at +0x384
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual bool Slot20();
};

struct sIntVec { int *begin; int *end; int *cap; };
struct sRec52 { u8 b[52]; };   // video mode entry

class cWinDriver
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void v58();
	virtual void v59();
	virtual void v60();
	virtual void v61();
	virtual void v62();
	virtual void v63();
	virtual void v64();
	virtual void v65();
	virtual void Slot66(i32 a, i32 b, i32 c, i32 d);
	char pad_0x4[0x37c - 4];
	cRunner *runner;       // +0x37c
	u32 pad1;
	cDevice *device;       // +0x384
	u8 flag388, flag389;
	u8 pad2[2];
	void *hwnd;            // +0x38c
	u8 pad3[0x39c - 0x390];
	sRec52 *recBegin;      // +0x39c
	sRec52 *recEnd;        // +0x3a0
	u8 pad4[0x3f8 - 0x3a4];
	sIntVec *vecBegin;     // +0x3f8
	sIntVec *vecEnd;       // +0x3fc

	void StopTimer();      // 0x008E12A0
	void Shutdown();       // 0x008E1240

};

#pragma code_seg(".text$008E1240")
void cWinDriver::Shutdown()
{
	if (recEnd - recBegin != 0)
	{
		runner->Stop();
		Slot66(-1, 0, 0, 0);
		UnregisterClassA(gWndClassName, GetModuleHandleA(0));
	}
}

#pragma code_seg()

// Software rasterizer: the GDI driver that owns its window (names inferred).
#include <stddef.h>
typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;
extern "C"
{
	__declspec(dllimport) void *__stdcall CreateWindowExA(uint32_t exStyle, const char *className, const char *title, uint32_t style,
		int x, int y, int width, int height, void *parent, void *menu, void *instance, void *param);
	__declspec(dllimport) void *__stdcall GetModuleHandleA(const char *name);
	__declspec(dllimport) int __stdcall KillTimer(void *window, uint32_t id);
	__declspec(dllimport) int __stdcall DestroyWindow(void *window);
	__declspec(dllimport) int __stdcall ShowWindow(void *window, int command);
	__declspec(dllimport) int __stdcall UpdateWindow(void *window);
	__declspec(dllimport) int __stdcall GetSystemMetrics(int index);
	__declspec(dllimport) int __stdcall AdjustWindowRectEx(struct cWindowRect_008E12A0 *rect, uint32_t style, int menu, uint32_t exStyle);
	__declspec(dllimport) long __stdcall DefWindowProcA(void *window, uint32_t message, uint32_t wParam, long lParam);
}
typedef long (__stdcall *WindowProc)(void *window, uint32_t message, uint32_t wParam, long lParam);
struct cWindowRect_008E12A0
{
	long left, top, right, bottom;
};
extern const char *gWndClassName77_008E12A0;   // 0x00B16108
extern const char *gWndTitleName77_008E12A0;   // 0x00B1610C
// (the back buffer; only the slots used here)
class cIGZBackBuffer_008E12A0
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0C() = 0;
	virtual void Shutdown() = 0;   // +0x10
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1C() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void Close() = 0;      // +0x2C
};
struct cDisplayMode_008E12A0
{
	int32_t index;
	int32_t width, height, bitsPerPixel;
	uint32_t unknown_0x10[4];
	bool fullscreen;   // +0x20
	uint32_t unknown_0x24[4];
};
class cRasterDriverRoot_008E12A0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	int32_t refCount;
};
class cIGZRasterDriver_008E12A0
{
public:
	virtual void slot_0x00() = 0;
	virtual void slot_0x04() = 0;
	virtual void slot_0x08() = 0;
	virtual void slot_0x0C() = 0;
	virtual void slot_0x10() = 0;
	virtual void slot_0x14() = 0;
	virtual void slot_0x18() = 0;
	virtual void slot_0x1C() = 0;
	virtual void slot_0x20() = 0;
	virtual void slot_0x24() = 0;
	virtual void slot_0x28() = 0;
	virtual void slot_0x2C() = 0;
	virtual void slot_0x30() = 0;
	virtual void slot_0x34() = 0;
	virtual void slot_0x38() = 0;
	virtual void slot_0x3C() = 0;
	virtual void slot_0x40() = 0;
	virtual void slot_0x44() = 0;
	virtual void slot_0x48() = 0;
	virtual void slot_0x4C() = 0;
	virtual void slot_0x50() = 0;
	virtual void slot_0x54() = 0;
	virtual void slot_0x58() = 0;
	virtual void slot_0x5C() = 0;
	virtual void slot_0x60() = 0;
	virtual void slot_0x64() = 0;
	virtual void slot_0x68() = 0;
	virtual void slot_0x6C() = 0;
	virtual void slot_0x70() = 0;
	virtual void slot_0x74() = 0;
	virtual void slot_0x78() = 0;
	virtual void slot_0x7C() = 0;
	virtual void slot_0x80() = 0;
	virtual void slot_0x84() = 0;
	virtual void slot_0x88() = 0;
	virtual void slot_0x8C() = 0;
	virtual void slot_0x90() = 0;
	virtual void slot_0x94() = 0;
	virtual void slot_0x98() = 0;
	virtual void slot_0x9C() = 0;
	virtual void slot_0xA0() = 0;
	virtual void slot_0xA4() = 0;
	virtual void slot_0xA8() = 0;
	virtual void slot_0xAC() = 0;
	virtual void slot_0xB0() = 0;
	virtual void slot_0xB4() = 0;
	virtual void slot_0xB8() = 0;
	virtual void slot_0xBC() = 0;
	virtual void slot_0xC0() = 0;
	virtual void slot_0xC4() = 0;
	virtual void slot_0xC8() = 0;
	virtual void slot_0xCC() = 0;
	virtual void slot_0xD0() = 0;
	virtual void slot_0xD4() = 0;
	virtual void slot_0xD8() = 0;
	virtual void slot_0xDC() = 0;
	virtual void slot_0xE0() = 0;
	virtual void slot_0xE4() = 0;
	virtual void slot_0xE8() = 0;
	virtual void slot_0xEC() = 0;
	virtual void slot_0xF0() = 0;
	virtual void slot_0xF4() = 0;
	virtual void slot_0xF8() = 0;
	virtual int32_t GetModeCount() = 0;                               // +0xFC
	virtual void vfn_0x100() = 0;
	virtual void SelectMode(int32_t mode, cDisplayMode_008E12A0 &info) = 0;       // +0x104
	virtual void Create(int32_t mode, WindowProc proc, bool show, bool keepDevice) = 0;   // +0x108
};
class cWinRasterDriver_008E12A0 : public cRasterDriverRoot_008E12A0, public cIGZRasterDriver_008E12A0
{
public:
	virtual void Create(int32_t mode, WindowProc proc, bool show, bool keepDevice);   // 0x008E1610

	void ResetSurfaces();   // 0x008DC300
	void ReleaseSurfaces(); // 0x008DCD80
	void CloseDevice();     // 0x008E12A0
	bool OpenDevice();      // 0x008E13D0
	uint8_t pad_0x0C[0x384 - 0x0C];
	cIGZBackBuffer_008E12A0 *device;   // +0x384
	bool keepDevice;          // +0x388
	bool deviceOpen;          // +0x389
	void *window;             // +0x38C
	uint8_t pad_0x390[0x39C - 0x390];
	WindowProc windowProc;    // +0x39C
	uint32_t error;           // +0x3A0
	uint8_t pad_0x3A4[0x3B0 - 0x3A4];
	cDisplayMode_008E12A0 displayMode; // +0x3B0
};
#pragma code_seg(".text$008E12A0")
void cWinRasterDriver_008E12A0::CloseDevice()
{
	KillTimer(window, 0x39A6);
	device->Close();
	device->Shutdown();
	deviceOpen = false;
}
#pragma code_seg()
#pragma code_seg(".text$008E1610")
// opens the window for a display mode; mode -1 closes it
void cWinRasterDriver_008E12A0::Create(int32_t mode, WindowProc proc, bool show, bool keepDevice)
{
	if (mode == -1)
	{
		if (displayMode.index != -1)
		{
			CloseDevice();
			ResetSurfaces();
			DestroyWindow(window);
			window = NULL;
			displayMode.index = -1;
		}
		return;
	}
	this->keepDevice = keepDevice;
	void *instance = GetModuleHandleA(NULL);
	if (mode >= GetModeCount())
	{
		error = 2;
		return;
	}
	if (displayMode.index != -1)
		Create(-1, NULL, false, false);
	if (proc)
		windowProc = proc;
	else
		windowProc = DefWindowProcA;
	SelectMode(mode, displayMode);
	if (displayMode.fullscreen)
	{
		window = CreateWindowExA(8, gWndClassName77_008E12A0, gWndTitleName77_008E12A0, 0x90000000, 0, 0, displayMode.width, displayMode.height, NULL, NULL, instance, this);
		if (!OpenDevice())
		{
			CloseDevice();
			DestroyWindow(window);
			window = NULL;
		}
		ReleaseSurfaces();
	}
	else
	{
		uint32_t style = 0xCF0000;
		cWindowRect_008E12A0 rect;
		rect.left = rect.top = 0;
		rect.right = displayMode.width;
		rect.bottom = displayMode.height;
		AdjustWindowRectEx(&rect, style, 0, 0);
		int screenWidth = GetSystemMetrics(0);
		int screenHeight = GetSystemMetrics(1);
		if (rect.right - rect.left > screenWidth || rect.bottom - rect.top > screenHeight)
		{
			style = 0x90000000;
			rect.left = 0;
			rect.top = 0;
			rect.right = displayMode.width;
			rect.bottom = displayMode.height;
		}
		window = CreateWindowExA(0, gWndClassName77_008E12A0, gWndTitleName77_008E12A0, style, 0, 0, rect.right - rect.left, rect.bottom - rect.top, NULL, NULL, instance, this);
		if (!OpenDevice())
		{
			CloseDevice();
			ResetSurfaces();
			DestroyWindow(window);
			window = NULL;
		}
		ReleaseSurfaces();
	}
	if (!window)
	{
		error = 6;
		displayMode.index = -1;
		return;
	}
	if (show)
	{
		ShowWindow(window, 5);
		UpdateWindow(window);
	}
	SelectMode(mode, displayMode);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cWinDriver/SGLRastWin.cpp
// merge-vas: 008E1610
