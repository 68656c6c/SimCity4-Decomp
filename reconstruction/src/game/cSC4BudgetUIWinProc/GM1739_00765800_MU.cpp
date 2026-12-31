void RZSTLFree(void *block);
struct S383a_00765800 { void *vt; char *b, *e, *c; int x; void Ctor_00578390(); ~S383a_00765800() { vt = (void*)0xa80810; if (b) RZSTLFree(b); } };
void __cdecl FUN_005f9ab0_00765800(int a, int b, S383a_00765800 *s);
struct D383a_00765800 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Rel(); virtual void vfn_0x0c(); virtual void M4(S383a_00765800 *s); };
struct C383a_00765800 { virtual bool QI(unsigned id, void **out); };
struct B383a_00765800 {
    virtual void baaaaaa(); virtual void baaaaab(); virtual void baaaaba(); virtual void baaaabb();
    virtual void baaabaa(); virtual void baaabab(); virtual void baaabba(); virtual void baaabbb();
    virtual void baabaaa(); virtual void baabaab(); virtual void baababa(); virtual void baababb();
    virtual void baabbaa(); virtual void baabbab(); virtual void baabbba(); virtual void baabbbb();
    virtual void babaaaa(); virtual void babaaab(); virtual void babaaba(); virtual void babaabb();
    virtual void bababaa(); virtual void bababab(); virtual void bababba(); virtual void bababbb();
    virtual void babbaaa(); virtual void babbaab(); virtual void babbaba(); virtual void babbabb();
    virtual void babbbaa(); virtual void babbbab(); virtual void babbbba(); virtual void babbbbb();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
    virtual C383a_00765800 *G35(int id); };
struct A383a_00765800 {
    virtual void aaaaa(); virtual void aaaab(); virtual void aaaba(); virtual void aaabb();
    virtual void aabaa(); virtual void aabab(); virtual void aabba(); virtual void aabbb();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual B383a_00765800 *G11(); };
struct P383a_00765800 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual A383a_00765800 *G3(); };
struct W383a_00765800 { int pad[4]; P383a_00765800 *p; void F(int id, int a2, int a3); };
#pragma code_seg(".text$00765800")
void W383a_00765800::F(int id, int a2, int a3)
{
    B383a_00765800 *b = p->G3()->G11();
    if (b) {
        C383a_00765800 *c = b->G35(id);
        if (c) {
            D383a_00765800 *d = 0;
            if (c->QI(0x212cdc1f, (void**)&d)) {
                S383a_00765800 s;
                s.Ctor_00578390();
                FUN_005f9ab0_00765800(a2, a3, &s);
                d->M4(&s);
            }
            if (d) d->Rel();
        }
    }
}
#pragma code_seg()

