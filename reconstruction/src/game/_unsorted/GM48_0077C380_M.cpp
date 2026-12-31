struct R_0077C380 { virtual void s0(); virtual void s1(); virtual void Release(); };
struct E_0077C380 { char unknown_0x00[0x10]; R_0077C380 *p; int x; };
void RZSTLFree(void *block);
struct C_0077C380 {
    E_0077C380 *b, *e;
    void M();
};
#pragma code_seg(".text$0077C380")
void C_0077C380::M()
{
    E_0077C380 *i = b;
    E_0077C380 *q = e;
    for (; i != q; ++i) {
        R_0077C380 *x = i->p;
        if (x) x->Release();
    }
    if (b) RZSTLFree(b);
}
#pragma code_seg()
