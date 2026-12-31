struct G124B_00493340 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool M10(int x); };
struct G124O_00493340 {
    virtual void a0(); virtual void AddRef(); virtual void Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void M2C();
};
struct G124A_00493340 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual G124O_00493340 *Get();
};
struct G124_00493340 {
    char unknown_0x00[0x50]; char flag; char pad_0x51[0x60 - 0x51]; G124B_00493340 *b;
    void F492440(G124A_00493340 *a, int x, int z);
    bool Do(G124A_00493340 *a, int x);
};
#pragma code_seg(".text$00493340")
bool G124_00493340::Do(G124A_00493340 *a, int x)
{
    if (!flag) {
        if (b->M10(x))
            F492440(a, x, 0);
    }
    G124O_00493340 *o = a->Get();
    if (o) {
        o->AddRef();
        o->M2C();
        o->Release();
    }
    return true;
}
#pragma code_seg()
