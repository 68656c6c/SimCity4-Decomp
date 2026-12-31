// The Direct3D 7 driver's InitViewport (0x00888A30): registers the driver's
// window class, creates the DirectX context and logs the DirectDraw device
// identifier into the driver info string. The full cGDriver class lives in
// reconstruction/src/game/std/DX7Driver69.cpp; only the members used here are
// laid out below.
#include <windows.h>
#include "GLDriver.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include <vector>
#include <stddef.h>

namespace nSGLDX7
{
using nSGLGL::sGDMode;

// one video mode as the driver lists it (sGDMode plus a pixel-format word)
struct sDXMode_00888A30
{
	sGDMode mode;
	uint32_t unknown34;
};

// DDDEVICEIDENTIFIER2
struct sDDDeviceIdentifier_00888A30
{
	char driver[0x200];
	char description[0x200];
	LARGE_INTEGER driverVersion;  // +0x400
	uint32_t vendorId;            // +0x408
	uint32_t deviceId;            // +0x40C
	uint32_t subSysId;            // +0x410
	uint32_t revision;            // +0x414
	GUID deviceGuid;              // +0x418
	uint32_t whqlLevel;           // +0x428
	uint32_t pad_0x42C[3];        // (this frame and the one of the twin 0x008E2660 both keep 8 bytes more than
	                              // the SDK structure needs, directly behind it)
};

class IDirectDraw7_00888A30
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall Compact() = 0;
	virtual long __stdcall CreateClipper(uint32_t, void **, void *) = 0;
	virtual long __stdcall CreatePalette(uint32_t, void *, void **, void *) = 0;
	virtual long __stdcall CreateSurface(void *, void **, void *) = 0;
	virtual long __stdcall DuplicateSurface(void *, void **) = 0;
	virtual long __stdcall EnumDisplayModes(uint32_t flags, void *desc, void *context, long (__stdcall *callback)(void *, void *)) = 0;
	virtual long __stdcall EnumSurfaces(uint32_t, void *, void *, void *) = 0;
	virtual long __stdcall FlipToGDISurface() = 0;
	virtual long __stdcall GetCaps(void *, void *) = 0;
	virtual long __stdcall GetDisplayMode(void *) = 0;
	virtual long __stdcall GetFourCCCodes(uint32_t *, uint32_t *) = 0;
	virtual long __stdcall GetGDISurface(void **) = 0;
	virtual long __stdcall GetMonitorFrequency(uint32_t *) = 0;
	virtual long __stdcall GetScanLine(uint32_t *) = 0;
	virtual long __stdcall GetVerticalBlankStatus(int *) = 0;
	virtual long __stdcall Initialize(void *) = 0;
	virtual long __stdcall RestoreDisplayMode() = 0;
	virtual long __stdcall SetCooperativeLevel(void *, uint32_t) = 0;
	virtual long __stdcall SetDisplayMode(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
	virtual long __stdcall WaitForVerticalBlank(uint32_t, void *) = 0;
	virtual long __stdcall GetAvailableVidMem(void *, uint32_t *, uint32_t *) = 0;
	virtual long __stdcall GetSurfaceFromDC(void *, void **) = 0;
	virtual long __stdcall RestoreAllSurfaces() = 0;
	virtual long __stdcall TestCooperativeLevel() = 0;
	virtual long __stdcall GetDeviceIdentifier(sDDDeviceIdentifier_00888A30 *id, uint32_t flags) = 0;
};

class cDXContext_00888A30
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual IDirectDraw7_00888A30 *GetDirectDraw();
};

long CreateDXContext_00888A30(cDXContext_00888A30 **out);   // 0x0088C5A0
bool FindDriverVersion_00888A30(sDDDeviceIdentifier_00888A30 *id);   // 0x00888820

extern const char *gDriverClassName;   // 0x00B12288
extern const char *gDriverName;        // 0x00B12290
extern std::string gDriverInfoLog;     // 0x00B54340

class cGDriver
{
public:
	void InitViewport();   // 0x00888A30
	static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);   // 0x008877A0

	char pad_0x0[0x10C];
	std::vector<sDXMode_00888A30> videoModes;   // +0x10C
	uint32_t window;                   // +0x118
	uint32_t lastError;                // +0x11C
	char pad_0x120[0xB4];
	uint32_t modeCount;                // +0x1D4
};

#pragma code_seg(".text$00888A30")
void cGDriver::InitViewport()
{
	modeCount = 0;
	HINSTANCE instance = GetModuleHandleA(0);
	WNDCLASSA wc;
	if (!GetClassInfoA(instance, gDriverClassName, &wc))
	{
		wc.style = CS_HREDRAW | CS_VREDRAW;
		wc.lpfnWndProc = WndProc;
		wc.cbClsExtra = 0;
		wc.cbWndExtra = 0;
		wc.hInstance = instance;
		wc.hIcon = 0;
		wc.hCursor = LoadCursorA(0, IDC_ARROW);
		wc.hbrBackground = 0;
		wc.lpszMenuName = 0;
		wc.lpszClassName = gDriverClassName;
		if (!RegisterClassA(&wc))
		{
			lastError = 6;
			videoModes.clear();
			modeCount = 0;
			return;
		}
	}
	cRZAutoRefCount<cDXContext_00888A30> context;
	if (CreateDXContext_00888A30(&context.p) >= 0)
	{
		{
			cRZString name(gDriverName);
			gDriverInfoLog = name;
		}
		sDDDeviceIdentifier_00888A30 id;
		if (context->GetDirectDraw()->GetDeviceIdentifier(&id, 0) == 0)
		{
			cRZString line;
			line = id.driver;
			line += '\n';
			gDriverInfoLog += line;
			if (id.driverVersion.HighPart == 0 && id.driverVersion.LowPart == 0)
				FindDriverVersion_00888A30(&id);
			line.Sprintf("%u.%u.%u.%u, GUID: %X-%X-%X-%02X%02X-%02X%02X%02X%02X%02X%02X\n",
				HIWORD(id.driverVersion.HighPart), LOWORD(id.driverVersion.HighPart),
				HIWORD(id.driverVersion.LowPart), LOWORD(id.driverVersion.LowPart),
				id.deviceGuid.Data1, id.deviceGuid.Data2, id.deviceGuid.Data3,
				id.deviceGuid.Data4[0], id.deviceGuid.Data4[1], id.deviceGuid.Data4[2], id.deviceGuid.Data4[3],
				id.deviceGuid.Data4[4], id.deviceGuid.Data4[5], id.deviceGuid.Data4[6], id.deviceGuid.Data4[7]);
			gDriverInfoLog += line;
			line = id.description;
			line += '\n';
			gDriverInfoLog += line;
			line.Sprintf("Vendor: %04x, Device: %04x, Board: %04x, Chipset: %04x\n",
				id.vendorId, id.deviceId, id.subSysId, id.revision);
			gDriverInfoLog += line;
		}
	}
	else
	{
		MessageBoxA(0, "Could not initialize Direct Draw.\n", "Hardware Driver Error", 0);
		lastError = 6;
	}
}
#pragma code_seg()

}  // namespace nSGLDX7
// submitted: ploppable-llama; model claude-opus-5-5
// fixes-bug: old draft logged only 2 simplified sprintf lines (orig logs driver, version+GUID, description and vendor lines through a cRZString), wrong frame and calls
// improves: 00888A30
