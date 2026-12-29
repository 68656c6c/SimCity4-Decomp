// flags: o1
// Import stubs of IMM32: the original links the import library's thunks
extern "C" __declspec(dllimport) int __stdcall ImmReleaseContext(void *window, void *context);
extern "C" __declspec(dllimport) int __stdcall ImmGetOpenStatus(void *context);
extern "C" __declspec(dllimport) void * __stdcall ImmGetContext(void *window);
extern "C" __declspec(dllimport) int __stdcall ImmSetOpenStatus(void *context, int open);
extern "C" __declspec(dllimport) int __stdcall ImmNotifyIME(void *context, unsigned long action, unsigned long index, unsigned long value);
extern "C" __declspec(dllimport) long __stdcall ImmGetCompositionStringW(void *context, unsigned long index, void *buffer, unsigned long size);
extern "C" __declspec(dllimport) unsigned long __stdcall ImmGetCandidateListW(void *context, unsigned long index, void *list, unsigned long size);
#pragma code_seg(".text$00A640D2")
int __stdcall ImmReleaseContext_00A640D2(void *window, void *context)
{
    return ImmReleaseContext(window, context);
}
#pragma code_seg(".text$00A640D8")
int __stdcall ImmGetOpenStatus_00A640D8(void *context)
{
    return ImmGetOpenStatus(context);
}
#pragma code_seg(".text$00A640DE")
void * __stdcall ImmGetContext_00A640DE(void *window)
{
    return ImmGetContext(window);
}
#pragma code_seg(".text$00A640E4")
int __stdcall ImmSetOpenStatus_00A640E4(void *context, int open)
{
    return ImmSetOpenStatus(context, open);
}
#pragma code_seg(".text$00A640EA")
int __stdcall ImmNotifyIME_00A640EA(void *context, unsigned long action, unsigned long index, unsigned long value)
{
    return ImmNotifyIME(context, action, index, value);
}
#pragma code_seg(".text$00A640F6")
long __stdcall ImmGetCompositionStringW_00A640F6(void *context, unsigned long index, void *buffer, unsigned long size)
{
    return ImmGetCompositionStringW(context, index, buffer, size);
}
#pragma code_seg(".text$00A640FC")
unsigned long __stdcall ImmGetCandidateListW_00A640FC(void *context, unsigned long index, void *list, unsigned long size)
{
    return ImmGetCandidateListW(context, index, list, size);
}
#pragma code_seg()
