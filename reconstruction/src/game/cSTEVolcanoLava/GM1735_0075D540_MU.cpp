struct B1735_D540_0075D540 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void add();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void e0_0075D540(); virtual void e1_0075D540(); virtual void e2_0075D540();
    virtual float s31(int);
    bool m745950(int);
};
struct Ent1735_D540_0075D540 { int p; float f; char unknown_0x08[24]; };
extern float DAT_00b0d788_0075D540;
extern const float DAT_00a81054_0061D840_0075D540;
struct C1735_D540_0075D540 {
    char pad_u1[0x14]; B1735_D540_0075D540* b; char pad_u2[0x2c]; Ent1735_D540_0075D540* e; float* f;
    bool IsGoodVertexForPlacingSteam(int i);
};
#pragma code_seg(".text$0075D540")
bool C1735_D540_0075D540::IsGoodVertexForPlacingSteam(int i)
{
    if (f[i] <= DAT_00b0d788_0075D540 || !b->m745950(i))
        return false;
    float d = b->s31(i) - e[i].f;
    return d >= DAT_00a81054_0061D840_0075D540 && d < 2.0f;
}
#pragma code_seg()
