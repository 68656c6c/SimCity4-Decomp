extern "C" __declspec(dllimport) int __stdcall InternetCloseHandle(void *);
struct G65C_005C1FE0 { char unknown_0x00[0x20]; void *h; bool Shutdown(); };
#pragma code_seg(".text$005C1FE0")
bool G65C_005C1FE0::Shutdown()
{
    if (h) { if (InternetCloseHandle(h)) h = 0; else return false; }
    return true;
}
#pragma code_seg()
