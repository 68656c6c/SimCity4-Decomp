void __cdecl AddRadiusEffect_005e4130_0068BB30(int, int, int, float, float, float, float, int);
struct G370A_0068BB30_0068BB30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int v12();
    virtual int v13();
    virtual float v14();
    virtual void v15_0068BB30(); virtual void v16_0068BB30(); virtual void v17_0068BB30(); virtual void v18_0068BB30();
    virtual void v19(float x, float y, float *l1, float *l0);
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual int v24();
};
struct cSC4AuraSimulator_0068BB30 {
    char unknown_0x00[0x4c]; G370A_0068BB30_0068BB30 *a;
    void AddTransientEffect(float x, float y, float z, float w);
};
#pragma code_seg(".text$0068BB30")
void cSC4AuraSimulator_0068BB30::AddTransientEffect(float x, float y, float z, float w)
{
    float q = z / a->v14();
    float l0, l1;
    a->v19(x, y, &l1, &l0);
    AddRadiusEffect_005e4130_0068BB30(a->v24(), a->v12(), a->v13(), l1, l0, q, w, 0);
}
#pragma code_seg()




