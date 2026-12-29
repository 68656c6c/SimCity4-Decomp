//@@block 005EE6D0
struct G177_V3_005EE6D0_005EE6D0 { float x, y, z; int _pad_prm[6]; };
struct G177_I_005EE6D0_005EE6D0 {
    virtual void v0_005EE6D0(); virtual void v1_005EE6D0(); virtual void v2_005EE6D0(); virtual void v3(); virtual void v4();
    virtual void v5_005EE6D0(); virtual void v6_005EE6D0(); virtual void v7_005EE6D0(); virtual void v8_005EE6D0(); virtual void v9_005EE6D0();
    virtual void v10_005EE6D0(); virtual void v11_005EE6D0(); virtual void v12_005EE6D0();
    virtual void M34(int a, G177_V3_005EE6D0_005EE6D0 *v);
    virtual void M38(int a, G177_V3_005EE6D0_005EE6D0 *v);
};
struct P2_6D0_005EE6D0 { float x, z; void Set(const float &a, const float &b) { x = a; z = b; } };
struct G177_D_005EE6D0_005EE6D0 {
    char pad_0xad[0x34];
    float f34, f38, f3c, f40, f44, f48;
    char pad_0x4c[0x60 - 0x4c];
    int f60;
    char pad_0x64[0x70 - 0x64];
    int f70;
    P2_6D0_005EE6D0 f74;
    char pad_0x7c[0x90 - 0x7c];
    G177_I_005EE6D0_005EE6D0 *f90;
    void SetPosition(const G177_V3_005EE6D0_005EE6D0 *p);
};
#pragma code_seg(".text$005EE6D0")
void G177_D_005EE6D0_005EE6D0::SetPosition(const G177_V3_005EE6D0_005EE6D0 *p)
{
    f74.Set(p->x, p->z);
    float hx = (f40 - f34) * 0.5f;
    float hy = f44 - f38;
    float hz = 0.5f * (f48 - f3c);
    f34 = p->x - hx;
    f40 = hx + p->x;
    f38 = p->y;
    f44 = hy + p->y;
    f3c = p->z - hz;
    f48 = hz + p->z;
    G177_I_005EE6D0_005EE6D0 *& pm_f90 = f90;
    if (pm_f90)
    {
        {
            G177_V3_005EE6D0_005EE6D0 v;
            v.x = 0;
            v.y = 0;
            pm_f90->M38(f60, &v);
            v.x = f74.x;
            v.y = f74.z;
            v.z = *(float *)&f70;
            pm_f90->M34(f60, &v);
        }
    }
}
#pragma code_seg()
