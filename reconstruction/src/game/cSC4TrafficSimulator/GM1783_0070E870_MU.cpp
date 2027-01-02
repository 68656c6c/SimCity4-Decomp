#include "cS3DVector3.h"
struct Grid7_0070E870 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual short At(int,int); };
struct Mgr15_0070E870 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual Grid7_0070E870* GetGrid(); };
struct Sim32_0070E870 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual Mgr15_0070E870* Get(int); };
extern Sim32_0070E870* DAT_00b43d68_0070E870;
struct I3_70E870_0070E870 { int a, b, c; };
struct C70E870_0070E870 { char unknown_0x00[0xce8]; cS3DVector3 m; float GetBackgroundTraffic(int x,int z); };
#pragma code_seg(".text$0070E870")
float C70E870_0070E870::GetBackgroundTraffic(int x,int z)
{
  Sim32_0070E870* s = DAT_00b43d68_0070E870;
  I3_70E870_0070E870 v;
  v.a = s->Get(0x1010)->GetGrid()->At(x,z);
  v.a += s->Get(0x1020)->GetGrid()->At(x,z);
  v.a += s->Get(0x1030)->GetGrid()->At(x,z);
  v.b = s->Get(0x3110)->GetGrid()->At(x,z);
  v.b += s->Get(0x3120)->GetGrid()->At(x,z);
  v.b += s->Get(0x3130)->GetGrid()->At(x,z);
  v.b += s->Get(0x3320)->GetGrid()->At(x,z);
  v.b += s->Get(0x3330)->GetGrid()->At(x,z);
  v.c = s->Get(0x4100)->GetGrid()->At(x,z);
  v.c += s->Get(0x4200)->GetGrid()->At(x,z);
  v.c += s->Get(0x4300)->GetGrid()->At(x,z);
  v.c += s->Get(0x4400)->GetGrid()->At(x,z);
  float r = v.a * m.x;
  r += v.b * m.y;
  r += v.c * m.z;
  return r;
}
#pragma code_seg()




