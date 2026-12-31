#include <map>
#include "cS3DVector3.h"
struct Info14_006B0980 { char pad[0x30]; float f30; float f34; };
struct Rng14_006B0980 { double Uniform(); };
struct Flora14_006B0980 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual bool CanPlace_006B0980(unsigned type, float x, float z, int f);
    virtual void vfn_0x40();
    virtual void Place_006B0980(unsigned type, cS3DVector3* p, unsigned char f);
    char pad[0x84];
    Rng14_006B0980 rng;
    float GetScore_006B0980(unsigned type, float x, float z);
    bool DropSeed(unsigned type, float x, float z);
};
typedef std::map<int, Info14_006B0980*> InfoMap_006B0980;
extern InfoMap_006B0980 DAT_00b49050_006B0980;
#pragma code_seg(".text$006B0980")
bool Flora14_006B0980::DropSeed(unsigned type, float x, float z)
{
    bool r = false;
    if (CanPlace_006B0980(type, x, z, 0))
    {
        InfoMap_006B0980::iterator it = DAT_00b49050_006B0980.find(type);
        Info14_006B0980* info = it != DAT_00b49050_006B0980.end() ? (*it).second : 0;
        float s = GetScore_006B0980(type, x, z);
        float t = info->f30;
        if (s >= t)
        {
            float w = info->f34;
            if ((s - t) * rng.Uniform() < (1.0f - t) * w)
            {
                cS3DVector3 p;
                p.x = x;
                p.y = 0.0f;
                p.z = z;
                Place_006B0980(type, &p, 0);
                r = true;
            }
        }
    }
    return r;
}
#pragma code_seg()
