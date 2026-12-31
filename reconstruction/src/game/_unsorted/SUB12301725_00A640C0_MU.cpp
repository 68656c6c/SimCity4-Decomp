// Import stub of MSVFW32.dll: the original links the thunk of the import library (vfw32.lib of the Platform SDK), as the IMM32 ones
// that follow at 0x00A640D2 (SUB12292330_00A640D2_MU.cpp). The call below compiles to the same jump; no library source is used.
struct BitmapInfoHeader;
extern "C" __declspec(dllimport) void * __stdcall ICLocate(unsigned long type, unsigned long handler, BitmapInfoHeader *input, BitmapInfoHeader *output, unsigned short flags);
#pragma code_seg(".text$00A640C0")
void * __stdcall ICLocate_00A640C0(unsigned long type, unsigned long handler, BitmapInfoHeader *input, BitmapInfoHeader *output, unsigned short flags)
{
    return ICLocate(type, handler, input, output, flags);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
