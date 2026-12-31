struct G1748U_763FD0_00763FD0 { virtual void QI_00763FD0(); virtual void AddRef(); virtual void Release(); };
struct G1748Y_763FD0_00763FD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void Set(void *x); };
struct G1748X_763FD0_00763FD0 { virtual void x0(); virtual void x1(); virtual void x2(); virtual void x3_00763FD0(); virtual void x4_00763FD0(); virtual void x5_00763FD0(); virtual G1748Y_763FD0_00763FD0 *GetY(); };
struct G1748M_763FD0_00763FD0 { virtual void QI_00763FD0(); virtual void AddRef(); virtual void Release(); virtual G1748X_763FD0_00763FD0 *GetX(); };
template<class T> inline void Rel1748_00763FD0(T *&p) { if (p) { T *t = p; p = 0; t->Release(); } }
struct G1748C_763FD0_00763FD0 : G1748U_763FD0_00763FD0 {
    int pad[4];
    G1748M_763FD0_00763FD0 *m14;
    G1748M_763FD0_00763FD0 *m18;
    void Shutdown();
};
#pragma code_seg(".text$00763FD0")
void G1748C_763FD0_00763FD0::Shutdown()
{
    AddRef();
    G1748Y_763FD0_00763FD0 *y = m14->GetX()->GetY();
    if (y)
        y->Set(m14->GetX());
    Rel1748_00763FD0(m18);
    Rel1748_00763FD0(m14);
    Release();
}
#pragma code_seg()
