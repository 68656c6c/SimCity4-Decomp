void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str_004A5120 { void *vt; char *b, *e, *c; int z; };
#define SINIT(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)RZSTLAlloc(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE(s) s.vt = (void *)0xa80810; if (s.b) RZSTLFree(s.b);
struct P_004A5120 { virtual void vfn_0x00(); virtual void V1(); virtual void V2();
    virtual void vfn_0x0c(); virtual void bP_004A51200(); virtual void bP_004A51201(); virtual void bP_004A51202();
    virtual void bP_004A51203(); virtual void bQ0(); virtual void bQ1(); virtual void bQ2();
    virtual void bQ3(); virtual void c0(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void V31(Str_004A5120 *); };
void __cdecl Fn_0091A1A6(Str_004A5120 *s);
struct cSC4Region_004A5120 {
    virtual void aP_004A51200(); virtual void aP_004A51201(); virtual void aP_004A51202(); virtual void aP_004A51203();
    virtual void aQ0(); virtual void aQ1(); virtual void aQ2(); virtual void aQ3();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void c0();
    virtual void V13(P_004A5120 **); void DeleteCity(P_004A5120 **a); };
#pragma code_seg(".text$004A5120")
void cSC4Region_004A5120::DeleteCity(P_004A5120 **a)
{
    P_004A5120 *p = *(P_004A5120 **)*a;
    if (p) p->V1();
    Str_004A5120 s; SINIT(s);
    p->V31(&s);
    V13(a);
    Fn_0091A1A6(&s);
    SFREE(s);
    p->V2();
}
#pragma code_seg()
