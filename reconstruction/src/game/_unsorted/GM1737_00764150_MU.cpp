void RZSTLFree(void *block);
struct S383c_00764150 { void *vt; char *b, *e, *c; int x; void Ctor_00578390(); ~S383c_00764150() { vt = (void*)0xa80810; if (b) RZSTLFree(b); } };
void __cdecl FUN_005f9ab0_00764150(int a, int b, S383c_00764150 *s);
struct D383c_00764150 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Rel(); virtual void vfn_0x0c(); virtual void M4(S383c_00764150 *s); };
struct SP383_00764150 { D383c_00764150 *p; SP383_00764150() : p(0) {} void **AsPP_00764150() { return (void **)&p; } };
struct C383c_00764150 { virtual bool QI(unsigned id, void **out); };
struct A383c_00764150 {
    virtual void aaaaaaa(); virtual void aaaaaab(); virtual void aaaaaba(); virtual void aaaaabb();
    virtual void aaaabaa(); virtual void aaaabab(); virtual void aaaabba(); virtual void aaaabbb();
    virtual void aaabaaa(); virtual void aaabaab(); virtual void aaababa(); virtual void aaababb();
    virtual void aaabbaa(); virtual void aaabbab(); virtual void aaabbba(); virtual void aaabbbb();
    virtual void aabaaaa(); virtual void aabaaab(); virtual void aabaaba(); virtual void aabaabb();
    virtual void aababaa(); virtual void aababab(); virtual void aababba(); virtual void aababbb();
    virtual void aabbaaa(); virtual void aabbaab(); virtual void aabbaba(); virtual void aabbabb();
    virtual void aabbbaa(); virtual void aabbbab(); virtual void aabbbba(); virtual void aabbbbb();
    virtual void vfn_0x80(); virtual void vfn_0x84();
    virtual C383c_00764150 *G34(int id); };
struct P383c_00764150 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual A383c_00764150 *G3(); };
struct W383c_00764150 { int pad[5]; P383c_00764150 *p; void F(int id, int a2, int a3); };
#pragma code_seg(".text$00764150")
void W383c_00764150::F(int id, int a2, int a3)
{
    A383c_00764150 *a = p->G3();
    if (a) {
        C383c_00764150 *c = a->G34(id);
        if (c) {
            D383c_00764150 *d = 0;
            if (c->QI(0x212cdc1f, (void **)&d)) {
                S383c_00764150 s;
                s.Ctor_00578390();
                FUN_005f9ab0_00764150(a2, a3, &s);
                d->M4(&s);
            }
            if (d) d->Rel();
        }
    }

}
#pragma code_seg()

