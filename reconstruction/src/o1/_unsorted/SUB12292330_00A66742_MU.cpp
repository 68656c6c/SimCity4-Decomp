// flags: o1
// Import stub of KERNEL32 RtlUnwind: the original links the import library's thunk
extern "C" __declspec(dllimport) void __stdcall RtlUnwind(void *targetFrame, void *targetIp, void *exceptionRecord, void *returnValue);
#pragma code_seg(".text$00A66742")
void __stdcall RtlUnwind_00A66742(void *targetFrame, void *targetIp, void *exceptionRecord, void *returnValue)
{
    RtlUnwind(targetFrame, targetIp, exceptionRecord, returnValue);
}
#pragma code_seg()
