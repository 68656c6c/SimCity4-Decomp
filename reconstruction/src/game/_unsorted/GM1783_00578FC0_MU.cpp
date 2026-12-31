#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct G5C_00578FC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void f2c(); };
struct GCEC_00578FC0 { V16 V16 V16 V16 V16 V16 V4 V4 virtual void f1a0(); };
struct Prm_00578FC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int f14(); };
struct Msg_00578FC0 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void f14(unsigned);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void f2c(int);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void f40(int);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void f54(int);
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void f68(int);
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void f84(Prm_00578FC0 *);
};
struct MsgMem_00578FC0 { Msg_00578FC0 *Ctor_009134d6(); };
void *FUN_009133da_00578FC0(int);
struct Mgr_00578FC0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void f10(Msg_00578FC0 *, int); };
extern G5C_00578FC0 *DAT_00b43d5c_00578FC0;
extern GCEC_00578FC0 *DAT_00b43cec_00578FC0;
extern Mgr_00578FC0 *DAT_00b43ccc_00578FC0;
struct Outer578_00578FC0 { void FUN_00578f10(); };
struct S578_00578FC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void f30(Prm_00578FC0 *, int *, int *);
    char unknown_0x04[0x3c];
    int cnt;
    void DisasterHasBegun(Prm_00578FC0 *p);
};
#pragma code_seg(".text$00578FC0")
void S578_00578FC0::DisasterHasBegun(Prm_00578FC0 *p)
{
    if (++cnt == 1)
    {
        if (DAT_00b43d5c_00578FC0)
            DAT_00b43d5c_00578FC0->f2c();
        ((Outer578_00578FC0 *)((char *)this - 8))->FUN_00578f10();
        if (DAT_00b43cec_00578FC0)
            DAT_00b43cec_00578FC0->f1a0();
    }
    int a = 0;
    int b = 0;
    f30(p, &a, &b);
    Mgr_00578FC0 *m = DAT_00b43ccc_00578FC0;
    if (m)
    {
        void *mem = FUN_009133da_00578FC0(0x2c);
        Msg_00578FC0 *msg = mem ? ((MsgMem_00578FC0 *)mem)->Ctor_009134d6() : 0;
        msg->AddRef();
        msg->f14(0xca1b1e64);
        msg->f2c(cnt);
        msg->f40(a);
        msg->f54(b);
        msg->f68(p->f14());
        msg->f84(p);
        m->f10(msg, 0);
        msg->Release();
    }
}
#pragma code_seg()
