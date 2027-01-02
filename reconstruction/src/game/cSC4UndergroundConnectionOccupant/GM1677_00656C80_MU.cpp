#include "cS3DVector3.h"
#include "gzcom.h"
#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Occ_00656C80 : cIGZUnknown { V16 V16 V16 V4 V4 virtual void GetCell(int*, int*); V16 V4 V4 V4 V1 virtual void Highlight(int); };
struct Msg_00656C80 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual void* GetData1();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void* GetData2(); };
struct MD_00656C80 { int a; int b; };
struct MS {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void Unreg(void*, int, int); };
extern MS* g_ms_00656C80;
struct OuterV_00656C80 { V4 virtual void Upd_00656C80(); V1 V1 V1 virtual void GetPos_00656C80(cS3DVector3*); V16 V16 V1 V1 virtual void Rebuild_00656C80(); virtual bool GetOcc_00656C80(void*, Occ_00656C80**); char unknown_0x04[0x2e]; };
struct MsgBase_00656C80 { virtual bool DoMessage(Msg_00656C80*); };
struct UCO_00656C80 : OuterV_00656C80, MsgBase_00656C80 {
  char pad_0x38[0xc8 - 0x38]; Occ_00656C80* f94; cIGZUnknown* f98;
  char pad_0xd0[0x150 - 0xd0]; int cx, cz;
  char pad_0x158[0x174 - 0x158]; float h; int pad4; bool dirty;
  bool DoMessage(Msg_00656C80*);
  void ModelStateChanged_00656C80();
  void CreateGeometry_00656C80();
};
#pragma code_seg(".text$00656C80")
bool UCO_00656C80::DoMessage(Msg_00656C80* m)
{
    unsigned t = m->GetType(); Occ_00656C80 *o = 0;
    MD_00656C80 *a;
    {
        switch (t)
        {
            case kSC4MessageRemoveUndergroundOccupant:
            {
                void* d = m->GetData1();
                if (d && GetOcc_00656C80(d, &o))
                {
                    if (o == f94)
                    {
                        f94->Release();
                        f94 = 0;
                        dirty = true;
                        cS3DVector3 p;
                        GetPos_00656C80(&p);
                        h = p.y - 15.0f;
                    }
                    o->Release();
                    return true;
                }
                break;
            }
            case kSC4MessageInsertUndergroundOccupant:
            {
                void* d = m->GetData1();
                if (d && GetOcc_00656C80(d, &o))
                {
                    int x, z;
                    o->GetCell(&x, &z);
                    if (cx == x && cz == z)
                    {
                        Occ_00656C80 *& pm_f94 = f94;
                        if (pm_f94)
                        {
                            pm_f94->Release();
                        }
                        f94 = o;
                        o->AddRef();
                        ModelStateChanged_00656C80();
                    }
                    o->Release();
                    return true;
                }
                if (d == (void*)this && f94)
                {
                    f94->Highlight(1);
                    return true;
                }
                break;
            }
            case kSC4MessageRemoveBuildingOccupant:
            {
                {
                    void* d = m->GetData1();
                    if (d && d == f98)
                    {
                        f98->Release();
                        f98 = 0;
                        g_ms_00656C80->Unreg(this, 0, 0);
                        Rebuild_00656C80();
                        Upd_00656C80();
                        return true;
                    }
                }
                break;
            }
            case kSC4MessageViewZRChange3:
            {
                a = (MD_00656C80*)m->GetData1();
                MD_00656C80* b = (MD_00656C80*)m->GetData2();
                if (a->b != b->b)
                {
                    CreateGeometry_00656C80();
                }
                break;
            }
        }

    }
    return true;
}
#pragma code_seg()



