extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void *h);
struct gm1254_W81F {
    char unknown_0x00[0x58];
    void **p58;
    bool ShutdownWindow();
};
#pragma code_seg(".text$0081F8D0")
bool gm1254_W81F::ShutdownWindow()
{
    if (p58) {
        DestroyWindow(*p58);
        operator delete(p58);
        p58 = 0;
    }
    return true;
}
#pragma code_seg()

