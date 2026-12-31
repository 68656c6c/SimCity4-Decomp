// flags: o1
#include <windows.h>
extern HMODULE ghKernel32;
#pragma code_seg(".text$00A7F551")
void ReleaseCriticalSectionLoader()
{
    if (ghKernel32)
        FreeLibrary(ghKernel32);
}
