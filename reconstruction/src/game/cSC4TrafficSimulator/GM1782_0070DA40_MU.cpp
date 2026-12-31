struct AProp_0070DA40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Init(int a, int b);
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void Set(__int64 v); };
struct AMgr_0070DA40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual AProp_0070DA40 *Create(int t, int f); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual AProp_0070DA40 *Get(int t); };
__forceinline unsigned FRound_0070DA40(float f) { float t = f + 12582912.0f; return *(int *)&t - 0x4b400000; }
struct AObj_0070DA40 {
    char pad_u1[0x728]; AMgr_0070DA40 *mgr; char pad_0x72c[0x744 - 0x72c]; unsigned u744; char pad_0x748[0x75c - 0x748];
    unsigned u75c, u760, u764; char pad_0x768[0xb58 - 0x768]; float fb58; char pad_0xb5c[0xb70 - 0xb5c];
    float fb70, fb74, fb78;
    void Apply();
};
#pragma code_seg(".text$0070DA40")
void AObj_0070DA40::Apply()
{
    __int64 v = FRound_0070DA40((float)u744 * fb58);
    AProp_0070DA40 *p = mgr->Get(3);
    if (!p) {
        p = mgr->Create(3, 0);
        p->Init(0x6a3ff01c, 0x6a8b0cfb);
    }
    p->Set(v);
    p = mgr->Get(4);
    p->Set(FRound_0070DA40((float)u75c * fb70));
    p = mgr->Get(5);
    p->Set(FRound_0070DA40((float)u760 * fb74));
    p = mgr->Get(6);
    p->Set(FRound_0070DA40((float)u764 * fb78));
}
#pragma code_seg()





