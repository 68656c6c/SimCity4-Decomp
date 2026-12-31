struct QF { float f[0x24]; };
struct RF { QF *Get_0046b4a0(); };
struct PF { char unknown_0x00[0xc]; RF *r; char pad_0x10[0x64 - 0x10]; QF *q; };
struct Plane {
    virtual void paaaaa0(); virtual void paaaaa1(); virtual void paaaab0(); virtual void paaaab1();
    virtual void paaaba0(); virtual void paaaba1(); virtual void paaabb0(); virtual void paaabb1();
    virtual void paabaa0(); virtual void paabaa1(); virtual void paabab0(); virtual void paabab1();
    virtual void paabba0(); virtual void paabba1(); virtual void paabbb0(); virtual void paabbb1();
    virtual void pabaaa0(); virtual void pabaaa1(); virtual void pabaab0(); virtual void pabaab1();
    virtual void pababa0(); virtual void pababa1(); virtual void pababb0(); virtual void pababb1();
    virtual void pabbaa0(); virtual void pabbaa1(); virtual void pabbab0(); virtual void pabbab1();
    virtual void pabbba0(); virtual void pabbba1(); virtual void pabbbb0(); virtual void pabbbb1();
    virtual void pbaaaa0(); virtual void pbaaaa1(); virtual void pbaaab0(); virtual void pbaaab1();
    virtual void pbaaba0(); virtual void pbaaba1(); virtual void pbaabb0(); virtual void pbaabb1();
    virtual void pbabaa0(); virtual void pbabaa1(); virtual void pbabab0(); virtual void pbabab1();
    virtual void pbabba0(); virtual void pbabba1(); virtual void pbabbb0(); virtual void pbabbb1();
    virtual void pbbaaa0(); virtual void pbbaaa1(); virtual void pbbaab0(); virtual void pbbaab1();
    virtual void pbbaba0(); virtual void pbbaba1(); virtual void pbbabb0(); virtual void pbbabb1();
    virtual void pbbbaa0(); virtual void pbbbaa1(); virtual void pbbbab0(); virtual void pbbbab1();
    virtual void pbbbba0(); virtual void pbbbba1(); virtual void pbbbbb0(); virtual void pbbbbb1();
    virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108();
    virtual PF *Get();
    char pad_0x4[0x258 - 4];
    float g258;
    char pad_0x25c[0x300 - 0x25c];
    float h[12];
    void Load();
};
#pragma code_seg(".text$004FCCA0")
void Plane::Load()
{
    PF *pp = Get();
    if (!pp) return;
    QF *q = pp->q;
    if (!q) {
        RF *r = pp->r;
        if (!r) return;
        q = r->Get_0046b4a0();
        if (!q) return;
    }
    float v;
    v = q->f[2] * 1000.0f; if (v == 0.0f) v = g258; g258 = v;
    v = q->f[24] * 0.01f; if (v == 0.0f) v = h[0]; h[0] = v;
    v = q->f[30] * 0.01f; if (v == 0.0f) v = h[1]; h[1] = v;
    v = q->f[25] * 0.01f; if (v == 0.0f) v = h[2]; h[2] = v;
    v = q->f[26] * 0.01f; if (v == 0.0f) v = h[3]; h[3] = v;
    v = q->f[27] * 0.01f; if (v == 0.0f) v = h[4]; h[4] = v;
    v = q->f[31] * 0.01f; if (v == 0.0f) v = h[5]; h[5] = v;
    v = q->f[32] * 0.01f; if (v == 0.0f) v = h[6]; h[6] = v;
    v = q->f[33] * 0.01f; if (v == 0.0f) v = h[7]; h[7] = v;
    v = q->f[34] * 0.01f; if (v == 0.0f) v = h[8]; h[8] = v;
    v = q->f[36] * 0.01f; if (v == 0.0f) v = h[9]; h[9] = v;
    v = q->f[28] * 0.01f; if (v == 0.0f) v = h[10]; h[10] = v;
    v = q->f[35] * 0.01f; if (v == 0.0f) v = h[11]; h[11] = v;
}
#pragma code_seg()







