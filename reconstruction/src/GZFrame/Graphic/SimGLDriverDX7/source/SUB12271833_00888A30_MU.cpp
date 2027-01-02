// The Direct3D 7 driver's InitViewport (0x00888A30): registers the driver's
// window class, creates the DirectX context and logs the DirectDraw device
// identifier into the driver info string.
#include "DX7Driver.h"
#include "cRZString.h"

namespace nSGLDX7
{
// DDDEVICEIDENTIFIER2
struct sDDDeviceIdentifier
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

long CreateDXContext(IUnkT **out);   // 0x0088C5A0
bool FindDriverVersion(sDDDeviceIdentifier *id);   // 0x00888820

extern const char *gDriverClassName;   // 0x00B12288
extern const char *gDriverName;        // 0x00B12290
extern std::string gDriverInfoLog;     // 0x00B54340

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
	cRZAutoRefCount<IUnkT> context;
	if (CreateDXContext(&context.p) >= 0)
	{
		{
			cRZString name(gDriverName);
			gDriverInfoLog = name;
		}
		sDDDeviceIdentifier id;
		if (context->GetDirectDraw()->GetDeviceIdentifier(&id, 0) == 0)
		{
			cRZString line;
			line = id.driver;
			line += '\n';
			gDriverInfoLog += line;
			if (id.driverVersion.HighPart == 0 && id.driverVersion.LowPart == 0)
				FindDriverVersion(&id);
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
