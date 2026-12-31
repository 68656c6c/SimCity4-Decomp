// flags: o1
// Import stub of MSVFW32.dll: the original links the thunk of the import library (vfw32.lib of the Platform SDK), as the IMM32 ones
// that follow at 0x00A640D2 (SUB12292330_00A640D2_MU.cpp). The call below compiles to the same jump; no library source is used.
extern "C" __declspec(dllimport) long __stdcall ICSendMessage(void *codec, unsigned int message, unsigned long first, unsigned long second);
#pragma code_seg(".text$00A640C6")
long __stdcall ICSendMessage_00A640C6(void *codec, unsigned int message, unsigned long first, unsigned long second)
{
    return ICSendMessage(codec, message, first, second);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
