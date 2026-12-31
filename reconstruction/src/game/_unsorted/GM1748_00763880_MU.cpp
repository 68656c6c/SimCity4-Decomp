struct G1748U_763880_00763880 { virtual void QI_00763880(); virtual void AddRef(); virtual void Release(); };
struct G1748Y_763880_00763880 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void Set(void *x); };
struct G1748X_763880_00763880 { virtual void x0(); virtual void x1(); virtual void x2(); virtual void x3_00763880(); virtual void x4_00763880(); virtual void x5_00763880(); virtual G1748Y_763880_00763880 *GetY(); };
struct G1748M_763880_00763880 { virtual void QI_00763880(); virtual void AddRef(); virtual void Release(); virtual G1748X_763880_00763880 *GetX(); };
template<class T> inline void Rel1748_00763880(T *&p) { if (p) { T *t = p; p = 0; t->Release(); } }
struct G1748C_763880_00763880 : G1748U_763880_00763880 {
    int pad[3];
    G1748M_763880_00763880 *m10;
    G1748M_763880_00763880 *m14;
    void Shutdown();
};
#pragma code_seg(".text$00763880")
void G1748C_763880_00763880::Shutdown()
{
    AddRef();
    G1748Y_763880_00763880 *y = m10->GetX()->GetY();
    if (y)
        y->Set(m10->GetX());
    Rel1748_00763880(m10);
    Rel1748_00763880(m14);
    Release();
}
#pragma code_seg()
