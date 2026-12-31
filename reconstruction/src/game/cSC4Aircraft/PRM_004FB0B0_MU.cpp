#include "cS3DVector3.h"
struct Ter_4fb_004FB0B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual bool IsValid(float, float); virtual void vfn_0x30(); virtual float H(float, float);
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual float Def(); virtual float W(float, float);
};
struct Occ_4fb_004FB0B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual unsigned Flags(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual float Alt(); };
struct OM_4fb_004FB0B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Occ_4fb_004FB0B0* Get(const cS3DVector3*); };
extern Ter_4fb_004FB0B0* DAT_00b43cf4_004FB0B0;
extern OM_4fb_004FB0B0* DAT_00b43d08_004FB0B0;
__forceinline const float& Max_4fb_004FB0B0(const float& a, const float& b) { return a < b ? b : a; }
struct Air_4fb_004FB0B0 { float GetAltitude(const cS3DVector3* p); };
#pragma code_seg(".text$004FB0B0")
float Air_4fb_004FB0B0::GetAltitude(const cS3DVector3* p)
{
    Occ_4fb_004FB0B0 *c_221;
    float a_45;
    float h;
    Ter_4fb_004FB0B0* t = DAT_00b43cf4_004FB0B0;
    {
        OM_4fb_004FB0B0 *c_156;
        float a_680;
        a_680 = p->z;
        float a_718 = (p->x);
        if (0 != t->IsValid(a_718, a_680) == 0)
        {
            return t->Def();
        }
        {
            Occ_4fb_004FB0B0 *o;
            OM_4fb_004FB0B0 *c_123;
            float a_201 = (p->z);
            float a_588 = (p->x);
            h = t->H(a_588, a_201);
            {
                float a_11 = p->z;
                {
                    a_45 = p->x;
                    {
                        float w = t->W(a_45, a_11);
                        OM_4fb_004FB0B0 *c_57;
                        {
                            float r = Max_4fb_004FB0B0(h, w);
                            {
                                c_156 = DAT_00b43d08_004FB0B0;
                                c_123 = c_156;
                                c_57 = c_123;
                                Occ_4fb_004FB0B0* c_428 = o;
                                Occ_4fb_004FB0B0* c_639 = o;
                                Occ_4fb_004FB0B0 *o_s1 = c_57->Get(p);
                                c_221 = o_s1;
                                if ((c_221))
                                {
                                    if (((c_221->Flags() & 1)))
                                    {
                                        return c_221->Alt();
                                    }
                                }
                            }
                            return r;
                        }
                    }
                }
            }
        }
    }
}
#pragma code_seg()
