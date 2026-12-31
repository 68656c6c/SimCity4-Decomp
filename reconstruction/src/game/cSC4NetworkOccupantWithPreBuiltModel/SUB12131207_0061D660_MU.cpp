#include "cS3DVector3.h"
struct cSC4NetworkOccupantWithPreBuiltModel_D660_0061D660 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual bool HasFlag_0061D660(unsigned f);
        virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
        virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
        virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual unsigned char GetRotation_0061D660(); virtual bool GetFlipped_0061D660();
    virtual void gA0(); virtual void gA1(); virtual void gA2(); virtual void gA3();
    virtual void gB0(); virtual void gB1(); virtual void gB2(); virtual void gB3();
    virtual void gC0(); virtual void gC1(); virtual void gC2(); virtual void gC3();
    virtual void gD0(); virtual void gD1(); virtual void gD2(); virtual void gD3();
    virtual void hA0(); virtual void hA1(); virtual void hA2(); virtual void hA3();
    virtual void hB0(); virtual void hB1(); virtual void hB2(); virtual void hB3();
    virtual void hC0(); virtual void hC1(); virtual void hC2(); virtual void hC3();
    virtual void hD0(); virtual void hD1(); virtual void hD2(); virtual void hD3();
    virtual void vfn_0xe8(); virtual void vfn_0xec(); virtual void vfn_0xf0(); virtual void vfn_0xf4();
    virtual void vfn_0xf8(); virtual void vfn_0xfc(); virtual void vfn_0x100();
    virtual void TransformNode(cS3DVector3 &v);
    char pad_0x4[0x164 - 4];
    int hasOffset;
    float offX, offZ;
    char pad_0x170[0x184 - 0x170];
    float ka0, ka1, ka2;
    float kb0, kb1, kb2;
};
#pragma code_seg(".text$0061D660")
void cSC4NetworkOccupantWithPreBuiltModel_D660_0061D660::TransformNode(cS3DVector3 &v)
{
    unsigned char rot = GetRotation_0061D660();
    bool flip = GetFlipped_0061D660();
    float x, z;
    switch (rot)
    {
    case 0: x = v.x; z = v.z; break;
    case 1: x = -v.z; z = v.x; break;
    case 2: x = -v.x; z = -v.z; break;
    case 3: x = v.z; z = -v.x; break;
    }
    if (flip) x = -x;
    if (hasOffset) { x += offX; z += offZ; }
    float t = HasFlag_0061D660(0x1000000) ? z + x : x - z;
    if (t < 0.0f) v.y += x * ka0 + z * ka1 + ka2;
    else v.y += x * kb0 + z * kb1 + kb2;
}
#pragma code_seg()
