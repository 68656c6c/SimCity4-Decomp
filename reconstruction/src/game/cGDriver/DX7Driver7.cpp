#include "DX7Driver.h"

namespace nSGLDX7
{

typedef long (__stdcall *PFNDIRECTDRAWCREATEEX)(void *guid, void **dd, const void *iid, void *outer);
extern const char kIIDDirectDraw7[16];   // 0x00AED0C0
long __stdcall EnumModesCallback(void *desc, void *context);   // 0x008882F0

#pragma code_seg(".text$008885F0")
uint32_t cGDriver::CountVideoModes() const
{
	if (modeCount == 0)
	{
		HMODULE library = LoadLibraryA("DDRAW.DLL");
		if (library)
		{
			PFNDIRECTDRAWCREATEEX create = (PFNDIRECTDRAWCREATEEX)GetProcAddress(library, "DirectDrawCreateEx");
			IDirectDraw7 *dd;
			if (create && create(0, (void **)&dd, kIIDDirectDraw7, 0) >= 0)
			{
				dd->EnumDisplayModes(0, 0, const_cast<cGDriver *>(this), EnumModesCallback);
				dd->Release();
			}
			FreeLibrary(library);
		}
	}
	return modeCount;
}


}  // namespace nSGLDX7
#pragma code_seg()
