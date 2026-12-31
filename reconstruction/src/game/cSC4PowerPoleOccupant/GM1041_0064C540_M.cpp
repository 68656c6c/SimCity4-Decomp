struct PXf { unsigned char b0, b1; float m[9]; float pos[3]; float scale; };
struct PXO {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void v8(PXf *x); };
struct PTerr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual float v6();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void v17(int x, int z, float *h); };
extern PTerr *DAT_00b43cf4;
struct PPOuter { void SetModelPosition_0064ac70(); void CreateFloor_0064bfd0(); void CreateWalls_0064c470(); };
struct PPO {
    char unknown_0x00[0x98]; float f98, f9c, fa0; char pad_0xa4[0xc0 - 0xa4]; int fc0, fc4;
    char pad_0xc8[0x104 - 0xc8]; float f104; char unknown_0x108[4]; PXO *f10c;
    void SetPosition_0064C540(const float *p);
};
#pragma code_seg(".text$0064C540")
void PPO::SetPosition_0064C540(const float *p)
{
    f98 = p[0];
    f9c = p[1];
    fa0 = p[2];
    PPOuter *o = (PPOuter *)((char *)this - 8);
    o->SetModelPosition_0064ac70();
    float inv = 1.0f / DAT_00b43cf4->v6();
    fc0 = (int)(inv * p[0]);
    fc4 = (int)(inv * p[2]);
    float h[4];
    DAT_00b43cf4->v17(fc0, fc4, h);
    f104 = h[0];
    if (h[1] < h[0]) f104 = h[1];
    if (h[2] < f104) f104 = h[2];
    if (h[3] < f104) f104 = h[3];
    o->CreateFloor_0064bfd0();
    o->CreateWalls_0064c470();
    if (f10c) {
        PXf s;
        s.pos[0] = f98; s.pos[1] = f9c; s.pos[2] = fa0;
        s.m[0] = 1.0f; s.m[3] = 0.0f; s.m[6] = 0.0f;
        s.m[1] = 0.0f; s.m[4] = 1.0f; s.m[7] = 0.0f;
        s.m[2] = 0.0f; s.m[5] = 0.0f; s.m[8] = 1.0f;
        s.scale = 1.0f;
        s.b1 = 1;
        s.b0 = 1;
        f10c->v8(&s);
    }
}
#pragma code_seg()

