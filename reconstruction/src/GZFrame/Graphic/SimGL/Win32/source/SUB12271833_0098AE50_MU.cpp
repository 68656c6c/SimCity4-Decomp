// DirectDraw video-memory query of the graphic system (names inferred)
#include <windows.h>
#include <string.h>
#include "IDirectDraw7.h"

namespace nSGLDX7
{
struct DDSCAPS2Stub_0098AE50 { uint32_t caps, caps2, caps3, caps4; };

typedef long (__stdcall *PFNDIRECTDRAWCREATEEX)(void *guid, void **dd, const void *iid, void *outer);
extern const char kIIDDirectDraw7[16];   // 0x00AED0C0

#pragma code_seg(".text$0098AE50")
uint32_t __stdcall QueryVideoMemory(uint32_t type, bool wantFree)
{
	const uint32_t kUnknownMemory = 0x1000000;
	HMODULE library = LoadLibraryA("DDRAW.DLL");
	if (!library)
		return kUnknownMemory;
	PFNDIRECTDRAWCREATEEX create = (PFNDIRECTDRAWCREATEEX)GetProcAddress(library, "DirectDrawCreateEx");
	if (create == NULL)
		FreeLibrary(library);
	else
	{
		IDirectDraw7 *dd;
		if (create(0, (void **)&dd, kIIDDirectDraw7, 0) < 0)
		{
			FreeLibrary(library);
			return kUnknownMemory;
		}
		uint32_t total, avail;
		DDSCAPS2Stub_0098AE50 caps;
		memset(&caps, 0, sizeof(caps));
		caps.caps = 0x10005000;
		long hr = dd->GetAvailableVidMem(&caps, &total, &avail);
		dd->Release();
		FreeLibrary(library);
		if (hr < 0)
			return kUnknownMemory;
		return wantFree ? avail : total;
	}
	return kUnknownMemory;
}
#pragma code_seg()
}
