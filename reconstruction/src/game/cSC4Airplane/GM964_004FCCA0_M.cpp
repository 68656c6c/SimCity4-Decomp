//@@block 004FCCA0
#define D1(n) virtual void n();
#define D2(n) D1(n##0) D1(n##1)
#define D4(n) D2(n##a) D2(n##b)
#define D8(n) D4(n##a) D4(n##b)
#define D16(n) D8(n##a) D8(n##b)
#define D32(n) D16(n##a) D16(n##b)
struct QF { float f[0x24]; };
struct RF { QF *Get_0046b4a0(); };
struct PF { char pad_0xad[0xc]; RF *r; char pad_0x10[0x64 - 0x10]; QF *q; };
struct Plane {
    D32(pa) D32(pb) D2(pc) D1(pd)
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







