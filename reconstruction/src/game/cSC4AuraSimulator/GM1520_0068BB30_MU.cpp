//@@block 0068BB30
#define V4_0068BB30(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define V16(p) V4_0068BB30(p##a) V4_0068BB30(p##b) V4_0068BB30(p##c) V4_0068BB30(p##d)
void __cdecl AddRadiusEffect_005e4130_0068BB30(int, int, int, float, float, float, float, int);
struct G370A_0068BB30_0068BB30 {
    V4_0068BB30(a) V4_0068BB30(b) V4_0068BB30(c)
    virtual int v12();
    virtual int v13();
    virtual float v14();
    virtual void v15_0068BB30(); virtual void v16_0068BB30(); virtual void v17_0068BB30(); virtual void v18_0068BB30();
    virtual void v19(float x, float y, float *l1, float *l0);
    V4_0068BB30(d)
    virtual int v24();
};
struct cSC4AuraSimulator_0068BB30 {
    char pad_0xad[0x4c]; G370A_0068BB30_0068BB30 *a;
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




