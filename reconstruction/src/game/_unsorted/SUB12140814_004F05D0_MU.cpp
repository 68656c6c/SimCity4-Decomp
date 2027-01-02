// 004F05D0 C4f_004F05D0::DoMessage: pos is a float vector built by a 3-float ctor straight from the global float (gives the mov ecx,eax; mov edx,eax copies)
#include "cS3DVector3.h"
#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Unk_004F05D0 { virtual char QI(unsigned, void *); virtual int AddRef(); virtual int Release(); };
struct Win : Unk_004F05D0 {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void SetPos(cS3DVector3 *p); };
struct Msg_004F05D0 : Unk_004F05D0 { virtual void vfn_0x0c(); virtual unsigned Type(); };
struct W : Unk_004F05D0 {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual Unk_004F05D0 *f80(); };
struct B8_004F05D0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Accept(Win *w); };
struct M20_004F05D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void f34(unsigned id, Win *w, cS3DVector3 *pos, int z); virtual void f38(unsigned id, Win *w); };
struct G0c_004F05D0 { V16 V16 V4 V4 V4 virtual void fb0(void *fn, void *ctx, int a, int b, B8_004F05D0 *x); };
extern G0c_004F05D0 *DAT_00b43d0c_004F05D0; extern float DAT_00b21a1c_004F05D0;
void FUN_004f04d0_004F05D0();
struct ARC_004F05D0 { Win *p; ARC_004F05D0() : p(0) {} Win **Addr(); };
struct C4f_004F05D0 { char pad_u1[8]; B8_004F05D0 b8; char pad_0xc[0x20 - 0xc]; M20_004F05D0 *m20; bool DoMessage(Msg_004F05D0 *m); };
#pragma code_seg(".text$004F05D0")
bool C4f_004F05D0::DoMessage(Msg_004F05D0 *m)
{
    if (m != 0)
    {
        W *w = 0;
        if (m->QI(0x65297976, &w))
        {
            Unk_004F05D0 *x = w->f80();
            if (x)
            {
                x->AddRef();
            }
            switch (m->Type())
            {
                case kSC4MessagePostCityInit:
                DAT_00b43d0c_004F05D0->fb0((void *)FUN_004f04d0_004F05D0, this, 0, 0, this ? &b8 : 0);
                break;
                case kSC4MessageInsertOccupant:
                case kSC4MessageRemoveOccupant:
                if (!(!x))
                {
                    ARC_004F05D0 win;
                    Unk_004F05D0 *q = x;
                    if (q->QI(0x26bb767e, win.Addr()))
                    {
                        if (b8.Accept(win.p))
                        {
                            cS3DVector3 pos(DAT_00b21a1c_004F05D0, DAT_00b21a1c_004F05D0, DAT_00b21a1c_004F05D0);
                            win.p->SetPos(&pos);
                            switch (m->Type())
                            {
                                case kSC4MessageRemoveOccupant:
                                m20->f38(0x49e4ce85, win.p);
                                break;
                                case kSC4MessageInsertOccupant:
                                m20->f34(0x49e4ce85, win.p, &pos, 0);
                                break;
                            }
                        }
                    }
                    if (win.p)
                    {
                        win.p->Release();
                    }
                    win.p = 0;
                }
                break;
            }
            if (x)
            {
                x->Release();
            }
        }
        if (w)
        {
            w->Release();
        }
    }
    return true;
}
#pragma code_seg()
