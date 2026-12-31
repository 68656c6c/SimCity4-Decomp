#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern "C" unsigned char PTR_FUN_00a80810_00689A80;
void RZSTLFree(void *block);
void *RZSTLAlloc(unsigned size);
struct Var_00689A80 { void FUN_009166d4(); void FUN_00916670(int); long FUN_00915eb5(); char b[0x14]; };
struct RZ_00689A80 { void* vt; char*b,*e,*c; int ref; };
extern "C" char FUN_00674140_00689A80(int,Var_00689A80*,RZ_00689A80*);
struct Com_00689A80 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char f3(int,unsigned,void*); };
extern "C" Com_00689A80* FUN_0090ddf1_00689A80();
struct DC_00689A80 { V16 V16 V16 V4 V1 V1 V1 virtual void f55(int,int,int); V16 V16 V16 V1 V1 V1 virtual void f107(int,int,int); };
struct H {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void f12(int,int); };
struct Ctx_00689A80 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual DC_00689A80* f3(); virtual void vfn_0x10(); virtual H* f5();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void f12(int,int);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void f16(int);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void f21(int);
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68();
    virtual void f27(RZ_00689A80*,int); virtual void f28(int,int); };
struct Sv_00689A80 { V16 V16 V1 V1 virtual int f34(int,int,int); };
struct Svc_00689A80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(unsigned,unsigned,void*); };
extern "C" Svc_00689A80* FUN_008793ec_00689A80();
struct SvP_00689A80 { bool FUN_004495c0(); };
struct Arg { V64 V4 V4 virtual int f72(); };
struct Self { V4 V4 V4 V1 V1 virtual void f14(DC_00689A80*); V16 V4 V4 V1 V1 virtual int f41_00689A80(int); char pad_u1[0xec]; int af0,af4,af8,afc; struct VV_00689A80 { int* b; int* e; unsigned size() const { return e - b; } int &operator[](unsigned i) { return b[i]; } } v; void FUN_00689a80(Ctx_00689A80** w,Arg* o); };
#pragma code_seg(".text$00689A80")
void Self::FUN_00689a80(Ctx_00689A80** w0,Arg* o)
{
    Ctx_00689A80 **c_776;
    unsigned r;
    Var_00689A80 c_1251;
    Ctx_00689A80 **c_381;
    {
        Ctx_00689A80 **c_594;
        Var_00689A80 c_563;
        Ctx_00689A80 **w;
        {
            Var_00689A80 c_382;
            {
                RZ_00689A80 *a_458;
                H *h;
                Var_00689A80 c_415;
                Ctx_00689A80** c_840 = w0;
                {
                    {
                        Var_00689A80 c_521;
                        if (0 == FUN_0090ddf1_00689A80()->f3(0x59b,0x412ce496,w))
                        {
                            return;
                        }
                        int& sel=*(int*)&w0;
                        sel=0;
                        {
                            RZ_00689A80 s;
                            {
                                Var_00689A80 var;
                                var.FUN_009166d4();
                                s.b=0;
                                s.e=0;
                                s.c=0;
                                {
                                    char* m=(char*)RZSTLAlloc(8);
                                    s.c=m+8;
                                    s.b=m;
                                    s.e=m;
                                    *m=0;
                                }
                                void* *ps_vt = &s.vt;
                                s.vt=&PTR_FUN_00a80810_00689A80;
                                s.ref=0;
                                {
                                    {
                                        DC_00689A80* c_785 = ((*w)->f3());
                                        c_785->f55(0,0,f41_00689A80(0x12));
                                        {
                                            {
                                                (*w)->f21(0);
                                                {
                                                    for (unsigned i = 0; i < v.size(); ++i)
                                                    {
                                                        unsigned val = v[i];
                                                        var.FUN_00916670(val);
                                                        if (val == o->f72())
                                                            sel = i;
                                                        FUN_00674140_00689A80(afc, &var, &s);
                                                        (*w)->f27(&s, -2);
                                                    }
                                                }
                                                f14(c_785);
                                                (*w)->f12(0,af0);
                                            }
                                        }
                                        c_785->f107(0xe0,0xe0,0xe0);
                                    }
                                }
                                {
                                    c_381 = w;
                                    (*c_381)->f16(af4);
                                    (*c_381)->f28(sel,0);
                                    {
                                        H* c_1417 = h;
                                        h = (*c_381)->f5();
                                        sel=0;
                                        {
                                            {
                                                Svc_00689A80* c_494 = FUN_008793ec_00689A80();
                                                if (!(!c_494))
                                                {
                                                    {
                                                        Ctx_00689A80** c_902 = w0;
                                                    }
                                                    {
                                                        c_494->Get(0xc416025c,0x73283c,(&w0));
                                                    }
                                                }
                                            }
                                        }
                                        {
                                            Ctx_00689A80** c_345 = w0;
                                            {
                                                c_594 = w0;
                                                {
                                                    c_776 = w0;
                                                    Ctx_00689A80** c_716 = c_776;
                                                    Ctx_00689A80** c_975 = w0;
                                                    {
                                                        r = (*(Sv_00689A80**)&w0)->f34(0,0,0);
                                                        o = (Arg*)(w0);
                                                        Ctx_00689A80** c_1079 = w0;
                                                        ((SvP_00689A80*)&w0)->FUN_004495c0();
                                                        h->f12(0,r);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                *ps_vt = &PTR_FUN_00a80810_00689A80;
                                if (s.b != 0)
                                {
                                    RZSTLFree(s.b);
                                }
                                Var_00689A80 c_938 = var;
                                Var_00689A80 c_1131 = var;
                                var.FUN_00915eb5();
                            }
                        }
                    }
                    w = c_840;
                }
            }
        }
    }
}
#pragma code_seg()

