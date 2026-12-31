struct R_0078D0C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void c(); virtual void vfn_0x24();
    virtual bool M(void *s, int z); };
struct X_0078D0C0 { R_0078D0C0 *G_00823710(); };
struct V3_0078D0C0 { char *a, *b, *c; void Range_00407fa0(const char *f, const char *l, void *al); };
struct Str_0078D0C0 { unsigned vp; V3_0078D0C0 v; int rc; };
extern char DAT_00ab55b4[];
extern char DAT_00ab55b7[];
void RZSTLFree(void *block);
#pragma code_seg(".text$0078D0C0")
bool __stdcall TestURL_0078D0C0(X_0078D0C0 *x)
{
    Str_0078D0C0 s;
    s.v.a = 0; s.v.b = 0; s.v.c = 0;
    s.v.Range_00407fa0(DAT_00ab55b4, DAT_00ab55b7, &x);
    s.vp = 0xa80810;
    s.rc = 0;
    R_0078D0C0 *o = x->G_00823710();
    bool r = o->M(&s, 0);
    s.vp = 0xa80810;
    if (s.v.a) RZSTLFree(s.v.a);
    return r;
}
#pragma code_seg()
