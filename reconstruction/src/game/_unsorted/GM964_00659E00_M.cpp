//@@block 00659E00
struct V { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void f8(float *p); };
struct B {
    int pad0; V v;
    void F(float *p, float *q);
};
#define G(a, y) \
    if (F[(a)/4] < p[0]) p[0] = F[(a)/4]; \
    if (F[(a)/4+1] < p[1]) p[1] = F[(a)/4+1]; \
    if (F[(a)/4+2] < p[2]) p[2] = F[(a)/4+2]; \
    if (F[(a)/4] > q[0]) q[0] = F[(a)/4]; \
    if (F[(y)/4] > q[1]) q[1] = F[(y)/4]; \
    if (F[(a)/4+2] > q[2]) q[2] = F[(a)/4+2];
#pragma code_seg(".text$00659E00")
void B::F(float *p, float *q) {
    v.f8(p);
    v.f8(q);
    float *F = (float *)this;
    G(0x9c, 0x24c)
    G(0xb4, 0x250)
    G(0xcc, 0x254)
    G(0xe4, 0x258)
}
#pragma code_seg()






