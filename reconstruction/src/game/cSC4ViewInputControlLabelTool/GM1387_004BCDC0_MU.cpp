struct IU_BC_004BCDC0 { virtual bool QI(unsigned, void*); virtual void AddRef(); virtual void Release(); };
struct Base_BC_004BCDC0 { void FUN_005ea080(); };
struct P_BC_004BCDC0 { unsigned m0; unsigned m4; unsigned m8; };
struct ISvc_BC_004BCDC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void f70(IU_BC_004BCDC0**, unsigned, unsigned, IU_BC_004BCDC0*); };
extern ISvc_BC_004BCDC0* DAT_00b43d0c_004BCDC0;
extern char PTR_FUN_00a904fc_004BCDC0[];
extern char PTR_FUN_00a904e4_004BCDC0[];
struct F_BC_004BCDC0 { IU_BC_004BCDC0* FUN_004bcdc0(P_BC_004BCDC0* p); };
__forceinline IU_BC_004BCDC0* Make_BC_004BCDC0(void* m)
{
    ((Base_BC_004BCDC0*)m)->FUN_005ea080();
    ((char**)m)[0] = PTR_FUN_00a904fc_004BCDC0;
    ((char**)m)[1] = PTR_FUN_00a904e4_004BCDC0;
    return (IU_BC_004BCDC0*)m;
}
#pragma code_seg(".text$004BCDC0")
IU_BC_004BCDC0* F_BC_004BCDC0::FUN_004bcdc0(P_BC_004BCDC0* p)
{
    IU_BC_004BCDC0* r = 0;
    IU_BC_004BCDC0* list = 0;
    void* m = operator new(0xc);
    IU_BC_004BCDC0* f = m ? Make_BC_004BCDC0(m) : 0;
    if (f)
        f->AddRef();
    DAT_00b43d0c_004BCDC0->f70(&list, p->m0, p->m8, f);
    if (list)
        list->QI(0x2b3b7d86, &r);
    if (r)
        r->Release();
    IU_BC_004BCDC0* ret = r;
    if (f)
        f->Release();
    if (list)
        list->Release();
    return ret;
}
#pragma code_seg()


