// The string "window_offsetX" at file scope: its initialiser. The object (00B20FF4) lies across the end
// of the file-backed part of .data, so it stays an extern and the initialiser is a plain function. The exit call is in SUB12230532_00A7A610_MU.cpp.
extern "C" int __cdecl atexit(void (__cdecl *)(void));
inline void *operator new(unsigned int, void *place) { return place; }
void RZSTLFree_00A70EB0(void *block);
extern void *PTR_FUN_00a80810_00A70EB0[];       // vtable of cRZString
struct cRangeTag_00A70EB0 { cRangeTag_00A70EB0() {} };
struct cCharRange_00A70EB0
{
    char *first, *last, *limit;
    cCharRange_00A70EB0(const char *begin, const char *end, const cRangeTag_00A70EB0 &tag);     // 00407FA0
    ~cCharRange_00A70EB0()
    {
        if (first)
            RZSTLFree_00A70EB0(first);
    }
};
struct cRZString_00A70EB0
{
    void **vtable;
    cCharRange_00A70EB0 text;
    unsigned refCount;
    __forceinline cRZString_00A70EB0(const char *begin, const char *end) : text(begin, end, cRangeTag_00A70EB0())
    {
        vtable = PTR_FUN_00a80810_00A70EB0;
        refCount = 0;
    }
    ~cRZString_00A70EB0() { vtable = PTR_FUN_00a80810_00A70EB0; }
};
extern cRZString_00A70EB0 gWindowOffsetXKey_00B20FF4;
void __cdecl Term_00A7A610();        // the exit call: destroys gWindowOffsetXKey_00B20FF4
#pragma code_seg(".text$00A70EB0")
void __cdecl Init_00A70EB0()
{
    new (&gWindowOffsetXKey_00B20FF4) cRZString_00A70EB0("window_offsetX", "window_offsetX" + sizeof("window_offsetX") - 1);
    atexit(Term_00A7A610);
}
#pragma code_seg()
