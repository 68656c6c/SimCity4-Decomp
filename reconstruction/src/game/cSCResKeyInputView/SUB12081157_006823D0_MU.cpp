void __cdecl RZSTLFree_006823D0(void *);
struct Str682_006823D0 {
    void *vt; char *b; char *e; char *c; int rc;
    Str682_006823D0(const char *s);
};
#define V1_006823D0(a) virtual void a();
#define V4_006823D0(a) V1_006823D0(a##0) V1_006823D0(a##1) V1_006823D0(a##2) V1_006823D0(a##3)
#define V16_006823D0(a) V4_006823D0(a##0) V4_006823D0(a##1) V4_006823D0(a##2) V4_006823D0(a##3)
struct RZStr682_006823D0 {
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23();
    virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual void Sprintf(const char *fmt, ...); int _pad_prm[3]; };
struct Src682_006823D0 {
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23();
    virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void vfn_0x9c();
    virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
    virtual void vfn_0xb0(); virtual void vfn_0xb4();
    virtual const char *CStr(); virtual unsigned int Len(); };
struct Txt682_006823D0 { V16_006823D0(a) V16_006823D0(b) V16_006823D0(c) V16_006823D0(d) V4_006823D0(e) V4_006823D0(f) V1_006823D0(g0) V1_006823D0(g1) virtual void SetText(RZStr682_006823D0 *s); };
struct Win682_006823D0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Txt682_006823D0 *Get(); };
struct KeyView682_006823D0 {
    char unknown_0x00[0xf4]; unsigned unsigned id; RZStr682_006823D0 name; char unknown_0x108[0x6]; Src682_006823D0 *src; Win682_006823D0 *win;
    void setFileName();
};
#pragma code_seg(".text$006823D0")
void KeyView682_006823D0::setFileName()
{
    if (src->Len() > 0)
    {
        Str682_006823D0 s(src->CStr());
        unsigned int i = 0;
        unsigned int n = s.e - s.b;
        char *p = s.b;
        for (; i < n; i++) { char c = p[i];
            if ((c < 'a' || c > 'z') && (c < 'A' || c > 'Z')) p[i] = '_';
}
        name.Sprintf("%s_%08x", p, id);
        if (p) RZSTLFree_006823D0(p);
    }
    else
    {
        name.Sprintf("%08x", id);
    }
    win->Get()->SetText(&name);
}
#pragma code_seg()
