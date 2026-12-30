// flags: o1
// Import stub of MSVFW32: the original links the import library's thunk (as the IMM32 ones that follow at 0x00A640D2).
extern "C" __declspec(dllimport) long __stdcall ICSendMessage(void *codec, unsigned int message, unsigned long first, unsigned long second);
#pragma code_seg(".text$00A640C6")
long __stdcall ICSendMessage_00A640C6(void *codec, unsigned int message, unsigned long first, unsigned long second)
{
    return ICSendMessage(codec, message, first, second);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
