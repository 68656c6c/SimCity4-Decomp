void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_005D2C70_005D2C70 { void *vt; char *b, *e, *c; long z; const char *CStr(); };
#define SINIT_005D2C70_005D2C70(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE_005D2C70_005D2C70(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
#pragma intrinsic(strlen)
extern "C" unsigned int __cdecl strlen(const char *);
struct Src_5D2C70_005D2C70_005D2C70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual bool Get(Str_005D2C70_005D2C70 *s); };
__forceinline const unsigned &Min_5D2C70_005D2C70_005D2C70(const unsigned &a, const unsigned &b) { return b < a ? b : a; }
struct T_5D2C70_005D2C70_005D2C70 {
    int x0;
    char ok;
    Src_5D2C70_005D2C70_005D2C70 *src;
    char GetRZCharStr(char *out, unsigned n);
};
#pragma code_seg(".text$005D2C70")
char T_5D2C70_005D2C70_005D2C70::GetRZCharStr(char *out, unsigned n)
{
    Str_005D2C70_005D2C70 s;
    SINIT_005D2C70_005D2C70(s);
    ok = (ok && src->Get(&s)) ? 1 : 0;
    const char *p = s.CStr();
    unsigned len = strlen(p) + 1;
    const char *end = p + Min_5D2C70_005D2C70_005D2C70(n, len);
    for (; p < end; ++p)
        *out++ = *p;
    char r = ok;
    SFREE_005D2C70_005D2C70(s);
    return r;
}
#pragma code_seg()



