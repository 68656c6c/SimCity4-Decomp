#include <deque>
#include "cS3DVector3.h"
typedef unsigned int u32_005329B0;
struct IUnk9B0_005329B0 { virtual int QI_005329B0(u32_005329B0, void**); virtual int AddRef(); virtual int Release(); };
struct IOcc9B0_005329B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual bool HasFlag(u32_005329B0); };
struct ONode9B0_005329B0 { IOcc9B0_005329B0* occ; char unknown_0x04[0x50]; ONode9B0_005329B0* next; };
struct IGrid9B0_005329B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual ONode9B0_005329B0* GetAt(u32_005329B0, u32_005329B0); };
extern IGrid9B0_005329B0* g_grid9B0_005329B0;
struct Cell9B0_005329B0 { unsigned char x, z, k; };
struct Veh9B0_005329B0 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
  virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
  virtual void vfn_0x70(); virtual void vfn_0x74();
  virtual void A(u32_005329B0, int);
  virtual bool B(u32_005329B0);
  virtual void vfn_0x80();
  virtual void C(float, int);
  char pad_u1[0x228];
  std::deque<Cell9B0_005329B0> route;
  char pad_u2[0x64];
  cS3DVector3 pos;
  IUnk9B0_005329B0* obj;
  void BaseSet_005329B0(cS3DVector3*, IUnk9B0_005329B0*);
  void AppendRoute_005329B0(u32_005329B0, u32_005329B0, cS3DVector3*);
  void HandleDispatched(cS3DVector3* p, IUnk9B0_005329B0* o);
};
#pragma code_seg(".text$005329B0")
void Veh9B0_005329B0::HandleDispatched(cS3DVector3* p, IUnk9B0_005329B0* o)
{
    BaseSet_005329B0(p, o);
    pos = *p;
    if (B(0x400))
    {
        A(0x400, 0);
        C(1.0, 0);
    }
    if (o || !obj)
    {
        if (obj)
        {
            obj->Release();
        }
        obj = o;
        if (o)
        {
            o->AddRef();
        }
    }
    if (!route.empty())
    {
        const Cell9B0_005329B0& b = route.back();
        if (g_grid9B0_005329B0)
        {
            for (ONode9B0_005329B0* n = g_grid9B0_005329B0->GetAt(b.x, b.z); n; n = n->next)
            {
                if (n->occ->HasFlag(0x304))
                {
                    AppendRoute_005329B0(b.x, b.z, p);
                    return;
                }
            }
        }
    }
}
#pragma code_seg()
