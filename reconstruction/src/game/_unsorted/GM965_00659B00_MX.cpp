//@@block 00659B00
struct V_659B { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void f8(float *p);
 void GetBoundingBox(float *p, float *q); };
#define G(a, y) \
    if (GetBoundingBox[(a)/4] < p[0]) p[0] = GetBoundingBox[(a)/4]; \
    if (GetBoundingBox[(a)/4+1] < p[1]) p[1] = GetBoundingBox[(a)/4+1]; \
    if (GetBoundingBox[(a)/4+2] < p[2]) p[2] = GetBoundingBox[(a)/4+2]; \
    if (GetBoundingBox[(a)/4] > q[0]) q[0] = GetBoundingBox[(a)/4]; \
    if (GetBoundingBox[(y)/4] > q[1]) q[1] = GetBoundingBox[(y)/4]; \
    if (GetBoundingBox[(a)/4+2] > q[2]) q[2] = GetBoundingBox[(a)/4+2];
#pragma code_seg(".text$00659B00")
void V_659B::GetBoundingBox(float *p, float *q) {
    f8(p);
    f8(q);
    float *GetBoundingBox = (float *)this;
    G(0x98, 0x248)
    G(0xb0, 0x24c)
    G(0xc8, 0x250)
    G(0xe0, 0x254)
}
#pragma code_seg()






