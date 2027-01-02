#include "SC4MessageIDs.h"
struct IU2_005ECFB0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Inst_005ECFB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void Set(float); int* vbp; };
struct Obj_005ECFB0 { virtual bool QI(unsigned, void*); };
struct Model_005ECFB0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual unsigned Count(); virtual void Get(Obj_005ECFB0**, unsigned*); };
struct Msg_005ECFB0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual int Data(); };
struct Sub4_005ECFB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual Model_005ECFB0* GetModel(); };
struct Clock_005ECFB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual float Rate(); };
extern Clock_005ECFB0* DAT_00b43d5c_005ECFB0;
struct Alloc8_005ECFB0 { int idx; void* heap; Obj_005ECFB0* buf[8]; Obj_005ECFB0** FUN_005eccc0(unsigned); };
struct Prop_005ECFB0 { void* vt; Sub4_005ECFB0 sub; bool DoMessage(Msg_005ECFB0*); };
#pragma code_seg(".text$005ECFB0")
bool Prop_005ECFB0::DoMessage(Msg_005ECFB0* msg)
{
    if (msg->Type() != kSC4MessageAnimationTick)
    {
        return true;
    }
    Sub4_005ECFB0* s4 = &sub;
    Model_005ECFB0* m = s4->GetModel();
    if (m)
    {
        m->AddRef();
        unsigned n = m->Count();
        if (n)
        {
            int d = msg->Data();
            Alloc8_005ECFB0 al;
            float nc1 = DAT_00b43d5c_005ECFB0->Rate();
            float f = nc1 * *(float*)&d;
            al.idx = -1;
            al.heap = 0;
            Obj_005ECFB0** arr = al.FUN_005eccc0(n);
            m->Get(arr, &n);
            for (unsigned i = 0; i < n; i++)
            {
                Inst_005ECFB0* in;
                if (arr[i]->QI(0xa818edd8, &in))
                {
                    in->Set(f);
                    char* p = (char*)in + 4;
                    ((IU2_005ECFB0*)(p + (*(int**)p)[1]))->Release();
                }
            }
            if (al.idx != -1 && al.heap)
            {
                operator delete(al.heap);
            }
        }
        m->Release();
    }
    return true;
}
#pragma code_seg()
