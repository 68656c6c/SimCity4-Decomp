void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_007EAB60 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct Gv_007EAB60 {
    virtual void aP0(); virtual void aP1(); virtual void aP2(); virtual void aP3();
    virtual void aQ0(); virtual void aQ1(); virtual void aQ2(); virtual void aQ3();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void V12(Str_007EAB60 *); };
extern Gv_007EAB60 *Glob_00B43CEC;
void __cdecl Fn_009AFD9D(int a, int b, Str_007EAB60 *s);
struct T_007EAB60 { char unknown_0x00[0x18c]; int f; void F(); };
#pragma code_seg(".text$007EAB60")
void T_007EAB60::F()
{
    Gv_007EAB60 *g = Glob_00B43CEC;
    Str_007EAB60 s; SINIT(s);
    g->V12(&s);
    Fn_009AFD9D(f, 2, &s);
    SFREE(s);
}
#pragma code_seg()
