#include "cRZTimer.h"
#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct IWin { V64 V4 V1 virtual void Show(); virtual void Hide(); virtual char IsShown(); };
struct IOwner {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int A(); virtual int B(); };
struct IAuto { V16 V16 V16 V4 V4 V1 virtual int HasFlag(int); };
struct IMsg { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual IAuto* GetData();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int GetKind();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual int GetSub(); };
struct IAems {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Stop(int); };
IAems* FUN_00602640();
char FUN_009afd73(IWin* w, unsigned id, int en);
struct Obj5658 { char FUN_005658d0(int a, int b); };
struct Drive { void Update(); void AutomatonRemoved(IAuto* a); };
struct DriveMsg {
  char _p0[0xc];
  Obj5658* m0c;
  int m10;
  char _p14[0xc];
  cRZTimer m20;
  char _p21[0x5b - 0x17];
  IWin* m7c;
  IWin* m80;
  char DoMessage(IMsg* msg);
};
#pragma code_seg(".text$00566890")
char DriveMsg::DoMessage(IMsg* msg)
{
    switch (msg->GetType())
    {
        case kSC4MessageViewZRChange3:
        {
            IWin* w = m7c;
            if (!(!w))
            {
                FUN_009afd73(w, 0x4992046a, (*(IOwner**)((char*)this - 0xc))->A());
                IWin* c_132 = m7c;
                FUN_009afd73(c_132, 0xe9920494, ((*(IOwner**)((char*)this - 0xc))->B()));
                return 1;
            }
            break;
        }
        case kSC4MessageAnimationTick:
        ((Drive*)((char*)this - 0x28))->Update();
        return 1;
        case kSC4MessageAutomataEvent:
        {
            IMsg* c_140 = msg;
            IAuto* a = c_140->GetData();
            unsigned k = c_140->GetKind();
            if (k == 3)
            {
                ((Drive*)((char*)this - 0x28))->AutomatonRemoved(a);
                return 1;
            }
            if (k == 0xb)
            {
                FUN_00602640()->Stop(0);
                m0c->FUN_005658d0(m10, 1);
                m20.SetUnits(4);
                m20.Restart();
                return 1;
            }
            if (k == 0xd && c_140->GetSub() == 0x10)
            {
                if (a->HasFlag(0x10) == 0)
                {
                    FUN_00602640()->Stop(0);
                    return 1;
                }
            }
            break;
        }
        case 0xac1f0449:
        if (m7c != 0)
        {
            IWin* c_52 = m7c;
            c_52->Hide();
            m80->Show();
            return 1;
        }
        break;
        case 0xcc1f0457:
        if (m7c)
        {
            IWin* c_80 = m7c;
            c_80->Show();
            m80->Hide();
            return 1;
        }
        break;
        case 0xac1f045d:
        if (m7c)
        {
            IWin* c_160 = m7c;
            if (c_160->IsShown())
            {
                m7c->Hide();
                m80->Show();
                return 1;
            }
            m7c->Show();
            m80->Hide();
        }
        break;
    }
    return 1;
}
#pragma code_seg()
