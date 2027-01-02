#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct RC_4DA_004DA6C0 { virtual void q(); virtual void AddRef(); virtual void Release(); };
struct V3D_4DA_004DA6C0 { V4 V1 V1 virtual float s6(); V16 V16 V16 V4 V4 V1 V1 V1 virtual RC_4DA_004DA6C0 *s66(); };
struct Svc_4DA_004DA6C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(void *, unsigned); };
struct Tex_4DA_004DA6C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void s7(const char *, void *); };
struct SP_4DA_004DA6C0 { RC_4DA_004DA6C0 *p; operator RC_4DA_004DA6C0*() const { return p; } void Reset() { if (p) { RC_4DA_004DA6C0 *t = p; p = 0; t->Release(); } } };
struct Grid_4DA_004DA6C0 { int x; void Init_005fb340(); };
struct Zone_4DA_004DA6C0 {
    void *vt; bool inited; char pad_0x5[0x28 - 5];
    int f28; RC_4DA_004DA6C0 *f2c; RC_4DA_004DA6C0 *f30; RC_4DA_004DA6C0 *f34; RC_4DA_004DA6C0 *f38;
    char pad_0x3c[0x6c - 0x3c]; float f6c; char pad_0x70[0x90 - 0x70];
    Grid_4DA_004DA6C0 grid; SP_4DA_004DA6C0 f94;
    char Base_005fb1d0_004DA6C0();
    bool Init();
};
extern V3D_4DA_004DA6C0 *DAT_00b43cf4_004DA6C0;
extern RC_4DA_004DA6C0 *DAT_00b43d14_004DA6C0;
extern RC_4DA_004DA6C0 *DAT_00b43d08_004DA6C0;
extern Svc_4DA_004DA6C0 *DAT_00b43ccc_004DA6C0;
extern Tex_4DA_004DA6C0 *DAT_00b43d1c_004DA6C0;
extern RC_4DA_004DA6C0 *DAT_00b43cb8_004DA6C0;
#pragma code_seg(".text$004DA6C0")
bool Zone_4DA_004DA6C0::Init()
{
    if (!inited)
    {
        Base_005fb1d0_004DA6C0();
        V3D_4DA_004DA6C0 *v = DAT_00b43cf4_004DA6C0;
        if (v)
        {
            f6c = v->s6();
            RC_4DA_004DA6C0 *r = v->s66();
            f2c = r;
            if (r)
            {
                r->AddRef();
            }
        }
        grid.Init_005fb340();
        if (!f30)
        {
            f30 = DAT_00b43d14_004DA6C0;
            f30->AddRef();
        }
        if (!f34)
        {
            f34 = DAT_00b43d08_004DA6C0;
            f34->AddRef();
        }
        if (DAT_00b43ccc_004DA6C0)
        {
            DAT_00b43ccc_004DA6C0->s5(&f28, kSC4MessageToggleTerrainGridDisplay);
        }
        if ((RC_4DA_004DA6C0*)f94 == 0)
        {
            Tex_4DA_004DA6C0 *t;
            t = DAT_00b43d1c_004DA6C0; f94.Reset();
            t->s7("local_tile_outline", &f94.p);
        }
        RC_4DA_004DA6C0 * c_598 = DAT_00b43cb8_004DA6C0;
        if (c_598)
        {
            f38 = c_598;
            f38->AddRef();
        }
    }
    return true;
}
#pragma code_seg()





