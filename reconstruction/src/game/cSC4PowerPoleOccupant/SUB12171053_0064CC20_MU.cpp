// @place 0064CC20 ?StaticInit_0064CC20@@YADXZ
#include <hash_map>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Res_0064CC20 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void* GetProps(); };
struct Rm_0064CC20 { virtual void vfn_0x00(); virtual void AddRef(); virtual void vfn_0x08(); virtual char Find(unsigned*, unsigned, Res_0064CC20**, int, int); };
struct Disp_0064CC20 { V64 V4 V1 virtual void Reg(void*, int); };
struct Svc_0064CC20 { virtual void vfn_0x00(); virtual void AddRef(); };
struct Fw_0064CC20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(unsigned, unsigned, Svc_0064CC20**); };
struct SvcPtr_0064CC20 { Svc_0064CC20* p; char FUN_004495c0(); };
typedef std::hash_map<unsigned long, unsigned long> Map_0064CC20;
struct FVec_0064CC20 {
    float* b; float* e; float* c;
    void FUN_004641b0_0064CC20(float* pos, unsigned n, const float& x);
    unsigned size() const { return e - b; }
    void resize(unsigned n, const float& x = float()) {
        if (n < size()) e = b + n;
        else FUN_004641b0_0064CC20(e, n - size(), x);
    }
    float& operator[](unsigned i) { return b[i]; }
};
struct PackRS_0064CC20 { int PackRenderState_007D2B50(int, int, int, int, int, int, int, int, int, int, int, float, int, int); int _pad_prm[6]; };
extern char DAT_00b46764_0064CC20;
extern char DAT_00b46765_0064CC20;
extern Rm_0064CC20* DAT_00b43ca8_0064CC20;
extern Rm_0064CC20* DAT_00b46768_0064CC20;
extern Disp_0064CC20* DAT_00b43c94_0064CC20;
extern Svc_0064CC20* DAT_00b46758_0064CC20;
extern Map_0064CC20 DAT_00b46784_0064CC20;
extern FVec_0064CC20 DAT_00b46798_0064CC20;
extern PackRS_0064CC20 DAT_00b4677c_0064CC20;
extern int DAT_00b46770_0064CC20;
unsigned char FUN_0064bd80_0064CC20();
Fw_0064CC20* FUN_008793ec_0064CC20();
unsigned InitPowerLineControlVariables_0064A170_0064CC20();
char __cdecl FUN_005ffcc0_0064CC20(void*, unsigned, FVec_0064CC20*);
char __cdecl FUN_005fd4b0_0064CC20(void*, unsigned, int*);

char StaticInit_0064CC20()
{
    if (DAT_00b46764_0064CC20)
        return 1;
    DAT_00b46764_0064CC20 = 1;
    DAT_00b46768_0064CC20 = DAT_00b43ca8_0064CC20;
    if (DAT_00b46768_0064CC20)
        DAT_00b46768_0064CC20->AddRef();
    DAT_00b43c94_0064CC20->Reg(FUN_0064bd80_0064CC20, 0);
    SvcPtr_0064CC20 sp;
    sp.p = 0;
    Fw_0064CC20* fw = FUN_008793ec_0064CC20();
    if (fw)
        fw->Get(0x1ac0e11a, 0xfac0e219, &sp.p);
    DAT_00b46758_0064CC20 = sp.p;
    DAT_00b46758_0064CC20->AddRef();
    InitPowerLineControlVariables_0064A170_0064CC20();
    DAT_00b46784_0064CC20[0xaa9da78e] = 0;
    DAT_00b46784_0064CC20[0xc9af0fcd] = 0;
    DAT_00b46784_0064CC20[0x912220e] = 0;
    DAT_00b46784_0064CC20[0x8080004] = 0;
    DAT_00b46798_0064CC20.resize(5);
    DAT_00b46798_0064CC20[0] = 0.3f;
    DAT_00b46798_0064CC20[1] = 0.3f;
    DAT_00b46798_0064CC20[2] = 0.3f;
    DAT_00b46798_0064CC20[3] = 0.3f;
    DAT_00b46798_0064CC20[4] = 0.3f;
    if (!DAT_00b46765_0064CC20)
    {
        DAT_00b4677c_0064CC20.PackRenderState_007D2B50(1, 1, 1, 1, 0, 1, 0, 3, 4, 5, 4, 0.1f, 1, -1);
        DAT_00b46765_0064CC20 = 1;
    }
    unsigned key[3];
    key[0] = 0x6534284a;
    key[1] = 0xe7e2c2db;
    key[2] = 0xc911e35b;
    Res_0064CC20* res;
    if (DAT_00b43ca8_0064CC20->Find(key, 0xa52160f5, &res, 0, 0))
    {
        void* pr = res->GetProps();
        FUN_005ffcc0_0064CC20(pr, 0xe9ac43e7, &DAT_00b46798_0064CC20);
        FUN_005fd4b0_0064CC20(pr, 0xa2eced8, &DAT_00b46770_0064CC20);
        res->Release();
    }
    sp.FUN_004495c0();
    return 1;
}
