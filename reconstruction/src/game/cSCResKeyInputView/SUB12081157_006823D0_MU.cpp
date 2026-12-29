//@@block 006823D0
void __cdecl RZSTLFree_006823D0(void *);
struct Str682_006823D0 {
    void *vt; char *b; char *e; char *c; int rc;
    Str682_006823D0(const char *s);
};
#define V1_006823D0(a) virtual void a();
#define V4_006823D0(a) V1_006823D0(a##0) V1_006823D0(a##1) V1_006823D0(a##2) V1_006823D0(a##3)
#define V16_006823D0(a) V4_006823D0(a##0) V4_006823D0(a##1) V4_006823D0(a##2) V4_006823D0(a##3)
struct RZStr682_006823D0 { V16_006823D0(a) V4_006823D0(b) V4_006823D0(c) V1_006823D0(d0) V1_006823D0(d1) V1_006823D0(d2) virtual void Sprintf(const char *fmt, ...); int _pad_prm[3]; };
struct Src682_006823D0 { V16_006823D0(a) V16_006823D0(b) V4_006823D0(c) V4_006823D0(d) V4_006823D0(e) V1_006823D0(f0) V1_006823D0(f1) virtual const char *CStr(); virtual unsigned int Len(); };
struct Txt682_006823D0 { V16_006823D0(a) V16_006823D0(b) V16_006823D0(c) V16_006823D0(d) V4_006823D0(e) V4_006823D0(f) V1_006823D0(g0) V1_006823D0(g1) virtual void SetText(RZStr682_006823D0 *s); };
struct Win682_006823D0 { V1_006823D0(a0) V1_006823D0(a1) V1_006823D0(a2) virtual Txt682_006823D0 *Get(); };
struct KeyView682_006823D0 {
    char pad_0xad[0xf4]; unsigned unsigned id; RZStr682_006823D0 name; char pad_0xad2[0x6]; Src682_006823D0 *src; Win682_006823D0 *win;
    void SetFileName();
};
#pragma code_seg(".text$006823D0")
void KeyView682_006823D0::SetFileName()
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
// submitted: dv5-a; model claude-fable-5-2
