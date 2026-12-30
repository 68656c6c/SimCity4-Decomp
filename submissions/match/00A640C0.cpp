// Import stub of MSVFW32: the original links the import library's thunk (as the IMM32 ones that follow at 0x00A640D2).
struct BitmapInfoHeader;
extern "C" __declspec(dllimport) void * __stdcall ICLocate(unsigned long type, unsigned long handler, BitmapInfoHeader *input, BitmapInfoHeader *output, unsigned short flags);
#pragma code_seg(".text$00A640C0")
void * __stdcall ICLocate_00A640C0(unsigned long type, unsigned long handler, BitmapInfoHeader *input, BitmapInfoHeader *output, unsigned short flags)
{
    return ICLocate(type, handler, input, output, flags);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
